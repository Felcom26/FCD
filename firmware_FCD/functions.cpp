#include "functions.h"
#include <hardware/sync.h>
#include <LittleFS.h>

static bool F_FS[NUM_SENSORES] = { false };

const char* CONFIG_FILE = "/config.bin";
const uint32_t CONFIG_MAGIC = 0xA1B2C3D4;
const char* STATE_FILE = "/state.bin";
const uint32_t STATE_MAGIC = 0x55AA55AA;

void att_TMC() {
  TMC_Micropasso = MicropassoDisponivel[Micropasso_Index];
  //float microstep_ratio = (float)TMC_Micropasso / (float)BASE_MICROSTEPPING;
  driver1.rms_current(TMC_Corrente);             // Corrente RMS em mA
  driver1.microsteps(TMC_Micropasso);            // Configura microstepping
  if (TMC_Modo == 1) driver1.TPWMTHRS(1048575);  //Modo SpreadCycle (Por algum motivo está ao contrário)
  else driver1.TPWMTHRS(0);                      //Modo SteathChop (Por algum motivo está ao contrário)
  //stepper1.setMaxSpeed(MAX_Vel_Teorico*microstep_ratio);
  InfoLine = "TMC Config ATT";
}

void ClearInfoLine() {
  InfoLine = " ";
}
void checarComandosKlipper() {
  // Se já temos um comando, não lemos outro até ele ser processado
  if (comandoPronto) {
    return;
  }
  while (Serial.available() > 0) {
    char c = Serial.read();
    if (c == '\n') {         // Fim do comando
      comandoSerial.trim();  // Limpa espaços em branco
      comandoPronto = true;  // Sinaliza para o loop() que temos trabalho
    } else if (c >= ' ') {   // Ignora caracteres de controle (como \r)
      comandoSerial += c;
    }
  }
}
float parseGcodeValue(String& cmd, char code, float defaultVal) {
  int index = cmd.indexOf(code);  // Encontra a posição de 'X' ou 'F'
  if (index == -1) {              // Se não encontrou a letra
    return defaultVal;
  }

  // Encontrou! Pega a substring a partir do próximo caractere
  String num_str = cmd.substring(index + 1);
  return num_str.toFloat();  // Converte o resto para um número (ex: "100")
}
void processarComando(String cmd) {
  // ... (checagem de PING, T, etc.) ...
  if (cmd.startsWith("G1")) G1(cmd);
  else if (cmd.startsWith("M500")) M500(cmd);
  else if (cmd.startsWith("G28")) G28(cmd);
  else if (cmd.startsWith("T")) T(cmd);
  else if (cmd.startsWith("ST")) ST(cmd);
  else if (cmd.startsWith("SP")) SP(cmd);
  else if (cmd.startsWith("L")) L(cmd);
  else if (cmd.startsWith("U")) U(cmd);
  else if (cmd.startsWith("P")) P(cmd);
  else if (cmd.startsWith("FC")) FC(cmd);
  else if (cmd.startsWith("RFS")) RFS(cmd);
  else {
    comandoSerial = "";
    comandoPronto = 0;
  }
}
void gerenciarToolChange() {
  if (Pos_SM_Tool == 0) return;
  if (motor_busy || selector_busy || cutter_busy) return;

  switch (Pos_SM_Tool) {

    case 1:
      //Serial.println(Pos_SM_Tool);
      InfoLine = "Trocando... Sel. T" + String(Tool_Selected);
      Select_Tool(Tool_Selected);
      Pos_SM_Tool = 2;
      break;

    case 2:
      //Serial.println(Pos_SM_Tool);
      InfoLine = "Recolhendo...";
      IniciarHoming(Tool_Selected, -1, 8);
      Pos_SM_Tool = 3;
      break;

    case 3:
      //Serial.println(Pos_SM_Tool);
      InfoLine = "Prep Corte...";
      Pos_Cutter(1);
      Pos_SM_Tool = 4;
      break;

    case 4:
      //Serial.println(Pos_SM_Tool);
      InfoLine = "Move to cut...";
      Move_mm(Dist_Corte[Tool_Selected], Vel_Retr, Tool_Selected);
      Pos_SM_Tool = 5;
      break;

    case 5:
      //Serial.println(Pos_SM_Tool);
      InfoLine = "Cortando...";
      Pos_Cutter(2);
      Pos_SM_Tool = 6;
      break;

    case 6:
      //Serial.println(Pos_SM_Tool);
      InfoLine = "Reset Cortador...";
      Pos_Cutter(0);
      IniciarHoming(Tool_Selected, -1,8);
      Pos_SM_Tool = 7;
      break;

    case 7:
      //Serial.println(Pos_SM_Tool);
      InfoLine = "Estacionando T" + String(Tool_Selected);
      Move_mm(-Dist_Park[Tool_Selected], Vel_Retr, Tool_Selected);
      if (Tool_Target == -1) Pos_SM_Tool = 12;
      else Pos_SM_Tool = 8;
      break;

    case 8: //Checa se a ferramenta desejada está preparada 
      //Serial.println(Pos_SM_Tool);
      if (Mat_State[Tool_Target] == 0)Load_Tool(Tool_Target);
      Pos_SM_Tool = 9;
      break;

    case 9:
      //Serial.println(Pos_SM_Tool);
      if (Mat_State[Tool_Target] == 1){
        //Serial.println(Pos_SM_Tool);
        InfoLine = "Selecionando T" + String(Tool_Target);
        Select_Tool(Tool_Target);  
        Pos_SM_Tool = 10;
      }
      break;

    case 10:
      //Serial.println(Pos_SM_Tool);
      InfoLine = "Zerando T" + String(Tool_Target);
      IniciarHoming(Tool_Target, 1, 8);
      Pos_SM_Tool = 11;
      break;

    case 11:
      //Serial.println(Pos_SM_Tool);
      InfoLine = "Carregando T" + String(Tool_Target);
      //Move_mm(Dist_Extru[Tool_Target], Vel_Extr, Tool_Target);  // 9. Carrega Z
      IniciarHoming(Tool_Target, 1, 7, true);
      Pos_SM_Tool = 12;
      break;

    case 12:
      //Serial.println(Pos_SM_Tool);
      InfoLine = "Troca Concluida!";
      if (Tool_Target >= 0) Select_Tool(Tool_Target); // mantém o novo filamento engatado
      else Select_Tool(6);                            // só a descarga vai para o neutro
      //Select_Tool(6);
      Tool_Selected = Tool_Target;  // Atualiza o estado
      Pos_SM_Tool = 0;              // Termina a macro
      system_busy = 0;
      saveState();
      Serial.println("ok");
      break;
  }
}
void gerenciarLoad() {
  if (loading_State == 0) return;
  if (motor_busy || selector_busy || cutter_busy) return;

  switch (loading_State) {

    case 1:
      //Serial.println(loading_State);
      InfoLine = "Sel. T" + String(Tool_Target_L);
      Select_Tool(Tool_Target_L);
      loading_State = 2;
    break;

    case 2:
      if (Estado_FS[Tool_Target_L] == 1) {
        //Serial.println(loading_State);
        InfoLine = "Home T" + String(Tool_Target_L);
        if (modo_Load == 0) {
          State_Menu = 3;
          State_Camada[1] = 1;
          State_Camada[2] = Tool_Target_L;
          State_Camada[3] = 0;
        }
        IniciarHoming(Tool_Target_L, 1, 8);
        Pos_Cutter(1);
        loading_State = 3;
      }
      break;

    case 3:
      //Serial.println(loading_State);
      InfoLine = "Sel. T" + String(Tool_Target_L);
      Move_mm(Dist_Corte[Tool_Target_L], Vel_Retr, Tool_Target_L);
      loading_State = 4;
      break;

    case 4:
      //Serial.println(loading_State);
      InfoLine = "Sel. T" + String(Tool_Target_L);
      Pos_Cutter(2);
      loading_State = 5;
      break;

    case 5:
      //Serial.println(loading_State);
      InfoLine = "Sel. T" + String(Tool_Target_L);
      Pos_Cutter(0);
      IniciarHoming(Tool_Target_L, -1, 8);
      loading_State = 6;
      break;

    case 6:
      //Serial.println(loading_State);
      InfoLine = "Sel. T" + String(Tool_Target_L);
      Move_mm(-Dist_Park[Tool_Target_L], Vel_Retr, Tool_Target_L);
      loading_State = 7;
      break;

    case 7:
      //Serial.println(loading_State);
      InfoLine = "Sel. T" + String(Tool_Target_L);
      Select_Tool(6);
      Mat_State[Tool_Target_L] = 1;
      modo_Load = 0;
      saveState();
      loading_State = 0;
      break;
  }
}
void gerenciarRunout(){
  if (runout_State == 0) return;
  if (motor_busy || selector_busy || cutter_busy || system_busy) return;

  switch (runout_State) {

    case 1: // DECISÃO
      
      {int backupSpool = EndlessSpoolFinder(Tool_Runout);
      
      if (backupSpool != -1) {
        Serial.print("// Backup encontrado: T"); Serial.println(backupSpool);
        processarComando("T" + String(backupSpool));
        runout_State = 0; // Vai para o final (esperar a troca acabar)
      }
      else {
        // NÃO ACHOU. Modo Manual.
        Serial.println("// Sem backup. Iniciando troca manual.");
        // Manda Descarregar (T-1)
        processarComando("T-1");
        Mat_State[Tool_Runout]=0;
        runout_State = 2; // Próximo passo: Esperar usuário
      }
    break;}

    case 2: // ESPERAR REMOÇÃO
      // Chegamos aqui porque o T-1 terminou (system_busy é 0)
      InfoLine = "Remova o filamento";
      
      // Verifica se o sensor já indica VAZIO (0)
      if (Estado_FS[Tool_Runout] == 0) { // 0 = Vazio
        InfoLine = "Insira Novo e Enter";
        modo_Load = 1;
        Load_Tool(Tool_Runout);
        runout_State = 3;
      }
    break;

    case 3:
      if(Mat_State[Tool_Runout]==1){
        processarComando("T" + String(Tool_Runout));
        runout_State = 0;
      }
    break;
  }
}
void checarEstadoBusy() {
  // 1. Checa Servos
  bool servoCutterOcupado = (cutter_busy == 1);
  bool servoSelectorOcupado = (selector_busy == 1);

  // 2. Checa Motor (flag do Core 1)
  bool motorAtivo = (motor_busy == 1);

  // 3. Checa se o Homing terminou (O Aperto de Mão)
  // if (homing_State == 4) {
  //   // O Core 1 está esperando nossa confirmação aqui!

  //   homing_State = 0; // Reseta a máquina de estados (Libera o Core 1)

  //   InfoLine = "Home OK"; // Atualiza a mensagem
  //   NeedToUpdate = 1;     // Manda atualizar a tela

  //   // Não precisamos esperar, o motor_busy vai cair no próximo ciclo do loop1
  // }

  // 4. Conclusão Final
  // Nota: Se g_homingState for 4, motor_busy ainda será 1, então system_busy fica 1.
  // Isso é bom! Impede novos comandos até processarmos o fim do homing acima.
  if (motorAtivo || servoCutterOcupado || servoSelectorOcupado) {
    system_busy = 1;
  } else {
    system_busy = 0;
  }


  // // 1. Checa Servos
  // bool servoCutterOcupado = (cutter_busy == 1);
  // bool servoSelectorOcupado = (selector_busy == 1);

  // // 2. Checa Homing e Motor (lendo flags do Core 1)
  // //bool homingAtivo = (g_homingState != 0);
  // bool motorAtivo = (motor_busy == 1); // motor_busy é atualizado pelo loop1

  // // 3. Conclusão Final
  // if (motorAtivo || servoCutterOcupado || servoSelectorOcupado) {
  //   system_busy = 1; // Pelo menos uma tarefa está rodando
  // } else {
  //   system_busy = 0; // Nenhuma tarefa está rodando
  // }
}
void IniciarHoming(int tool_index, int direction, int sensor_index, bool simples) {
  //void IniciarHoming(int tool_index, int direction, int sensor_index) {
  if (homing_State != 0) return;
  homing_Simples = simples;
  homing_Dir = direction;
  homing_Target = tool_index;
  homing_Sensor = sensor_index;

  // Se direction = 1 (Carga), queremos que o sensor ATIVE (vire 1)
  // Se direction = -1 (Retração), queremos que o sensor DESATIVE (vire 0)
  if (direction == 1) homing_SenTarget = 1;
  else homing_SenTarget = 0;

  Move_mm(3000 * direction, Vel_Retr, tool_index);
  
  tempoSensorHoming = millis(); // Zera o cronômetro do Debounce

  system_busy = 1;
  homing_State = 1;
}
void Load_Tool(int tool_index) {
  Tool_Target_L = tool_index;
  system_busy = 1;
  loading_State = 1;
}
void Unload_Tool(int tool_index) {
  Mat_State[tool_index] = 0;
  Mat_Tool_Index[tool_index] = 0;
  MatTool[tool_index] = MatDisponivel[Mat_Tool_Index[tool_index]];
  Cor_Tool_Index[tool_index] = 0;
  CorTool[tool_index] = CorDisponivel[Cor_Tool_Index[tool_index]];
  if (tool_index == Tool_Selected)T("T-1");
  else saveState();
}
int EndlessSpoolFinder(int toolAtual) {

  int matIndexAlvo = Mat_Tool_Index[toolAtual];
  int corIndexAlvo = Cor_Tool_Index[toolAtual];

  for (int i = 0; i < NUM_TOOLS; i++) {
    if (i == toolAtual) continue; // Pula a própria ferramenta

    if (Mat_Tool_Index[i] == matIndexAlvo && Cor_Tool_Index[i] == corIndexAlvo) {
      if (Estado_FS[i] == 1) { 
        if (Mat_State[i] == 1)return i; // Encontrou uma ferramenta substituta válida!
      }
    }
  }
  return -1; // Não encontrou substituto
}
void PrintControl(){
  if (isPrinting == 0) return;
  if (Tool_Selected == -1 || Pos_SM_Tool != 0 || runout_State != 0 || loading_State != 0 || homing_State != 0) return;
  if (motor_busy || selector_busy || cutter_busy) return;

  Select_Tool(Tool_Selected);
  if (Estado_FS[6] == 1 && Estado_FS[Tool_Selected] == 1){
    Move_mm(40, Vel_Extr, Tool_Selected);
  }

}
void Move_mm(float mm, float vel, int tool_index) {
  long steps_to_move = mm_to_step(mm, tool_index);
  if (vel > Vel_MAX) vel = Vel_MAX;
  long vel_steps_s = mmS_to_stepS(vel, tool_index);
  Last_G_Vel = vel;
  mutex_enter_blocking(&stepper_mutex);
  stepper1.setMaxSpeed(vel_steps_s);
  stepper1.move(steps_to_move);
  mutex_exit(&stepper_mutex);
}
void Move_mm(float mm, int tool_index) {
  Move_mm(mm, Last_G_Vel, tool_index);
}
void Select_Tool(int tool) {
  selector_busy = 1;
  Selector_TargetAngle = Ang_Selector[tool];
}
void Pos_Cutter(int pos) {
  cutter_busy = 1;
  Cutter_TargetAngle = Ang_Cutter[pos];  // Define o ALVO
}
void Move_SelectorServo() {
  if (Selector_CurrentAngle != Selector_TargetAngle) {
    if (millis() - Selector_LastMoveTime >= SERVO_MOVE_TIME) {
      Selector_LastMoveTime = millis();
      if (!SelectorServo.attached()) {
        SelectorServo.attach(SERVO_SELECTOR_PIN, 500, 2500);
      }
      if (Selector_CurrentAngle < Selector_TargetAngle) {
        Selector_CurrentAngle++;
      } else {
        Selector_CurrentAngle--;
      }
      SelectorServo.write(Selector_CurrentAngle);
    }
  } else if ((Selector_CurrentAngle == Selector_TargetAngle) && selector_busy == 1) {
    //Serial.println("Servo_Selector_Detach");
    SelectorServo.detach();  // Desliga o servo para economizar energia
    selector_busy = 0;
  }
}
void Move_CutterServo() {
  if (Cutter_CurrentAngle != Cutter_TargetAngle) {
    if (millis() - Cutter_LastMoveTime >= SERVO_MOVE_TIME) {
      Cutter_LastMoveTime = millis();
      if (!CutterServo.attached()) {
        CutterServo.attach(SERVO_CUTTER_PIN, 500, 2500);
      }
      if (Cutter_CurrentAngle < Cutter_TargetAngle) {
        Cutter_CurrentAngle++;
      } else {
        Cutter_CurrentAngle--;
      }
      CutterServo.write(Cutter_CurrentAngle);
    }
  } else if ((Cutter_CurrentAngle == Cutter_TargetAngle) && cutter_busy == 1) {
    CutterServo.detach();  // Desliga o servo para economizar energia
    cutter_busy = 0;
  }
}
long mm_to_step(float mm, int tool_index) {
  if (tool_index < 0 || tool_index >= NUM_TOOLS) tool_index = 0;

  float microstep_ratio = (float)TMC_Micropasso / (float)BASE_MICROSTEPPING;
  float total_steps = Steps_mm[tool_index] * mm * microstep_ratio;
  long steps = round(total_steps);
  return steps;
}
long mmS_to_stepS(float vel, int tool_index) {
  if (tool_index < 0 || tool_index >= NUM_TOOLS) tool_index = 0;

  float microstep_ratio = (float)TMC_Micropasso / (float)BASE_MICROSTEPPING;
  float passos_por_mm_atual = Steps_mm[tool_index] * microstep_ratio;
  long vel_passos_s = round(vel * passos_por_mm_atual);
  if (vel_passos_s > ACCELSTEPPER_MAX_SPEED) {
    vel_passos_s = ACCELSTEPPER_MAX_SPEED;
  }
  return vel_passos_s;
}
void testFSs() {
  if (F_FS[0] == 0 && Estado_FS[0] == 1) {
    F_FS[0] = 1;
    Select_Tool(0);
    Serial.println(Selector_TargetAngle);
  } else if (F_FS[0] == 1 && Estado_FS[0] == 0) {
    F_FS[0] = 0;
    Select_Tool(6);
    Serial.println(Selector_TargetAngle);
  }
  if (F_FS[1] == 0 && Estado_FS[1] == 1) {
    F_FS[1] = 1;
    Select_Tool(1);
    Serial.println(Selector_TargetAngle);
  } else if (F_FS[1] == 1 && Estado_FS[1] == 0) {
    F_FS[1] = 0;
    Select_Tool(6);
    Serial.println(Selector_TargetAngle);
  }
  if (F_FS[2] == 0 && Estado_FS[2] == 1) {
    F_FS[2] = 1;
    Select_Tool(2);
    Serial.println(Selector_TargetAngle);
  } else if (F_FS[2] == 1 && Estado_FS[2] == 0) {
    F_FS[2] = 0;
    Select_Tool(6);
  }
  if (F_FS[3] == 0 && Estado_FS[3] == 1) {
    F_FS[3] = 1;
    Select_Tool(3);
    Serial.println(Selector_TargetAngle);
  } else if (F_FS[3] == 1 && Estado_FS[3] == 0) {
    F_FS[3] = 0;
    Select_Tool(6);
  }
  if (F_FS[4] == 0 && Estado_FS[4] == 1) {
    F_FS[4] = 1;
    Select_Tool(4);
    Serial.println(Selector_TargetAngle);
  } else if (F_FS[4] == 1 && Estado_FS[4] == 0) {
    F_FS[4] = 0;
    Select_Tool(6);
  }
  if (F_FS[5] == 0 && Estado_FS[5] == 1) {
    F_FS[5] = 1;
    Select_Tool(5);
    Serial.println(Selector_TargetAngle);
  } else if (F_FS[5] == 1 && Estado_FS[5] == 0) {
    F_FS[5] = 0;
    Select_Tool(6);
  }
}
void Update_State_FS() {
  for (int i = 0; i < NUM_SENSORES; i++) {
    Estado_FS[i] = !(digitalRead(pinosSensores[i]));
  }
}
void updateARGB(){
  #define LOAD_COLOR Yellow
  // --- Tool 0 ---
  if(Tool_Selected != 0 && Mat_State[0]==1)leds[0] = CRGB::LOAD_COLOR;
  else                                     leds[0] = CRGB::Black;

  // --- Tool 1 ---
  if(Tool_Selected != 1 && Mat_State[1]==1)leds[1] = CRGB::LOAD_COLOR;
  else                                     leds[1] = CRGB::Black;

  // --- Tool 2 ---

  if(Tool_Selected != 2 && Mat_State[2]==1)leds[2] = CRGB::LOAD_COLOR;
  else                                     leds[2] = CRGB::Black;

  // --- Tool 3 ---
  if(Tool_Selected != 3 && Mat_State[3]==1)leds[3] = CRGB::LOAD_COLOR;
  else                                     leds[3] = CRGB::Black;

  // --- Tool 4 ---
  if(Tool_Selected != 4 && Mat_State[4]==1)leds[4] = CRGB::LOAD_COLOR;
  else                                     leds[4] = CRGB::Black;

  // --- Tool 5 ---
  if(Tool_Selected != 5 && Mat_State[5]==1)leds[5] = CRGB::LOAD_COLOR;
  else                                     leds[5] = CRGB::Black;

  if (Tool_Selected != -1)leds[Tool_Selected] = CRGB::Blue;
}
void saveSettings() {
  ConfigData data;

  // 1. Copia as variáveis globais (RAM) para a estrutura
  memcpy(data.Dist_Corte, Dist_Corte, sizeof(Dist_Corte));
  memcpy(data.Dist_Retra, Dist_Retra, sizeof(Dist_Retra));
  memcpy(data.Dist_Extru, Dist_Extru, sizeof(Dist_Extru));
  memcpy(data.Dist_Park, Dist_Park, sizeof(Dist_Park));
  memcpy(data.Steps_mm, Steps_mm, sizeof(Steps_mm));

  memcpy(data.Ang_Selector, Ang_Selector, sizeof(Ang_Selector));
  memcpy(data.Ang_Cutter, Ang_Cutter, sizeof(Ang_Cutter));

  data.TMC_Corrente = TMC_Corrente;
  data.Micropasso_Index = Micropasso_Index;
  data.TMC_Modo = TMC_Modo;

  data.Vel_MAX = Vel_MAX;
  data.Vel_Extr = Vel_Extr;
  data.Vel_Retr = Vel_Retr;
  data.Vel_Home = Vel_Home;

  data.magic = CONFIG_MAGIC;

  // 2. OTIMIZAÇÃO DE WEAR LEVELING (Importante!)
  // Verifica se o que já está salvo é igual ao que queremos salvar.
  // Se for igual, NÃO ESCREVE NA FLASH. Economiza vida útil.
  if (LittleFS.exists(CONFIG_FILE)) {
    File file = LittleFS.open(CONFIG_FILE, "r");
    if (file) {
      ConfigData savedData;
      file.read((uint8_t*)&savedData, sizeof(ConfigData));
      file.close();

      // Compara memória: Se for idêntico, sai sem fazer nada.
      if (memcmp(&data, &savedData, sizeof(ConfigData)) == 0) {
        Serial.println("Configuracoes ja estao salvas. Ignorando escrita.");
        return;
      }
    }
  }

  // 3. Grava no arquivo
  File file = LittleFS.open(CONFIG_FILE, "w");
  if (file) {
    file.write((uint8_t*)&data, sizeof(ConfigData));
    file.close();
    Serial.println("Configuracoes salvas com sucesso!");
  } else {
    Serial.println("Erro ao abrir arquivo para salvar!");
  }
}
void loadSettings() {
  if (LittleFS.exists(CONFIG_FILE)) {
    File file = LittleFS.open(CONFIG_FILE, "r");
    if (file) {
      ConfigData data;
      file.read((uint8_t*)&data, sizeof(ConfigData));
      file.close();

      // Verifica se o arquivo é válido (Magic Number)
      if (data.magic == CONFIG_MAGIC) {
        Serial.println("Carregando configuracoes...");

        // Copia da estrutura de volta para as variáveis globais
        memcpy(Dist_Corte, data.Dist_Corte, sizeof(Dist_Corte));
        memcpy(Dist_Retra, data.Dist_Retra, sizeof(Dist_Retra));
        memcpy(Dist_Extru, data.Dist_Extru, sizeof(Dist_Extru));
        memcpy(Dist_Park, data.Dist_Park, sizeof(Dist_Park));
        memcpy(Steps_mm, data.Steps_mm, sizeof(Steps_mm));

        memcpy(Ang_Selector, data.Ang_Selector, sizeof(Ang_Selector));
        memcpy(Ang_Cutter, data.Ang_Cutter, sizeof(Ang_Cutter));

        TMC_Corrente = data.TMC_Corrente;
        Micropasso_Index = data.Micropasso_Index;
        TMC_Modo = data.TMC_Modo;

        Vel_MAX = data.Vel_MAX;
        Vel_Extr = data.Vel_Extr;
        Vel_Retr = data.Vel_Retr;
        Vel_Home = data.Vel_Home;

        // Atualiza configurações dependentes
        TMC_Micropasso = MicropassoDisponivel[Micropasso_Index];

        Serial.println("Configuracoes carregadas.");
        return;
      }
    }
  }

  Serial.println("Configuracao nao encontrada ou invalida. Usando padrao.");
  // Se não achou arquivo, as variáveis continuam com os valores iniciais
  // definidos no variables.cpp (hardcoded).
}
void saveState() {
  //Serial.println("entro");
  RuntimeState state;

  // 1. Captura o estado atual da RAM
  state.Tool_Selected = Tool_Selected;
  memcpy(state.Mat_Tool_Index, Mat_Tool_Index, sizeof(Mat_Tool_Index));
  memcpy(state.Cor_Tool_Index, Cor_Tool_Index, sizeof(Cor_Tool_Index));
  memcpy(state.Mat_State, Mat_State, sizeof(Mat_State));
  state.magic = STATE_MAGIC;

  // 2. Otimização: Só salva se mudou algo (LittleFS wear leveling)
  if (LittleFS.exists(STATE_FILE)) {
    File file = LittleFS.open(STATE_FILE, "r");
    if (file) {
      RuntimeState savedState;
      file.read((uint8_t*)&savedState, sizeof(RuntimeState));
      file.close();

      if (memcmp(&state, &savedState, sizeof(RuntimeState)) == 0) {
        return;  // Nada mudou, não gasta a flash
      }
    }
  }

  // 3. Salva o arquivo pequeno
  File file = LittleFS.open(STATE_FILE, "w");
  if (file) {
    file.write((uint8_t*)&state, sizeof(RuntimeState));
    file.close();
    Serial.println("Estado salvo (Tool/Mat/Cor).");
  }
}
void loadState() {
  if (LittleFS.exists(STATE_FILE)) {
    File file = LittleFS.open(STATE_FILE, "r");
    if (file) {
      RuntimeState state;
      file.read((uint8_t*)&state, sizeof(RuntimeState));
      file.close();

      if (state.magic == STATE_MAGIC) {
        // Recupera os valores para a RAM
        Tool_Selected = state.Tool_Selected;
        memcpy(Mat_Tool_Index, state.Mat_Tool_Index, sizeof(Mat_Tool_Index));
        memcpy(Cor_Tool_Index, state.Cor_Tool_Index, sizeof(Cor_Tool_Index));
        memcpy(Mat_State, state.Mat_State, sizeof(Mat_State));
        // IMPORTANTE: Como mudamos os índices, precisamos atualizar as Strings do Menu!
        NeedToUpdate = 1;  // Força o updateMenu() a rodar no próximo loop
        Serial.println("Estado restaurado.");
      }
    }
  } else {
    Serial.println("Nenhum estado salvo anterior.");
    Tool_Selected = -1;  // Padrão seguro
  }
}

void hardSetup() {
  // --- Configuração WS2812 ---
  FastLED.addLeds<WS2812B, LED_PIN, GRB>(leds, NUM_LEDS);

  // --- Configuração I2C ---
  Wire.setSDA(SDA_PIN);  // Define o pino SDA
  Wire.setSCL(SCL_PIN);  // Define o pino SCL
  //Wire.setClock(400000);
  Wire.begin();

  // Configuração UART
  Serial1.setRX(RX_PIN);
  Serial1.setTX(TX_PIN);
  Serial1.begin(115200);
  // Serial2.setRX(RX1_PIN);
  // Serial2.setTX(TX1_PIN);
  // Serial2.begin(115200);

  // --- Configuração GPIO TMC2209 ---
  pinMode(STEP0_PIN, OUTPUT);
  pinMode(DIR0_PIN, OUTPUT);
  pinMode(EN0_PIN, OUTPUT);
  digitalWrite(STEP0_PIN, LOW);
  digitalWrite(DIR0_PIN, LOW);
  digitalWrite(EN0_PIN, HIGH);
  // pinMode(STEP1_PIN, OUTPUT);
  // pinMode(DIR1_PIN, OUTPUT);
  // pinMode(EN1_PIN, OUTPUT);
  // digitalWrite(STEP1_PIN, LOW);
  // digitalWrite(DIR1_PIN, LOW);
  // digitalWrite(EN1_PIN, HIGH);

  // --- Configuração GPIO FS ---
  pinMode(FS_0, INPUT_PULLUP);
  pinMode(FS_1, INPUT_PULLUP);
  pinMode(FS_2, INPUT_PULLUP);
  pinMode(FS_3, INPUT_PULLUP);
  pinMode(FS_4, INPUT_PULLUP);
  pinMode(FS_5, INPUT_PULLUP);
  pinMode(FS_6, INPUT_PULLUP);
  pinMode(FS_7, INPUT_PULLUP);
  pinMode(FS_OUT, INPUT_PULLUP);

  display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS);
  Serial.println(F("Display OLED iniciado!"));
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  mutex_enter_blocking(&stepper_mutex);

  stepper1.setMaxSpeed(3125 * TMC_Micropasso);
  stepper1.setAcceleration(400000);  // 400000 passos/seg^2
  //stepper1.setSpeed(100);
  // stepper1.setEnablePin(EN0_PIN);
  // stepper1.setPinsInverted(false, false, true);

  mutex_exit(&stepper_mutex);
  
  driver1.begin();
  driver1.toff(4);             // Ativa o driver
  driver1.rms_current(TMC_Corrente);    // Corrente RMS em mA
  driver1.microsteps(TMC_Micropasso);      // Configura microstepping
  driver1.pdn_disable(true);   // PDN como UART
  driver1.I_scale_analog(false);
  if (TMC_Modo==1)driver1.TPWMTHRS(1048575);//Modo SpreadCycle (Por algum motivo está ao contrário)
  else driver1.TPWMTHRS(0);//Modo SteathChop (Por algum motivo está ao contrário)

  delay(100);
}


//Códigos em análise para retirar

//driver1.spread_en(true);
//driver1.CHOPCONF(0x100000C4);
// CHOPCONF_t chopconf;             // 1. Crie a estrutura vazia
// chopconf.sr = driver1.CHOPCONF(); // 2. Leia o valor bruto (uint32_t) do driver
// chopconf.intpol = 1;             // 3. Modifique o bit de interpolação
// driver1.CHOPCONF(chopconf.sr);    // 4. Escreva o novo valor bruto de volta
