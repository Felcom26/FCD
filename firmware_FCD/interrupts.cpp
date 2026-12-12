#include "pins.h"
#include "config.h"

#include "menus.h"
#include "interrupts.h"
#include "variables.h"
#include "functions.h"

#define DEBOUNCE_TIME_MS 200

static volatile unsigned long lastInterruptTime_Back = 0; 
static volatile unsigned long lastInterruptTime_Enter = 0;
static volatile unsigned long lastInterruptTime_Down = 0;
static volatile unsigned long lastInterruptTime_Up = 0;

void Back_N(){
  if(State_Menu > 0){
    State_Camada[State_Menu] = 0;
    State_Menu--;
  }
  //else {
  //   State_Menu = Max_Menu;
  // }
}
void Enter_N(){
  if(State_Menu < Max_Menu){
    State_Menu++;
  }
}
void Down_N(){
  if(State_Camada[State_Menu] > 0){
    State_Camada[State_Menu]--;
  }
  else {
    State_Camada[State_Menu] = Max_Camada[State_Menu];
  }
}
void Up_N(){
  if(State_Camada[State_Menu] < Max_Camada[State_Menu]){
    State_Camada[State_Menu]++;
  }
  else {
    State_Camada[State_Menu] = 0;
  }
}
void Minus_Mat(){
  if(Mat_Tool_Index[State_Camada[2]] > 0){
    Mat_Tool_Index[State_Camada[2]]--;
  }
  else {
    Mat_Tool_Index[State_Camada[2]] = (NUM_MAT-1);
  }
}
void Plus_Mat(){
  if(Mat_Tool_Index[State_Camada[2]] < (NUM_MAT-1)){
    Mat_Tool_Index[State_Camada[2]]++;
  }
  else {
    Mat_Tool_Index[State_Camada[2]] = 0;
  }
}
void Minus_Cor(){
  if(Cor_Tool_Index[State_Camada[2]] > 0){
    Cor_Tool_Index[State_Camada[2]]--;
  }
  else {
     Cor_Tool_Index[State_Camada[2]] = (NUM_COR-1);
  }
}
void Plus_Cor(){
  if(Cor_Tool_Index[State_Camada[2]] < (NUM_COR-1)){
    Cor_Tool_Index[State_Camada[2]]++;
  }
  else {
    Cor_Tool_Index[State_Camada[2]] = 0;
  }
}
void Minus_Steps(){
  Steps_mm[State_Camada[3]]--;
}
void Plus_Steps(){
  Steps_mm[State_Camada[3]]++;
}
void Minus_Current(){
  TMC_Corrente = TMC_Corrente - Incremento_Current;
}
void Plus_Current(){
  TMC_Corrente = TMC_Corrente + Incremento_Current;
}
void Minus_MicroStep(){
  if(Micropasso_Index > 0){
    Micropasso_Index--;
  }
  else {
     Micropasso_Index = (NUM_MICROSTEP-1);
  }
}
void Plus_MicroStep(){
  if(Micropasso_Index < (NUM_MICROSTEP-1)){
    Micropasso_Index++;
  }
  else {
    Micropasso_Index = 0;
  }
}
void Bool_TMCmode(){
  TMC_Modo = !TMC_Modo;
}
void Minus_Angsel(){
  if(Ang_Selector[State_Camada[5]] > 0){
    Ang_Selector[State_Camada[5]] = Ang_Selector[State_Camada[5]] - Incremento_Angsel;
  }
  else {
     Ang_Selector[State_Camada[5]] = 180;
  }
}
void Plus_Angsel(){
  if(Ang_Selector[State_Camada[5]] < 180){
    Ang_Selector[State_Camada[5]] = Ang_Selector[State_Camada[5]] + Incremento_Angsel;
  }
  else {
    Ang_Selector[State_Camada[5]] = 0;
  }
}
void Minus_Angcutter(){
  if(Ang_Cutter[State_Camada[5]] > 0){
    Ang_Cutter[State_Camada[5]] = Ang_Cutter[State_Camada[5]] - Incremento_Angcut;
  }
  else {
     Ang_Cutter[State_Camada[5]] = 180;
  }
}
void Plus_Angcutter(){
  if(Ang_Cutter[State_Camada[5]] < 180){
    Ang_Cutter[State_Camada[5]] = Ang_Cutter[State_Camada[5]] + Incremento_Angcut;
  }
  else {
    Ang_Cutter[State_Camada[5]] = 0;
  }
}
void Minus_Velmax(){
  if(Vel_MAX > 0){
    Vel_MAX = Vel_MAX - Incremento_Vels;
  }
  else {
    Vel_MAX = MAX_Vels;
  }
}
void Plus_Velmax(){
  if(Vel_MAX < MAX_Vels){
    Vel_MAX = Vel_MAX + Incremento_Vels;
  }
  else {
    Vel_MAX = 0;
  }
}
void Minus_Velextr(){
    if(Vel_Extr > 0){
    Vel_Extr = Vel_Extr - Incremento_Vels;
  }
  else {
    Vel_Extr = MAX_Vels;
  }
}
void Plus_Velextr(){
  if(Vel_Extr < MAX_Vels){
    Vel_Extr = Vel_Extr + Incremento_Vels;
  }
  else {
    Vel_Extr = 0;
  }
}
void Minus_Velretr(){
    if(Vel_Retr > 0){
    Vel_Retr = Vel_Retr - Incremento_Vels;
  }
  else {
    Vel_Retr = MAX_Vels;
  }
}
void Plus_Velretr(){
  if(Vel_Retr < MAX_Vels){
    Vel_Retr = Vel_Retr + Incremento_Vels;
  }
  else {
    Vel_Retr = 0;
  }
}
void Minus_Velhome(){
  if(Vel_Home > 0){
    Vel_Home = Vel_Home - Incremento_Vels;
  }
  else {
     Vel_Home = MAX_Vels;
  }
}
void Plus_Velhome(){
  if(Vel_Home < MAX_Vels){
    Vel_Home = Vel_Home + Incremento_Vels;
  }
  else {
    Vel_Home = 0;
  }
}
void Minus_DExtru(){
  Dist_Extru[State_Camada[3]] = Dist_Extru[State_Camada[3]] - Incremento_Dist;
}
void Plus_DExtru(){
  Dist_Extru[State_Camada[3]] = Dist_Extru[State_Camada[3]] + Incremento_Dist;
}
void Minus_DRetra(){
  Dist_Retra[State_Camada[3]] = Dist_Retra[State_Camada[3]] - Incremento_Dist;
}
void Plus_DRetra(){
  Dist_Retra[State_Camada[3]] = Dist_Retra[State_Camada[3]] + Incremento_Dist;
}
void Minus_DCorte(){
  Dist_Corte[State_Camada[3]] = Dist_Corte[State_Camada[3]] - Incremento_Dist;
}
void Plus_DCorte(){
  Dist_Corte[State_Camada[3]] = Dist_Corte[State_Camada[3]] + Incremento_Dist;
}
void Minus_DPark(){
  Dist_Park[State_Camada[3]] = Dist_Park[State_Camada[3]] - Incremento_Dist;
}
void Plus_DPark(){
  Dist_Park[State_Camada[3]] = Dist_Park[State_Camada[3]] + Incremento_Dist;
}


// --- Implementação das Funções ISR ---
void Back_Press(){ 
  unsigned long now = millis();
  if (now - lastInterruptTime_Back > DEBOUNCE_TIME_MS) {
    lastInterruptTime_Back = now;
    NeedToUpdate = 1;
    if(State_Menu==0)saveState();
    Back_N();
    Test_Cutter = 0;
    Test_Selector = 0;
  }
}

void Enter_Press(){
  unsigned long now = millis();
  if (now - lastInterruptTime_Enter > DEBOUNCE_TIME_MS) {
    lastInterruptTime_Enter = now;
    NeedToUpdate = 1;
    if     (State_Menu==4 && State_Camada[1]==1)State_Menu = 3;//Tratamento ok material/cor
    else if(State_Menu==3 && State_Camada[1]==0 && State_Camada[2]==0){State_Menu = 0;Load_Tool(State_Camada[3]);InfoLine = String("Loaded:") + Tool_Target;}
    else if(State_Menu==3 && State_Camada[1]==0 && State_Camada[2]==1){State_Menu = 0;Unload_Tool(State_Camada[3]);InfoLine = String("Unloaded:") + Tool_Target;}
    else if(State_Menu==4 && State_Camada[1]==2 && State_Camada[2]==0)State_Menu = 3;//Tratamento ok steps
    else if(State_Menu==4 && State_Camada[1]==2 && State_Camada[2]==2){State_Menu = 3;att_TMC();}//Tratamento ok tmc
    else if(State_Menu==5 && State_Camada[1]==2 && State_Camada[2]==1 && State_Camada[3]<6)State_Menu = 4;
    else if(State_Menu==6 && State_Camada[1]==2 && State_Camada[2]==1 && State_Camada[3]==6 && State_Camada[4]==0)State_Menu = 5;//Tratamento ok vels 
    else if(State_Menu==5 && State_Camada[1]==2 && State_Camada[2]==1 && State_Camada[3]==6 && State_Camada[4]==1 && State_Camada[5] == 3)Test_Cutter = !Test_Cutter;
    else if(State_Menu==5 && State_Camada[1]==2 && State_Camada[2]==1 && State_Camada[3]==6 && State_Camada[4]==2 && State_Camada[5] == 7)Test_Selector = !Test_Selector;
    else if(State_Menu==6 && State_Camada[1]==2 && State_Camada[2]==1 && State_Camada[3]==6 && State_Camada[4]==1 && State_Camada[5] < 3)State_Menu = 5;//Tratamento ok angcut 
    else if(State_Menu==6 && State_Camada[1]==2 && State_Camada[2]==1 && State_Camada[3]==6 && State_Camada[4]==2 && State_Camada[5] < 7)State_Menu = 5;//Tratamento ok angsel
    else Enter_N();
  }
}

void Down_Press(){
  unsigned long now = millis();
  if (now - lastInterruptTime_Down > DEBOUNCE_TIME_MS) {
    lastInterruptTime_Down = now;
    NeedToUpdate = 1;
    if(State_Menu==0)IniciarHoming(0, 1, 8);
    else if(State_Menu==4 && State_Camada[1]==1 && State_Camada[3]==0)Minus_Mat();
    else if(State_Menu==4 && State_Camada[1]==1 && State_Camada[3]==1)Minus_Cor();
    else if(State_Menu==4 && State_Camada[1]==2 && State_Camada[2]==0)Minus_Steps();
    else if(State_Menu==4 && State_Camada[1]==2 && State_Camada[2]==2 && State_Camada[3]==0)Minus_Current();
    else if(State_Menu==4 && State_Camada[1]==2 && State_Camada[2]==2 && State_Camada[3]==1)Minus_MicroStep();
    else if(State_Menu==4 && State_Camada[1]==2 && State_Camada[2]==2 && State_Camada[3]==2)Bool_TMCmode();
    else if(State_Menu==5 && State_Camada[1]==2 && State_Camada[2]==1 && State_Camada[3]<6 && State_Camada[4]==0)Minus_DCorte();
    else if(State_Menu==5 && State_Camada[1]==2 && State_Camada[2]==1 && State_Camada[3]<6 && State_Camada[4]==1)Minus_DRetra();
    else if(State_Menu==5 && State_Camada[1]==2 && State_Camada[2]==1 && State_Camada[3]<6 && State_Camada[4]==2)Minus_DExtru();
    else if(State_Menu==5 && State_Camada[1]==2 && State_Camada[2]==1 && State_Camada[3]<6 && State_Camada[4]==3)Minus_DPark();
    else if(State_Menu==6 && State_Camada[1]==2 && State_Camada[2]==1 && State_Camada[3]==6 && State_Camada[4]==0 && State_Camada[5]==0)Minus_Velmax();
    else if(State_Menu==6 && State_Camada[1]==2 && State_Camada[2]==1 && State_Camada[3]==6 && State_Camada[4]==0 && State_Camada[5]==1)Minus_Velextr();
    else if(State_Menu==6 && State_Camada[1]==2 && State_Camada[2]==1 && State_Camada[3]==6 && State_Camada[4]==0 && State_Camada[5]==2)Minus_Velretr();
    else if(State_Menu==6 && State_Camada[1]==2 && State_Camada[2]==1 && State_Camada[3]==6 && State_Camada[4]==0 && State_Camada[5]==3)Minus_Velhome();
    else if(State_Menu==6 && State_Camada[1]==2 && State_Camada[2]==1 && State_Camada[3]==6 && State_Camada[4]==1 && State_Camada[5] < 3)Minus_Angcutter();
    else if(State_Menu==6 && State_Camada[1]==2 && State_Camada[2]==1 && State_Camada[3]==6 && State_Camada[4]==2 && State_Camada[5] < 7)Minus_Angsel();
    else Down_N();
  }
}

void Up_Press(){
  unsigned long now = millis();
  if (now - lastInterruptTime_Up > DEBOUNCE_TIME_MS) {
    lastInterruptTime_Up = now;
    NeedToUpdate = 1;
    if(State_Menu==0)IniciarHoming(0, -1, 8);
    else if(State_Menu==4 && State_Camada[1]==1 && State_Camada[3]==0)Plus_Mat();
    else if(State_Menu==4 && State_Camada[1]==1 && State_Camada[3]==1)Plus_Cor();
    else if(State_Menu==4 && State_Camada[1]==2 && State_Camada[2]==0)Plus_Steps();
    else if(State_Menu==4 && State_Camada[1]==2 && State_Camada[2]==2 && State_Camada[3]==0)Plus_Current();
    else if(State_Menu==4 && State_Camada[1]==2 && State_Camada[2]==2 && State_Camada[3]==1)Plus_MicroStep();
    else if(State_Menu==4 && State_Camada[1]==2 && State_Camada[2]==2 && State_Camada[3]==2)Bool_TMCmode();
    else if(State_Menu==5 && State_Camada[1]==2 && State_Camada[2]==1 && State_Camada[3]<6 && State_Camada[4]==0)Plus_DCorte();
    else if(State_Menu==5 && State_Camada[1]==2 && State_Camada[2]==1 && State_Camada[3]<6 && State_Camada[4]==1)Plus_DRetra();
    else if(State_Menu==5 && State_Camada[1]==2 && State_Camada[2]==1 && State_Camada[3]<6 && State_Camada[4]==2)Plus_DExtru();
    else if(State_Menu==5 && State_Camada[1]==2 && State_Camada[2]==1 && State_Camada[3]<6 && State_Camada[4]==3)Plus_DPark();
    else if(State_Menu==6 && State_Camada[1]==2 && State_Camada[2]==1 && State_Camada[3]==6 && State_Camada[4]==0 && State_Camada[5]==0)Plus_Velmax();
    else if(State_Menu==6 && State_Camada[1]==2 && State_Camada[2]==1 && State_Camada[3]==6 && State_Camada[4]==0 && State_Camada[5]==1)Plus_Velextr();
    else if(State_Menu==6 && State_Camada[1]==2 && State_Camada[2]==1 && State_Camada[3]==6 && State_Camada[4]==0 && State_Camada[5]==2)Plus_Velretr();
    else if(State_Menu==6 && State_Camada[1]==2 && State_Camada[2]==1 && State_Camada[3]==6 && State_Camada[4]==0 && State_Camada[5]==3)Plus_Velhome();
    else if(State_Menu==6 && State_Camada[1]==2 && State_Camada[2]==1 && State_Camada[3]==6 && State_Camada[4]==1 && State_Camada[5] < 3)Plus_Angcutter();
    else if(State_Menu==6 && State_Camada[1]==2 && State_Camada[2]==1 && State_Camada[3]==6 && State_Camada[4]==2 && State_Camada[5] < 7)Plus_Angsel();
    else Up_N();
  }
}

// --- Função para Configurar as Interrupções ---
void setupInterrupts() {
  pinMode(BUT_Back, INPUT_PULLUP);
  pinMode(BUT_Enter, INPUT_PULLUP);
  pinMode(BUT_Down, INPUT_PULLUP);
  pinMode(BUT_Up, INPUT_PULLUP);

  // Usa as funções ISR declaradas em interrupts.h
  attachInterrupt(digitalPinToInterrupt(BUT_Back), Back_Press, FALLING); 
  attachInterrupt(digitalPinToInterrupt(BUT_Enter), Enter_Press, FALLING);
  attachInterrupt(digitalPinToInterrupt(BUT_Down), Down_Press, FALLING);
  attachInterrupt(digitalPinToInterrupt(BUT_Up), Up_Press, FALLING);

  Serial.println("Interrupcoes dos botoes configuradas."); // Feedback útil
}