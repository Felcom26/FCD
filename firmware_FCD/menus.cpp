#include "pins.h"
#include "config.h"

#include "menus.h"
#include "interrupts.h"
#include "variables.h"
#include "functions.h"

//Camada 0
void TelaInicial(){
  String LinhaMat1 ="   " + MatTool[0] + "    " + MatTool[1] + "    " + MatTool[2];
  String LinhaMat2 ="   " + MatTool[3] + "    " + MatTool[4] + "    " + MatTool[5];
  String LinhaCor1 ="   " + CorTool[0] + "    " + CorTool[1] + "    " + CorTool[2];
  String LinhaCor2 ="   " + CorTool[3] + "    " + CorTool[4] + "    " + CorTool[5];
  display.setCursor(0, 0);
  display.print("Projeto FCD T6");
  display.setCursor(2, 20);
  display.print("T0     T1     T2    ");
  display.setCursor(2, 40);
  display.print("T3     T4     T5    ");
  display.setCursor(2, 15);
  display.print(LinhaMat1);
  display.setCursor(2, 25);
  display.print(LinhaCor1);
  display.setCursor(2, 35);
  display.print(LinhaMat2);
  display.setCursor(2, 45);
  display.print(LinhaCor2);

  if     (Tool_Selected==0)display.drawRoundRect(0, POS_Linha1, 40, 22, 5, 1);
  else if(Tool_Selected==1)display.drawRoundRect(42, POS_Linha1, 40, 22, 5, 1);
  else if(Tool_Selected==2)display.drawRoundRect(84, POS_Linha1, 40, 22, 5, 1);
  else if(Tool_Selected==3)display.drawRoundRect(0, POS_Linha3, 40, 22, 5, 1);
  else if(Tool_Selected==4)display.drawRoundRect(42, POS_Linha3, 40, 22, 5, 1);
  else if(Tool_Selected==5)display.drawRoundRect(84, POS_Linha3, 40, 22, 5, 1);
}
void Error(){
  display.setTextSize(2);
  display.setCursor(0, 0);
  display.print("ERRO 404: chegou no fim?");
  display.setTextSize(1);
}
//Camada 1
void MenuPrincipal(){
  Max_Camada[State_Menu]=3;
  display.setCursor(12, 0);
  display.print("- Menu Principal -");
  display.setCursor(POS_Coluna1, POS_Linha1);
  display.print("Macros");
  display.setCursor(POS_Coluna1, POS_Linha2);
  display.print("Editar Mat/Cor");
  display.setCursor(POS_Coluna1, POS_Linha3);
  display.print("Configs");
  display.setCursor(POS_Coluna1, POS_Linha4);
  display.print("Sobre");
  if     (State_Camada[1]==0)display.setCursor(0, POS_Linha1);
  else if(State_Camada[1]==1)display.setCursor(0, POS_Linha2);
  else if(State_Camada[1]==2)display.setCursor(0, POS_Linha3);
  else if(State_Camada[1]==3)display.setCursor(0, POS_Linha4);
  display.print("->");
}
//Camada 2
void MenuMacros(){
  Max_Camada[State_Menu]=2;
  display.setCursor(16, 0);
  display.print("- Menu Macros -");
  display.setCursor(POS_Coluna1, POS_Linha1);
  display.print("Carregar");
  display.setCursor(POS_Coluna1, POS_Linha2);
  display.print("Descarregar");
  display.setCursor(POS_Coluna1, POS_Linha3);
  display.print("Corte");
  if     (State_Camada[2]==0)display.setCursor(0, POS_Linha1);
  else if(State_Camada[2]==1)display.setCursor(0, POS_Linha2);
  else if(State_Camada[2]==2)display.setCursor(0, POS_Linha3);
  display.print("->");
}
void MenuEditMat(){
  Max_Camada[State_Menu]=5;
  display.setCursor(16, 0);
  display.print("- Menu Mat/Cor -");
  display.setCursor(POS_Coluna1, POS_Linha1);
  display.print("T0");
  display.setCursor(POS_Coluna1, POS_Linha2);
  display.print("T1");
  display.setCursor(POS_Coluna1, POS_Linha3);
  display.print("T2");
  display.setCursor(POS_Coluna2, POS_Linha1);
  display.print("T3");
  display.setCursor(POS_Coluna2, POS_Linha2);
  display.print("T4");
  display.setCursor(POS_Coluna2, POS_Linha3);
  display.print("T5");
  if     (State_Camada[2]==0)display.setCursor(0, POS_Linha1);
  else if(State_Camada[2]==1)display.setCursor(0, POS_Linha2);
  else if(State_Camada[2]==2)display.setCursor(0, POS_Linha3);
  else if(State_Camada[2]==3)display.setCursor(64, POS_Linha1);
  else if(State_Camada[2]==4)display.setCursor(64, POS_Linha2);
  else if(State_Camada[2]==5)display.setCursor(64, POS_Linha3);
  display.print("->");
}
void MenuConfigs(){
  Max_Camada[State_Menu]=2;
  display.setCursor(16, 0);
  display.print("- Menu Configs -");
  display.setCursor(POS_Coluna1, POS_Linha1);
  display.print("Steps/mm");
  display.setCursor(POS_Coluna1, POS_Linha2);
  display.print("Parametros");
  display.setCursor(POS_Coluna1, POS_Linha3);
  display.print("TMC");
  if     (State_Camada[2]==0)display.setCursor(0, POS_Linha1);
  else if(State_Camada[2]==1)display.setCursor(0, POS_Linha2);
  else if(State_Camada[2]==2)display.setCursor(0, POS_Linha3);
  display.print("->");
}
void MenuSobre(){
  display.setCursor(34, 0);
  display.print("- Sobre: -");
  display.setCursor(POS_Coluna1, POS_Linha1);
  display.print("Version: 1.0.0");
  display.setCursor(POS_Coluna1, POS_Linha2);
  display.print("Criador: Felipe F.");
  display.setCursor(POS_Coluna1, POS_Linha3);
  display.print("Data: 29/10/2025");
}
// Camada 3
void MenuCorte(){
  Max_Camada[State_Menu]=5;
  display.setCursor(22, 0);
  display.print("- Menu Corte -");
  display.setCursor(POS_Coluna1, POS_Linha1);
  display.print("T0");
  display.setCursor(POS_Coluna1, POS_Linha2);
  display.print("T1");
  display.setCursor(POS_Coluna1, POS_Linha3);
  display.print("T2");
  display.setCursor(POS_Coluna2, POS_Linha1);
  display.print("T3");
  display.setCursor(POS_Coluna2, POS_Linha2);
  display.print("T4");
  display.setCursor(POS_Coluna2, POS_Linha3);
  display.print("T5");
  if     (State_Camada[3]==0)display.setCursor(0, POS_Linha1);
  else if(State_Camada[3]==1)display.setCursor(0, POS_Linha2);
  else if(State_Camada[3]==2)display.setCursor(0, POS_Linha3);
  else if(State_Camada[3]==3)display.setCursor(64, POS_Linha1);
  else if(State_Camada[3]==4)display.setCursor(64, POS_Linha2);
  else if(State_Camada[3]==5)display.setCursor(64, POS_Linha3);
  display.print("->");
}
void MenuCarregar(){
  Max_Camada[State_Menu]=5;
  display.setCursor(13, 0);
  display.print("- Menu Carregar -");
  display.setCursor(POS_Coluna1, POS_Linha1);
  display.print("T0");
  display.setCursor(POS_Coluna1, POS_Linha2);
  display.print("T1");
  display.setCursor(POS_Coluna1, POS_Linha3);
  display.print("T2");
  display.setCursor(POS_Coluna2, POS_Linha1);
  display.print("T3");
  display.setCursor(POS_Coluna2, POS_Linha2);
  display.print("T4");
  display.setCursor(POS_Coluna2, POS_Linha3);
  display.print("T5");
  if     (State_Camada[3]==0)display.setCursor(0, POS_Linha1);
  else if(State_Camada[3]==1)display.setCursor(0, POS_Linha2);
  else if(State_Camada[3]==2)display.setCursor(0, POS_Linha3);
  else if(State_Camada[3]==3)display.setCursor(64, POS_Linha1);
  else if(State_Camada[3]==4)display.setCursor(64, POS_Linha2);
  else if(State_Camada[3]==5)display.setCursor(64, POS_Linha3);
  display.print("->");
}
void MenuDescarregar(){
  Max_Camada[State_Menu]=5;
  display.setCursor(4, 0);
  display.print("- Menu Descarregar -");
  display.setCursor(POS_Coluna1, POS_Linha1);
  display.print("T0");
  display.setCursor(POS_Coluna1, POS_Linha2);
  display.print("T1");
  display.setCursor(POS_Coluna1, POS_Linha3);
  display.print("T2");
  display.setCursor(POS_Coluna2, POS_Linha1);
  display.print("T3");
  display.setCursor(POS_Coluna2, POS_Linha2);
  display.print("T4");
  display.setCursor(POS_Coluna2, POS_Linha3);
  display.print("T5");
  if     (State_Camada[3]==0)display.setCursor(0, POS_Linha1);
  else if(State_Camada[3]==1)display.setCursor(0, POS_Linha2);
  else if(State_Camada[3]==2)display.setCursor(0, POS_Linha3);
  else if(State_Camada[3]==3)display.setCursor(64, POS_Linha1);
  else if(State_Camada[3]==4)display.setCursor(64, POS_Linha2);
  else if(State_Camada[3]==5)display.setCursor(64, POS_Linha3);
  display.print("->");
}
void MenuMaterial(){
  Max_Camada[State_Menu]=1;
  display.setCursor(31, 0);
  display.print("- Edit T");
  display.print(State_Camada[2]);
  display.print(" -");
  display.setTextSize(2);
  display.setCursor(POS_Coluna1, 15);
  display.print("Tipo:");
  display.setCursor(84, 15);
  display.print(MatTool[State_Camada[2]]);
  display.setCursor(POS_Coluna1, 40);
  display.print("Cor :");
  display.setCursor(84, 40);
  display.print(CorTool[State_Camada[2]]);
  if     (State_Camada[3]==0)display.setCursor(0, 20);
  else if(State_Camada[3]==1)display.setCursor(0, 45);
  display.setTextSize(1);
  display.print("->");
  if     (State_Menu==4 && State_Camada[1]==1 && State_Camada[3]==0)display.drawRoundRect(80, 12, 43, 20, 5, 1);
  else if(State_Menu==4 && State_Camada[1]==1 && State_Camada[3]==1)display.drawRoundRect(80, 37, 43, 20, 5, 1);
}
void MenuSteps(){
  Max_Camada[State_Menu]=5;
  display.setCursor(13, 0);
  display.print("- Menu Steps/mm -");
  display.setCursor(POS_Coluna1-6, POS_Linha1);
  display.print("T0:");
  display.print(Steps_mm[0],1);
  display.setCursor(POS_Coluna1-6, POS_Linha2);
  display.print("T1:");
  display.print(Steps_mm[1],1);
  display.setCursor(POS_Coluna1-6, POS_Linha3);
  display.print("T2:");
  display.print(Steps_mm[2],1);
  display.setCursor(POS_Coluna2-6, POS_Linha1);
  display.print("T3:");
  display.print(Steps_mm[3],1);
  display.setCursor(POS_Coluna2-6, POS_Linha2);
  display.print("T4:");
  display.print(Steps_mm[4],1);
  display.setCursor(POS_Coluna2-6, POS_Linha3);
  display.print("T5:");
  display.print(Steps_mm[5],1);
  if     (State_Camada[3]==0)display.setCursor(0, POS_Linha1);
  else if(State_Camada[3]==1)display.setCursor(0, POS_Linha2);
  else if(State_Camada[3]==2)display.setCursor(0, POS_Linha3);
  else if(State_Camada[3]==3)display.setCursor(64, POS_Linha1);
  else if(State_Camada[3]==4)display.setCursor(64, POS_Linha2);
  else if(State_Camada[3]==5)display.setCursor(64, POS_Linha3);
  display.print(">");
  if     (State_Menu==4 && State_Camada[1]==2 && State_Camada[2]==0 && State_Camada[3]==0)display.drawRoundRect(POS_Coluna1-1+(2*6), POS_Linha1-2, 40, 12, 2, 1);
  else if(State_Menu==4 && State_Camada[1]==2 && State_Camada[2]==0 && State_Camada[3]==1)display.drawRoundRect(POS_Coluna1-1+(2*6), POS_Linha2-2, 40, 12, 2, 1);
  else if(State_Menu==4 && State_Camada[1]==2 && State_Camada[2]==0 && State_Camada[3]==2)display.drawRoundRect(POS_Coluna1-1+(2*6), POS_Linha3-2, 40, 12, 2, 1);
  else if(State_Menu==4 && State_Camada[1]==2 && State_Camada[2]==0 && State_Camada[3]==3)display.drawRoundRect(POS_Coluna2-1+(2*6), POS_Linha1-2, 40, 12, 2, 1);
  else if(State_Menu==4 && State_Camada[1]==2 && State_Camada[2]==0 && State_Camada[3]==4)display.drawRoundRect(POS_Coluna2-1+(2*6), POS_Linha2-2, 40, 12, 2, 1);
  else if(State_Menu==4 && State_Camada[1]==2 && State_Camada[2]==0 && State_Camada[3]==5)display.drawRoundRect(POS_Coluna2-1+(2*6), POS_Linha3-2, 40, 12, 2, 1);
}
void MenuParametros(){
  Max_Camada[State_Menu]=6;
  display.setCursor(7, 0);
  display.print("- Menu Parametros -");
  display.setCursor(POS_Coluna1-6, POS_Linha1);
  display.print("T0");
  display.setCursor(POS_Coluna1-6, POS_Linha2);
  display.print("T1");
  display.setCursor(POS_Coluna1-6, POS_Linha3);
  display.print("T2");
  display.setCursor(POS_Coluna1-6, POS_Linha4);
  display.print("T3");
  display.setCursor(POS_Coluna2-6, POS_Linha1);
  display.print("T4");
  display.setCursor(POS_Coluna2-6, POS_Linha2);
  display.print("T5");
  display.setCursor(POS_Coluna2-6, POS_Linha3);
  display.print("Geral");
  // display.setCursor(POS_Coluna2-6, POS_Linha4);
  // display.print("T5");
  if     (State_Camada[3]==0)display.setCursor(0, POS_Linha1);
  else if(State_Camada[3]==1)display.setCursor(0, POS_Linha2);
  else if(State_Camada[3]==2)display.setCursor(0, POS_Linha3);
  else if(State_Camada[3]==3)display.setCursor(0, POS_Linha4);
  else if(State_Camada[3]==4)display.setCursor(64, POS_Linha1);
  else if(State_Camada[3]==5)display.setCursor(64, POS_Linha2);
  else if(State_Camada[3]==6)display.setCursor(64, POS_Linha3);
  //else if(State_Camada[3]==7)display.setCursor(64, POS_Linha4);
  display.print(">");
}
void MenuTMC(){
  Max_Camada[State_Menu]=2;
  display.setCursor(28, 0);
  display.print("- Menu TMC -");
  display.setCursor(POS_Coluna1, POS_Linha1);
  display.print("Corrente: ");
  display.print(TMC_Corrente);
  display.setCursor(POS_Coluna1, POS_Linha2);
  display.print("MicroPasso: ");
  display.print(TMC_Micropasso);
  display.setCursor(POS_Coluna1, POS_Linha3);
  display.print("Modo: ");
  if(TMC_Modo == 1)display.print("SpreadCycle");
  else display.print("StealthChop");

  if     (State_Camada[3]==0)display.setCursor(0, POS_Linha1);
  else if(State_Camada[3]==1)display.setCursor(0, POS_Linha2);
  else if(State_Camada[3]==2)display.setCursor(0, POS_Linha3);
  display.print("->");
  if     (State_Menu==4 && State_Camada[1]==2 && State_Camada[2]==2 && State_Camada[3]==0)display.drawRoundRect(POS_Coluna1-1+(9*6), POS_Linha1-2, 32, 12, 2, 1);
  else if(State_Menu==4 && State_Camada[1]==2 && State_Camada[2]==2 && State_Camada[3]==1)display.drawRoundRect(POS_Coluna1-1+(11*6), POS_Linha2-2, 32, 12, 2, 1);
  else if(State_Menu==4 && State_Camada[1]==2 && State_Camada[2]==2 && State_Camada[3]==2)display.drawRoundRect(POS_Coluna1-1+(5*6), POS_Linha3-2, 80, 12, 2, 1);
}
// Camada 4
void MenuParamGeral(){
  Max_Camada[State_Menu]=2;
  display.setCursor(0, 0);
  display.print("- Menu Param Gerais -");
  display.setCursor(POS_Coluna1, POS_Linha1);
  display.print("Velocidades");
  display.setCursor(POS_Coluna1, POS_Linha2);
  display.print("Cortador");
  display.setCursor(POS_Coluna1, POS_Linha3);
  display.print("Seletor");
  if     (State_Camada[4]==0)display.setCursor(0, POS_Linha1);
  else if(State_Camada[4]==1)display.setCursor(0, POS_Linha2);
  else if(State_Camada[4]==2)display.setCursor(0, POS_Linha3);
  display.print("->");
}
void MenuParamTools(){
  Max_Camada[State_Menu]=3;
  display.setCursor(28, 0);
  display.print("- Param T");
  display.print(State_Camada[3]);
  display.print(" -");
  display.setCursor(POS_Coluna1, POS_Linha1);
  display.print("Dist Corte: ");
  display.print(Dist_Corte[State_Camada[3]]);
  display.setCursor(POS_Coluna1, POS_Linha2);
  display.print("Dist Retra: ");
  display.print(Dist_Retra[State_Camada[3]]);
  display.setCursor(POS_Coluna1, POS_Linha3);
  display.print("Dist Extru: ");
  display.print(Dist_Extru[State_Camada[3]]);
  display.setCursor(POS_Coluna1, POS_Linha4);
  display.print("Dist Park : ");
  display.print(Dist_Park[State_Camada[3]]);
  if     (State_Camada[4]==0)display.setCursor(0, POS_Linha1);
  else if(State_Camada[4]==1)display.setCursor(0, POS_Linha2);
  else if(State_Camada[4]==2)display.setCursor(0, POS_Linha3);
  else if(State_Camada[4]==3)display.setCursor(0, POS_Linha4);
  display.print("->");

  if     (State_Menu==5 && State_Camada[1]==2 && State_Camada[2]==1 && State_Camada[4]==0){
    display.drawRoundRect(POS_Coluna1-4+(12*6), POS_Linha1-2, 32, 12, 2, 1);}
  else if(State_Menu==5 && State_Camada[1]==2 && State_Camada[2]==1 && State_Camada[4]==1){
    display.drawRoundRect(POS_Coluna1-4+(12*6), POS_Linha2-2, 32, 12, 2, 1);}
  else if(State_Menu==5 && State_Camada[1]==2 && State_Camada[2]==1 && State_Camada[4]==2){
    display.drawRoundRect(POS_Coluna1-4+(12*6), POS_Linha3-2, 32, 12, 2, 1);}
  else if(State_Menu==5 && State_Camada[1]==2 && State_Camada[2]==1 && State_Camada[4]==3){
    display.drawRoundRect(POS_Coluna1-4+(12*6), POS_Linha4-2, 32, 12, 2, 1);}
}
//Camada 5
void MenuParamVel(){
  Max_Camada[State_Menu]=3;
  display.setCursor(7, 0);
  display.print("- Menu Velocidade -");
  display.setCursor(POS_Coluna1, POS_Linha1);
  display.print("Vel MAX : ");
  display.print(Vel_MAX,0);
  display.setCursor(POS_Coluna1, POS_Linha2);
  display.print("Vel Extr: ");
  display.print(Vel_Extr,0);
  display.setCursor(POS_Coluna1, POS_Linha3);
  display.print("Vel Retr: ");
  display.print(Vel_Retr,0);
  display.setCursor(POS_Coluna1, POS_Linha4);
  display.print("Vel Home: ");
  display.print(Vel_Home,0);
  if     (State_Camada[5]==0)display.setCursor(0, POS_Linha1);
  else if(State_Camada[5]==1)display.setCursor(0, POS_Linha2);
  else if(State_Camada[5]==2)display.setCursor(0, POS_Linha3);
  else if(State_Camada[5]==3)display.setCursor(0, POS_Linha4);
  display.print("->");

  if     (State_Menu==6 && State_Camada[1]==2 && State_Camada[2]==1 && State_Camada[3]==6 && State_Camada[4]==0 && State_Camada[5]==0){
    display.drawRoundRect(POS_Coluna1-4+(10*6), POS_Linha1-2, 26, 12, 2, 1);}
  else if(State_Menu==6 && State_Camada[1]==2 && State_Camada[2]==1 && State_Camada[3]==6 && State_Camada[4]==0 && State_Camada[5]==1){
    display.drawRoundRect(POS_Coluna1-4+(10*6), POS_Linha2-2, 26, 12, 2, 1);}
  else if(State_Menu==6 && State_Camada[1]==2 && State_Camada[2]==1 && State_Camada[3]==6 && State_Camada[4]==0 && State_Camada[5]==2){
    display.drawRoundRect(POS_Coluna1-4+(10*6), POS_Linha3-2, 26, 12, 2, 1);}
  else if(State_Menu==6 && State_Camada[1]==2 && State_Camada[2]==1 && State_Camada[3]==6 && State_Camada[4]==0 && State_Camada[5]==3){
    display.drawRoundRect(POS_Coluna1-4+(10*6), POS_Linha4-2, 26, 12, 2, 1);}
}
void MenuParamCorte(){
  Max_Camada[State_Menu]=3;
  display.setCursor(4, 0);
  display.print("- Menu Corte -");
  display.setCursor(POS_Coluna1, POS_Linha1);
  display.print("Ang Default: ");
  display.print(Ang_Cutter[0]);
  display.setCursor(POS_Coluna1, POS_Linha2);
  display.print("Ang Prep   : ");
  display.print(Ang_Cutter[1]);
  display.setCursor(POS_Coluna1, POS_Linha3);
  display.print("Ang Corte  : ");
  display.print(Ang_Cutter[2]);
  display.setCursor(POS_Coluna1, POS_Linha4);
  display.print("Ang Test");
  if     (State_Camada[5]==0)display.setCursor(0, POS_Linha1);
  else if(State_Camada[5]==1)display.setCursor(0, POS_Linha2);
  else if(State_Camada[5]==2)display.setCursor(0, POS_Linha3);
  else if(State_Camada[5]==3)display.setCursor(0, POS_Linha4);
  display.print("->");

  if     (State_Menu==6 && State_Camada[1]==2 && State_Camada[2]==1 && State_Camada[3]==6 && State_Camada[4]==1 && State_Camada[5]==0){
    display.drawRoundRect(POS_Coluna1-4+(13*6), POS_Linha1-2, 24, 12, 2, 1);}
  else if(State_Menu==6 && State_Camada[1]==2 && State_Camada[2]==1 && State_Camada[3]==6 && State_Camada[4]==1 && State_Camada[5]==1){
    display.drawRoundRect(POS_Coluna1-4+(13*6), POS_Linha2-2, 24, 12, 2, 1);}
  else if(State_Menu==6 && State_Camada[1]==2 && State_Camada[2]==1 && State_Camada[3]==6 && State_Camada[4]==1 && State_Camada[5]==2){
    display.drawRoundRect(POS_Coluna1-4+(13*6), POS_Linha3-2, 24, 12, 2, 1);}
  
  if(F_T_Cut == 0 && Test_Cutter==1){
    F_T_Cut=1;
    CutterServo.attach(SERVO_CUTTER_PIN, 500, 2500);
    Serial.println("Cutter_Selector_Attach");
  }
  else if(F_T_Cut==1 && Test_Cutter==0){
    F_T_Cut=0;
    CutterServo.detach();
    Serial.println("Cutter_Selector_Detach");
  }
  if(Test_Cutter==1){
    display.drawRoundRect(POS_Coluna1-2, POS_Linha4-2, 52, 12, 2, 1);
    if(State_Camada[5]!=3 && State_Menu==6){
      CutterServo.write(Ang_Cutter[State_Camada[5]]);
    }
  }
}
void MenuParamSelector(){
  Max_Camada[State_Menu]=7;
  display.setCursor(13, 0);
  display.print("- Menu Selector -");
  display.setCursor(POS_Coluna1-6, POS_Linha1);
  display.print("T0:");
  display.print(Ang_Selector[0]);
  display.setCursor(POS_Coluna1-6, POS_Linha2);
  display.print("T1:");
  display.print(Ang_Selector[1]);
  display.setCursor(POS_Coluna1-6, POS_Linha3);
  display.print("T2:");
  display.print(Ang_Selector[2]);
  display.setCursor(POS_Coluna2-6, POS_Linha1);
  display.print("T3:");
  display.print(Ang_Selector[3]);
  display.setCursor(POS_Coluna2-6, POS_Linha2);
  display.print("T4:");
  display.print(Ang_Selector[4]);
  display.setCursor(POS_Coluna2-6, POS_Linha3);
  display.print("T5:");
  display.print(Ang_Selector[5]);
  display.setCursor(POS_Coluna1-6, POS_Linha4);
  display.print("Neutro:");
  display.print(Ang_Selector[6]);
  display.setCursor(POS_Coluna2-6, POS_Linha4);
  display.print("Teste");
  if     (State_Camada[5]==0)display.setCursor(0, POS_Linha1);
  else if(State_Camada[5]==1)display.setCursor(0, POS_Linha2);
  else if(State_Camada[5]==2)display.setCursor(0, POS_Linha3);
  else if(State_Camada[5]==3)display.setCursor(64, POS_Linha1);
  else if(State_Camada[5]==4)display.setCursor(64, POS_Linha2);
  else if(State_Camada[5]==5)display.setCursor(64, POS_Linha3);
  else if(State_Camada[5]==6)display.setCursor(0, POS_Linha4);
  else if(State_Camada[5]==7)display.setCursor(64, POS_Linha4);
  display.print(">");
  if     (State_Menu==6 && State_Camada[1]==2 && State_Camada[2]==1 && State_Camada[3]==6 && State_Camada[4]==2 && State_Camada[5]==0){
    display.drawRoundRect(POS_Coluna1-1+(2*6), POS_Linha1-2, 22, 12, 2, 1);}
  else if(State_Menu==6 && State_Camada[1]==2 && State_Camada[2]==1 && State_Camada[3]==6 && State_Camada[4]==2 && State_Camada[5]==1){
    display.drawRoundRect(POS_Coluna1-1+(2*6), POS_Linha2-2, 22, 12, 2, 1);}
  else if(State_Menu==6 && State_Camada[1]==2 && State_Camada[2]==1 && State_Camada[3]==6 && State_Camada[4]==2 && State_Camada[5]==2){
    display.drawRoundRect(POS_Coluna1-1+(2*6), POS_Linha3-2, 22, 12, 2, 1);}
  else if(State_Menu==6 && State_Camada[1]==2 && State_Camada[2]==1 && State_Camada[3]==6 && State_Camada[4]==2 && State_Camada[5]==3){
    display.drawRoundRect(POS_Coluna2-1+(2*6), POS_Linha1-2, 22, 12, 2, 1);}
  else if(State_Menu==6 && State_Camada[1]==2 && State_Camada[2]==1 && State_Camada[3]==6 && State_Camada[4]==2 && State_Camada[5]==4){
    display.drawRoundRect(POS_Coluna2-1+(2*6), POS_Linha2-2, 22, 12, 2, 1);}
  else if(State_Menu==6 && State_Camada[1]==2 && State_Camada[2]==1 && State_Camada[3]==6 && State_Camada[4]==2 && State_Camada[5]==5){
    display.drawRoundRect(POS_Coluna2-1+(2*6), POS_Linha3-2, 22, 12, 2, 1);}
  else if(State_Menu==6 && State_Camada[1]==2 && State_Camada[2]==1 && State_Camada[3]==6 && State_Camada[4]==2 && State_Camada[5]==6){
    display.drawRoundRect(POS_Coluna1-1+(6*6), POS_Linha4-2, 22, 12, 2, 1);}
  
  if(F_T_Sel == 0 && Test_Selector==1){
    F_T_Sel=1;
    SelectorServo.attach(SERVO_SELECTOR_PIN, 500, 2500);
    Serial.println("Servo_Selector_Attach");
  }
  else if(F_T_Sel==1 && Test_Selector==0){
    F_T_Sel=0;
    SelectorServo.detach();
    Serial.println("Servo_Selector_Detach");
  }
  if(Test_Selector==1){
    display.drawRoundRect(68, POS_Linha4-2, 38, 12, 2, 1);
    if(State_Camada[5] != 7 && State_Menu==6)SelectorServo.write(Ang_Selector[State_Camada[5]]);
  }
}

void updateMenu(){
  MatTool[0]=MatDisponivel[Mat_Tool_Index[0]];
  MatTool[1]=MatDisponivel[Mat_Tool_Index[1]];
  MatTool[2]=MatDisponivel[Mat_Tool_Index[2]];
  MatTool[3]=MatDisponivel[Mat_Tool_Index[3]];
  MatTool[4]=MatDisponivel[Mat_Tool_Index[4]];
  MatTool[5]=MatDisponivel[Mat_Tool_Index[5]];
  CorTool[0]=CorDisponivel[Cor_Tool_Index[0]];
  CorTool[1]=CorDisponivel[Cor_Tool_Index[1]];
  CorTool[2]=CorDisponivel[Cor_Tool_Index[2]];
  CorTool[3]=CorDisponivel[Cor_Tool_Index[3]];
  CorTool[4]=CorDisponivel[Cor_Tool_Index[4]];
  CorTool[5]=CorDisponivel[Cor_Tool_Index[5]];
  TMC_Micropasso = MicropassoDisponivel[Micropasso_Index];
  //Camada 0
  if(State_Menu==0)TelaInicial();
  //Camada 1
  else if(State_Menu==1)MenuPrincipal();
  //Camada 2
  else if(State_Menu==2 && State_Camada[1]==0)MenuMacros();
  else if(State_Menu==2 && State_Camada[1]==1)MenuEditMat();
  else if(State_Menu==2 && State_Camada[1]==2)MenuConfigs();
  else if(State_Menu==2 && State_Camada[1]==3)MenuSobre();
  //Camada 3
  else if(State_Menu==3 && State_Camada[1]==0 && State_Camada[2]==0)MenuCarregar();
  else if(State_Menu==3 && State_Camada[1]==0 && State_Camada[2]==1)MenuDescarregar();
  else if(State_Menu==3 && State_Camada[1]==0 && State_Camada[2]==2)MenuCorte();
  else if(State_Menu==3 && State_Camada[1]==1)MenuMaterial();//seleciona
  else if(State_Menu==4 && State_Camada[1]==1)MenuMaterial();//altera
  else if(State_Menu==3 && State_Camada[1]==2 && State_Camada[2]==0)MenuSteps();//seleciona
  else if(State_Menu==4 && State_Camada[1]==2 && State_Camada[2]==0)MenuSteps();//altera
  else if(State_Menu==3 && State_Camada[1]==2 && State_Camada[2]==1)MenuParametros();
  else if(State_Menu==3 && State_Camada[1]==2 && State_Camada[2]==2)MenuTMC();//seleciona
  else if(State_Menu==4 && State_Camada[1]==2 && State_Camada[2]==2)MenuTMC();//altera
  //Camada 4
  else if(State_Menu==4 && State_Camada[1]==2 && State_Camada[2]==1 && State_Camada[3]==6)MenuParamGeral();//seleciona
  else if(State_Menu==4 && State_Camada[1]==2 && State_Camada[2]==1 && State_Camada[3]<6)MenuParamTools();//seleciona
  else if(State_Menu==5 && State_Camada[1]==2 && State_Camada[2]==1 && State_Camada[3]<6)MenuParamTools();//altera
  //Camada 5
  else if(State_Menu==5 && State_Camada[1]==2 && State_Camada[2]==1 && State_Camada[3]==6 && State_Camada[4]==0)MenuParamVel();//seleciona
  else if(State_Menu==6 && State_Camada[1]==2 && State_Camada[2]==1 && State_Camada[3]==6 && State_Camada[4]==0)MenuParamVel();//altera 
  else if(State_Menu==5 && State_Camada[1]==2 && State_Camada[2]==1 && State_Camada[3]==6 && State_Camada[4]==1)MenuParamCorte();//seleciona
  else if(State_Menu==6 && State_Camada[1]==2 && State_Camada[2]==1 && State_Camada[3]==6 && State_Camada[4]==1)MenuParamCorte();//altera 
  else if(State_Menu==5 && State_Camada[1]==2 && State_Camada[2]==1 && State_Camada[3]==6 && State_Camada[4]==2)MenuParamSelector();//seleciona
  else if(State_Menu==6 && State_Camada[1]==2 && State_Camada[2]==1 && State_Camada[3]==6 && State_Camada[4]==2)MenuParamSelector();//altera 
  else Error();

  display.setCursor(POS_Col_InfoLine, POS_Lin_InfoLine);
  display.print(InfoLine);
  
  if(isPrinting == 1)display.fillCircle(121, 57, 3, 1);
  else if (isPrinting == 0)display.drawCircle(121, 57, 3, 1);
}