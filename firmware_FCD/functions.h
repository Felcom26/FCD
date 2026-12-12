#ifndef FUNCTIONS_H
#define FUNCTIONS_H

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
#include "variables.h"
#include "gcodes.h"

void hardSetup();
void Update_State_FS();
void att_TMC();
void ClearInfoLine();
void Move_mm(float mm, float vel, int tool_index);
void Move_mm(float mm, int tool_index);
void Select_Tool(int tool);
void Pos_Cutter(int pos);
void Move_SelectorServo();
void Move_CutterServo();
long mm_to_step(float mm, int tool_index);
long mmS_to_stepS(float vel, int tool_index);

void checarComandosKlipper();
float parseGcodeValue(String &cmd, char code, float defaultVal);
void processarComando(String cmd);
void gerenciarToolChange();
void gerenciarLoad();
void gerenciarRunout();
void PrintControl();
//void IniciarHoming(int tool_index, int direction, int sensor_index = 8);

void IniciarHoming(int tool_index, int direction, int sensor_index, bool simples = false);

void Load_Tool(int tool_index);
void Unload_Tool(int tool_index);
int EndlessSpoolFinder(int toolAtual);

void checarEstadoBusy();
void updateARGB();
void testFSs();

// --- Funções de salvamento de variáveis ---
void saveSettings();
void loadSettings();
//void resetFactorySettings();
void saveState();
void loadState();


#endif