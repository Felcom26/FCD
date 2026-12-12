#ifndef GCODES_H
#define GCODES_H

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
#include "functions.h"

void G1(String cmd);
void M500(String cmd);
void G28(String cmd);
void T(String cmd);
void ST(String cmd);
void SP(String cmd);
void L(String cmd);
void U(String cmd);
void P(String cmd);
void FC(String cmd);
void RFS(String cmd);


#endif