#ifndef CONFIG_H
#define CONFIG_H

// --- Configurações Tools
#define NUM_TOOLS 6
#define NUM_SENSORES 9

// --- Configurações do OLED ---
#define SCREEN_WIDTH 128 // Largura do OLED em pixels
#define SCREEN_HEIGHT 64 // Altura do OLED em pixels (ou 32 se for o caso)
#define OLED_RESET    -1   // Pino de Reset (-1 se estiver compartilhando o reset do Arduino)
#define SCREEN_ADDRESS 0x3C
#define SCREEN_REFRESH 1000
#define POS_Linha1 13
#define POS_Linha2 23
#define POS_Linha3 33
#define POS_Linha4 43
#define POS_Linha5 53
#define POS_Coluna1 12
#define POS_Coluna2 76
#define POS_Lin_InfoLine 54
#define POS_Col_InfoLine 2

// --- Configurações dos TMC2209 ---
#define DRIVER_ADDRESS 0b00   // Endereço do TMC2209
#define R_SENSE 0.11f         // Valor do resistor sense do módulo
#define Tempo_MOT_OFF 4000
#define BASE_MICROSTEPPING 16
#define MAX_Vel_Teorico 50000
#define ACCELSTEPPER_MAX_SPEED 120000

// --- Configurações de movimento --- 
#define HOMING_RECUO_MM  5

// --- Configurações dos Servos ---
#define SERVO_MOVE_TIME 5

// --- Configurações da Fita WS2812B ---
#define NUM_LEDS   6  //  Número de LEDs = Número de Filamentos

// --- Configurações Tratamento Botões
#define Incremento_Current 50
#define Incremento_Angsel 1
#define Incremento_Angcut 1
#define Incremento_Vels 5
#define Incremento_Dist 1
#define MAX_Vels 120

#endif