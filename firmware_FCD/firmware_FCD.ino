#include <Arduino.h>
#include <Wire.h>
#include <TMCStepper.h>
#include <AccelStepper.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Servo.h>
#include <FastLED.h>  
#include <hardware/sync.h>
#include <LittleFS.h>

#include "pins.h"
#include "config.h"

#include "menus.h"
#include "interrupts.h"
#include "variables.h"
#include "functions.h"

// Variáveis para funções Millis
unsigned long previousMillisOLED = 0;
unsigned long previousMillisFS = 0;
unsigned long previousMillisClearInfoLine = 0;
unsigned long previousMillisSerialDebug = 0;
unsigned long previousMillisMaqEst = 0;
unsigned long previousMillisARGB = 0;


static bool ultimoEstado_Mot_Busy = false;


void setup1() {
}
void loop1() {
  bool estadoAtualBusy = false;
  bool sensorAcionado = false;

  // --- Leitura dos Filament Sensors ---
  if (millis() - previousMillisFS >= 10) {
    previousMillisFS = millis();
    Update_State_FS();
  }

  // --- Variável do modo do FS out ---
  // if (homing_State > 0) { 
  //   sensorAcionado = (Estado_FS[homing_Sensor] == homing_SenTarget);
  // }

  // --- Leitura do FS Homing com Filtro Anti-Ruído (Debounce) ---
  if (homing_State > 0) { 
    if (Estado_FS[homing_Sensor] == homing_SenTarget) {
      // O sensor está vendo o alvo (filamento ou vazio).
      // Exige 150ms de estabilidade contínua para evitar falsos positivos
      unsigned long filtro;
      if (homing_State == 5) {
        filtro = 30;   // etapa 5 (aproximação fina): espera 30 ms
      } else {
        filtro = 60;   // demais etapas: espera 60 ms
      }      
      
      if (millis() - tempoSensorHoming >= filtro) { 
        sensorAcionado = true;
      }
    }
    else {
      // Se o sinal piscar (filamento mastigado), zera o cronômetro!
      tempoSensorHoming = millis();
      sensorAcionado = false;
    }
  }
  else {
    sensorAcionado = false;
  }


  // --- Variável que guarda quantidade de passos restantes para movimentação --- 
  mutex_enter_blocking(&stepper_mutex);
  distanceToGo = stepper1.distanceToGo();
  mutex_exit(&stepper_mutex);

  if (homing_State == 0) {
    // --- MODO NORMAL ---
    if (distanceToGo != 0) estadoAtualBusy = true;
    else estadoAtualBusy = false;
  } 
  else {
    // --- MODO HOMING ---
    estadoAtualBusy = true; // Motor sempre ligado no homing

    switch (homing_State) {
      // case 1: // PASSO 1: PROCURA RÁPIDA
      //   if (sensorAcionado) {
      //     // Achou algo. Inicia a VERIFICAÇÃO puxando mais 20mm na mesma direção.
      //     Move_mm(10 * homing_Dir, Vel_Retr, homing_Target); 
      //     homing_State = 2;
      //   }
      //   break;
      case 1: // PASSO 1: PROCURA RÁPIDA
        if (sensorAcionado) {
          if (homing_Simples) {
            // Modo simples: chegou ao sensor, desacelera e encerra
            mutex_enter_blocking(&stepper_mutex);
            stepper1.stop();
            mutex_exit(&stepper_mutex);
            homing_State = 6;
          }
          else {
            Move_mm(10 * homing_Dir, Vel_Retr, homing_Target);
            homing_State = 2;
          }
        }
        break;
      case 2: // PASSO 2: FAILSAFE DE VERIFICAÇÃO
        if (Estado_FS[homing_Sensor] != homing_SenTarget) {
          Serial.println("// FCD Log: Failsafe ativado (Falso positivo). Retomando puxada longa.");
          Move_mm(3000 * homing_Dir, Vel_Retr, homing_Target); 
          tempoSensorHoming = millis(); 
          homing_State = 1; 
        }
        else if (distanceToGo == 0) {
          // É a ponta verdadeira! Mas não sabemos o quanto ela passou do sensor.
          // Inicia o RECUO DINÂMICO: manda recuar até 3000mm, mas vamos interromper assim que apagar.
          Move_mm(3000 * -homing_Dir, Vel_Retr, homing_Target);
          homing_State = 3;
        }
        break;
      
      case 3: // PASSO 3: RECUO DINÂMICO (Sua nova lógica!)
        if (!sensorAcionado) {
          // O sensor finalmente apagou! A ponta saiu de dentro do sensor.
          // Interrompe o movimento longo e comanda apenas os 5mm extras de margem.
          Move_mm(5 * -homing_Dir, Vel_Retr, homing_Target);
          homing_State = 4;
        }
        else if (distanceToGo == 0) {
          // Failsafe Crítico: Motor recuou 3 metros inteiros e o sensor NÃO apagou.
          // Isso identifica exatamente o seu caso de filamento quebrado/preso no sensor!
          Serial.println("error:MMU Falha - Filamento preso no sensor durante recuo");
          homing_State = 0; // Aborta e avisa o Klipper que deu erro grave
        }
        break;

      case 4: // PASSO 4: MARGEM DE SEGURANÇA
        if (distanceToGo == 0) {
          // Terminou de dar os 5mm de margem para trás.
          // Agora sim, a ponta está segura fora do sensor. Inicia aproximação final lenta.
          Move_mm(3000 * homing_Dir, Vel_Home, homing_Target);
          homing_State = 5;
        }
        break;

      case 5: // PASSO 5: APROXIMAÇÃO FINA
        if (sensorAcionado) {
          mutex_enter_blocking(&stepper_mutex);
          stepper1.setCurrentPosition(0); 
          stepper1.moveTo(0); // Para o motor suavemente
          mutex_exit(&stepper_mutex);
          homing_State = 6;
        }
        break;

      case 6: // PASSO 6: FINALIZAÇÃO
        if (distanceToGo == 0) {
          homing_State = 0; // Concluiu com perfeição
        }
        break;
    }
  }

  mutex_enter_blocking(&stepper_mutex);
  stepper1.run();
  mutex_exit(&stepper_mutex);

  // --- Controle de desligamento do Motor de Passo --- 
  if (estadoAtualBusy != ultimoEstado_Mot_Busy) {
    if (estadoAtualBusy) {
      digitalWrite(EN0_PIN, LOW);
    } else {
      digitalWrite(EN0_PIN, HIGH);
    }
    ultimoEstado_Mot_Busy = estadoAtualBusy;
  }
  motor_busy = estadoAtualBusy;
}


void setup() {
  mutex_init(&stepper_mutex);
  Serial.begin(115200);

  if (!LittleFS.begin()) {
    Serial.println("LittleFS falhou, formatando...");
    LittleFS.format();
    LittleFS.begin();
  }

  loadSettings(); // Carrega Steps/mm, Aceleração, etc.
  loadState();    // Carrega Tool_Selected, Materiais Atuais, etc.

  setupInterrupts();
  hardSetup();

  //Splash Screen
  display.setCursor(0,0);
  display.println("OLED OK!");
  display.display();
  delay(1000);
  if (Tool_Selected >= 0) Select_Tool(Tool_Selected);
}


////////////////LOOP 0
void loop() {
  Move_CutterServo();
  Move_SelectorServo();

  checarComandosKlipper();
  if(comandoPronto == 1 && system_busy == 0)processarComando(comandoSerial);
  checarEstadoBusy();

  // --- Controle das Máquinas de estado ---
  if (millis() - previousMillisMaqEst >= 100) {
    previousMillisMaqEst = millis();
    gerenciarToolChange();
    gerenciarLoad();
    gerenciarRunout();
    PrintControl();
  }

  // --- Tratamento Displays --- 
  if (NeedToUpdate == 1||(millis() - previousMillisOLED >= SCREEN_REFRESH)) {
    previousMillisOLED = millis();
    NeedToUpdate = 0;
    display.clearDisplay();
    updateMenu();
    display.display(); // Envia o buffer para o display
  }
  if (millis() - previousMillisARGB >= 200){
    updateARGB();
    FastLED.show();
  }

  // --- Limpeza Linha de Informações ---
  if (millis() - previousMillisClearInfoLine >= 5000) { //melhorar
    previousMillisClearInfoLine = millis();
    ClearInfoLine();
  }
  //--- Debug de Código --- 
  // if (millis() - previousMillisSerialDebug >= 1000) {
  //   previousMillisSerialDebug = millis();
  //   // -- Variáveis Menu --    
  //   // Serial.print("State_Menu:");
  //   // Serial.println(State_Menu);
  //   // Serial.println("SC 0 SC 1 SC 2 SC 3 SC 4 SC 5");
  //   // Serial.print(" ");
  //   // Serial.print(State_Camada[0]);
  //   // Serial.print("    ");
  //   // Serial.print(State_Camada[1]);
  //   // Serial.print("    ");
  //   // Serial.print(State_Camada[2]);
  //   // Serial.print("    ");
  //   // Serial.print(State_Camada[3]);
  //   // Serial.print("    ");
  //   // Serial.print(State_Camada[4]);
  //   // Serial.print("    ");
  //   // Serial.println(State_Camada[5]);
  //   // -- Variáveis Fillament Sensor
  //   // Serial.println("FS 0 FS 1 FS 2 FS 3 FS 4 FS 5");
  //   // Serial.print(" ");
  //   // Serial.print(Estado_FS[0]);
  //   // Serial.print("    ");
  //   // Serial.print(Estado_FS[1]);
  //   // Serial.print("    ");
  //   // Serial.print(Estado_FS[2]);
  //   // Serial.print("    ");
  //   // Serial.print(Estado_FS[3]);
  //   // Serial.print("    ");
  //   // Serial.print(Estado_FS[4]);
  //   // Serial.print("    ");
  //   // Serial.println(Estado_FS[5]);
  //   //Serial.println(comandoSerial);
  //   // Serial.println(Test_Cutter);
  //   // Serial.println(Test_Selector);
  //   //Serial.println(Selector_CurrentAngle);
  //   // Serial.print("sel busy: ");
  //   // Serial.println(selector_busy);
  //   // Serial.print("cut busy: ");
  //   // Serial.println(cutter_busy);
  //   // Serial.print("mot busy: ");
  //   // Serial.println(motor_busy);
  //   // Serial.println(Test_Selector);
  //   Serial.println("Estado_FS[7]");
  //   Serial.println(Estado_FS[7]);
  //   Serial.println("Estado_FS[6]");
  //   Serial.println(Estado_FS[6]);
  // }
}
