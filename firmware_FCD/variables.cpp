#include "variables.h"
#include <hardware/sync.h>
#include <LittleFS.h>

// --- Variáveis Menus ---
volatile int State_Menu = 0;
volatile int State_Camada[] = {0,0,0,0,0,0,0};
const int Max_Menu = 6;
int Max_Camada[] = {0,0,0,0,0,0,0};
bool volatile NeedToUpdate = 0;
String InfoLine;

// --- Variáveis de Parâmentros ---
int Dist_Corte[NUM_TOOLS] = {50,50,50,50,50,50};
int Dist_Retra[NUM_TOOLS] = {1680,1680,1680,1680,1680,1680};
int Dist_Extru[NUM_TOOLS] = {1670,1670,1670,1670,1670,1670};
int Dist_Park[NUM_TOOLS]  = {69,94,118,143,167,192};
float Steps_mm[NUM_TOOLS] = {418,435,435,435,435,435};
int Ang_Selector[(NUM_TOOLS+1)] = {167,146,126,106,86,66,35};
int Ang_Cutter[3] = {158,73,5};
float Vel_MAX = 110;//***
float Vel_Extr = 100;//***
float Vel_Retr = 100;//***
float Vel_Home = 10;//***
float Last_G_Vel = Vel_MAX;
int TMC_Corrente = 1000;//***
int TMC_Micropasso = MicropassoDisponivel[Micropasso_Index];
bool TMC_Modo = 1;//Modo SpreadCycle
int Micropasso_Index = 4;// Equivalente a 16 ***

volatile bool Estado_FS[NUM_SENSORES] = {false};


// --- Variáveis de Controle Serial
String comandoSerial = "";
volatile bool comandoPronto = 0;
volatile bool system_busy = 0;
volatile bool motor_busy = 0;
volatile bool selector_busy = 0;
volatile bool cutter_busy = 0;


// --- Variáveis de Máquina de Estados
volatile int loading_State = 0;
volatile int homing_State = 0;
volatile int runout_State = 0;
volatile int homing_Dir = 1;
volatile bool homing_SenTarget = 1;
volatile int homing_Sensor = 8;
volatile int homing_Target = -1;
bool homing_Simples = false; 
unsigned long tempoSensorHoming = 0;
volatile long distanceToGo = 0;
volatile int Pos_SM_Tool = 0;
int Tool_Selected = -1;
int Tool_Target = -1;
int Tool_Target_L = -1;
int Tool_Runout = -1;
volatile bool isPrinting = 0;

// --- Variáveis Servos ---
bool F_T_Sel = 0;
bool F_T_Cut = 0;
bool Test_Selector = 0;
bool Test_Cutter = 0;
int Cutter_TargetAngle = Ang_Cutter[0];
int Cutter_CurrentAngle = Ang_Cutter[0];
int Selector_TargetAngle = Ang_Selector[6];
int Selector_CurrentAngle = Ang_Selector[6];
unsigned long Cutter_LastMoveTime = 0;
unsigned long Selector_LastMoveTime = 0;


// --- Variáveis Material/Cores ---
String MatTool[NUM_TOOLS];
String CorTool[NUM_TOOLS];
int Mat_Tool_Index[NUM_TOOLS];//***
int Cor_Tool_Index[NUM_TOOLS];//***
bool Mat_State[NUM_TOOLS] = {false};//***
bool modo_Load = 0;

const char* MatDisponivel[] = {"   ","PLA","ABS","PET","TPU","TRI","ASA"};
const char* CorDisponivel[] = {"   ","BLK","WHI","BLU","RED","GRE","YEL","ORA","GLD","SIL"};
const int MicropassoDisponivel[] = {1,2,4,8,16,32,64,128,256};
const int pinosSensores[NUM_SENSORES] = {FS_0, FS_1, FS_2, FS_3, FS_4, FS_5, FS_6, FS_7, FS_OUT};
const int NUM_MAT = sizeof(MatDisponivel) / sizeof(MatDisponivel[0]);
const int NUM_COR = sizeof(CorDisponivel) / sizeof(CorDisponivel[0]);
const int NUM_MICROSTEP = sizeof(MicropassoDisponivel) / sizeof(MicropassoDisponivel[0]);

// --- Definição dos Objetos de Hardware ---
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
TMC2209Stepper driver1(&Serial1, R_SENSE, DRIVER_ADDRESS);
//TMC2209Stepper driver2(&Serial2, R_SENSE, DRIVER_ADDRESS);
AccelStepper stepper1(1, STEP0_PIN, DIR0_PIN);
CRGB leds[NUM_LEDS];
Servo SelectorServo;
Servo CutterServo;
mutex_t stepper_mutex;
