#ifndef VARIABLES_H
#define VARIABLES_H

#include <Arduino.h>
#include <TMCStepper.h>
#include <AccelStepper.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Servo.h>
#include <FastLED.h>
#include <hardware/sync.h>

#include "config.h"
#include "pins.h"

// --- Variáveis Menus ---
extern volatile int State_Menu;
extern volatile int State_Camada[];
extern const int Max_Menu;
extern int Max_Camada[];
extern volatile bool NeedToUpdate;
extern String InfoLine;

// --- Variáveis de Parâmentros ---
extern int Dist_Corte[NUM_TOOLS];
extern int Dist_Retra[NUM_TOOLS];
extern int Dist_Extru[NUM_TOOLS];
extern int Dist_Park[NUM_TOOLS];
extern float Steps_mm[NUM_TOOLS];
extern float Vel_MAX;
extern float Vel_Extr;
extern float Vel_Retr;
extern float Vel_Home;
extern float Last_G_Vel;
extern int TMC_Corrente;
extern int TMC_Micropasso;
extern bool TMC_Modo;
extern int Micropasso_Index;

extern volatile bool Estado_FS[NUM_SENSORES];

// --- Variáveis de Controle Serial
extern String comandoSerial;
extern volatile bool comandoPronto;
extern volatile bool system_busy;
extern volatile bool motor_busy;
extern volatile bool selector_busy;
extern volatile bool cutter_busy;

// --- Variáveis de Máquina de Estados
extern volatile int loading_State;
extern volatile int homing_State;
extern bool homing_Simples;
extern volatile int runout_State;
extern volatile int homing_Dir;
extern volatile bool homing_SenTarget;
extern volatile int homing_Sensor;
extern volatile int homing_Target;
extern unsigned long tempoSensorHoming;
extern volatile long distanceToGo;
extern volatile int Pos_SM_Tool;
extern int Tool_Selected;
extern int Tool_Target;
extern int Tool_Target_L;
extern int Tool_Runout;
extern volatile bool isPrinting;


// Variáveis Servos
extern int Ang_Selector[(NUM_TOOLS+1)];
extern int Ang_Cutter[3];
extern bool F_T_Sel;
extern bool F_T_Cut;
extern bool Test_Selector;
extern bool Test_Cutter;
extern int Cutter_TargetAngle;
extern int Cutter_CurrentAngle;
extern int Selector_TargetAngle;
extern int Selector_CurrentAngle;
extern unsigned long Cutter_LastMoveTime;
extern unsigned long Selector_LastMoveTime;

// --- Variáveis Material/Cores ---
extern String MatTool[NUM_TOOLS];
extern String CorTool[NUM_TOOLS];
extern int Mat_Tool_Index[NUM_TOOLS];
extern int Cor_Tool_Index[NUM_TOOLS];
extern bool Mat_State[NUM_TOOLS];
extern bool modo_Load;

extern const char* MatDisponivel[];
extern const char* CorDisponivel[];
extern const int MicropassoDisponivel[];
extern const int NUM_MAT;
extern const int NUM_COR;
extern const int NUM_MICROSTEP;
extern const int pinosSensores[NUM_SENSORES];

// --- ESTRUTURA DE DADOS PARA SALVAMENTO ---
struct ConfigData {
  // Parâmetros de Ferramentas
  int Dist_Corte[NUM_TOOLS];
  int Dist_Retra[NUM_TOOLS];
  int Dist_Extru[NUM_TOOLS];
  int Dist_Park[NUM_TOOLS];
  float Steps_mm[NUM_TOOLS];

  
  // Parâmetros dos Servos
  int Ang_Selector[NUM_TOOLS + 1];
  int Ang_Cutter[3];

  // Parâmetros TMC
  int TMC_Corrente;
  int Micropasso_Index; // Salvamos o índice, não o valor calculado
  bool TMC_Modo;

  // Velocidades
  float Vel_MAX;
  float Vel_Extr;
  float Vel_Retr;
  float Vel_Home;
  
  // Checagem de integridade (Magic Number)
  uint32_t magic; 
};
struct RuntimeState {
  int Tool_Selected;
  int Mat_Tool_Index[NUM_TOOLS];//***
  int Cor_Tool_Index[NUM_TOOLS];//***
  bool Mat_State[NUM_TOOLS];//***
  uint32_t magic;
};

// --- Definição dos Objetos de Hardware ---
extern Adafruit_SSD1306 display;
extern TMC2209Stepper driver1;
//extern TMC2209Stepper driver2;
extern AccelStepper stepper1;
extern CRGB leds[];
extern Servo SelectorServo;
extern Servo CutterServo;
extern mutex_t stepper_mutex;

#endif