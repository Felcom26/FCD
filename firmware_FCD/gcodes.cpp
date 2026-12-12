#include "gcodes.h"
#include <hardware/sync.h>
#include <LittleFS.h>

void G1(String cmd){// --- Comando de movimentação Motor de Passo --- 
  // ---Coleta os valores ---
  float posE = -1; // Vamos usar -1 como "não mover" (só um exemplo)
  if (cmd.indexOf('E') != -1) {
    posE = parseGcodeValue(cmd, 'E', 0.0);
  }
  float vel_mms = -1.0;
  if (cmd.indexOf('F') != -1) {
     vel_mms = parseGcodeValue(cmd, 'F', 0.0);
    //  vel_mms = vel_mms / 60.0; // Converte mm/min (G-code) para mm/s (nossa função)
  }
  // --- Chama as Funções ---
  if (vel_mms > 0 && posE != -1) {
    // "G1 E100 F3000" (Define velocidade E posição)
    Move_mm(posE, vel_mms, Tool_Selected);
     //Serial.println("comVel");
     //Serial.println(posE);
     //Serial.println(vel_mms);
  }
  else if (posE != -1) {
    // "G1 E100" (Usa a última velocidade salva)
    Move_mm(posE, Tool_Selected);
    //Serial.println("SemVel");
    //Serial.println(posE);
  }
  Serial.println("ok");
  comandoSerial = "";
  comandoPronto = 0;
}
void M500(String cmd){
  saveState();
  saveSettings();
  comandoSerial = "";
  comandoPronto = 0;
}
void G28(String cmd){
  int tool = -1;
  if (cmd.indexOf('T') != -1) {
    tool = parseGcodeValue(cmd, 'T', 0.0);
  }
  int dir = -1;
  if (cmd.indexOf('D') != -1) {
    dir = parseGcodeValue(cmd, 'D', 0.0);
  }
  IniciarHoming(tool, dir, 8);
  comandoSerial = "";
  comandoPronto = 0;
}
void T(String cmd){ // --- Comando de Troca --- 
  if (system_busy) {
    Serial.println("error:MMU Ocupado");
    comandoSerial = ""; comandoPronto = 0; return;
  }
    
  int ferramenta_pedida = cmd.substring(1).toInt();
    
  if (ferramenta_pedida == Tool_Selected) {
    Serial.println("ok"); // Já está na ferramenta certa
    comandoSerial = ""; comandoPronto = 0; return;
  }

  Tool_Target = ferramenta_pedida;

  if (Tool_Selected == -1)Pos_SM_Tool = 8; //Se não tiver nenhuma ferramenta carregada pula os 7 estados iniciais
  else Pos_SM_Tool = 1;
  system_busy = 1;

  comandoSerial = ""; comandoPronto = 0; return;
}
void ST(String cmd){// --- Seleciona posição do Seletor --- 
  int ferramenta_pedida = cmd.substring(2).toInt();
  Select_Tool(ferramenta_pedida);
  comandoSerial = "";
  comandoPronto = 0;
}
void SP(String cmd){// --- Seleciona posição do Cortador --- 
  int pos = cmd.substring(2).toInt();
  Pos_Cutter(pos);
  comandoSerial = "";
  comandoPronto = 0;
}
void L(String cmd){
  int ferramenta_pedida = cmd.substring(1).toInt();
  //Serial.println(ferramenta_pedida);
  Load_Tool(ferramenta_pedida);
  modo_Load = 1;
  int mat = -1;
  if (cmd.indexOf('M') != -1) {
     mat = parseGcodeValue(cmd, 'M', 0.0);
  }
  int cor = -1;
  if (cmd.indexOf('C') != -1) {
     cor = parseGcodeValue(cmd, 'C', 0.0);
  }
  Mat_Tool_Index[ferramenta_pedida] = mat;
  MatTool[ferramenta_pedida] = MatDisponivel[Mat_Tool_Index[ferramenta_pedida]];
  Cor_Tool_Index[ferramenta_pedida] = cor;
  CorTool[ferramenta_pedida] = CorDisponivel[Cor_Tool_Index[ferramenta_pedida]];
  comandoSerial = "";
  comandoPronto = 0;
}
void U(String cmd){
  int ferramenta_pedida = cmd.substring(1).toInt();
  Unload_Tool(ferramenta_pedida);
  comandoSerial = "";
  comandoPronto = 0;
}
void P(String cmd){
  int state = cmd.substring(1).toInt();
  if (state == 1) isPrinting = 1;
  else isPrinting = 0;
  Serial.println("ok");
  comandoSerial = "";
  comandoPronto = 0;
}
void FC(String cmd){
  if (isPrinting == 1){
    if (Estado_FS[Tool_Selected] == 0){
      Serial.println("error:RUNOUT"); // Avisa o Klipper para pausar
    }
    else {
      Serial.println("ok"); // Tudo certo
    }
  } 
  else {
    Serial.println("ok"); // Não está imprimindo, ignora
  }
  comandoSerial = "";
  comandoPronto = 0;
}
void RFS(String cmd){
  Tool_Runout = Tool_Selected;
  runout_State = 1;
  comandoSerial = "";
  comandoPronto = 0;
}
