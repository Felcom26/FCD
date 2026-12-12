#ifndef PINS_H  // Se "PINS_H" ainda não foi definido...
#define PINS_H  // ...defina "PINS_H" agora.

// --- Configurações dos Pinos dos TMC2209 ---
#define RX_PIN     1   // UART0 RX (GPIO 1)
#define TX_PIN     0   // UART0 TX (GPIO 0)
#define RX1_PIN    9   // UART1 RX (GPIO 9)
#define TX1_PIN    8   // UART1 TX (GPIO 8)
#define EN0_PIN    4
#define STEP0_PIN  3 
#define DIR0_PIN   2  
#define EN1_PIN    13
#define STEP1_PIN  7 
#define DIR1_PIN   6  

// --- Configuração Pinos I2C --- 
#define SDA_PIN    16
#define SCL_PIN    17

// --- Configuração Pinos Servo --- 
#define SERVO_CUTTER_PIN   15
#define SERVO_SELECTOR_PIN 14

// --- Configuração Pino da Fita WS2812B ---
#define LED_PIN    23  

// --- Configuração Pinos Fillament Sensor --- 
#define FS_0       19 //29
#define FS_1       20 //28
#define FS_2       21 //27
#define FS_3       22 //26
#define FS_4       26 //22
#define FS_5       27 //21
#define FS_6       28 //20
#define FS_7       29 //19
#define FS_OUT     18

// --- Definições dos Pinos dos Botões ---
#define BUT_Back   5
#define BUT_Enter  10
#define BUT_Down   12
#define BUT_Up     11

#endif 