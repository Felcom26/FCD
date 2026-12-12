#ifndef INTERRUPTS_H
#define INTERRUPTS_H

#include <Arduino.h>

// --- Declaração das Funções ISR ---

void Back_Press();
void Enter_Press();
void Down_Press();
void Up_Press();

void setupInterrupts(); 

//Declaração interpretação de botões

void Back_N();
void Enter_N();
void Down_N();
void Up_N();

void Minus_Mat();
void Plus_Mat();
void Minus_Cor();
void Plus_Cor();

void Minus_Steps();
void Plus_Steps();

void Minus_Current();
void Plus_Current();
void Minus_MicroStep();
void Plus_MicroStep();
void Bool_TMCmode();

void Minus_Angsel();
void Plus_Angsel();

void Minus_Angcutter();
void Plus_Angcutter();

void Minus_Velmax();
void Plus_Velmax();
void Minus_Velextr();
void Plus_Velextr();
void Minus_Velretr();
void Plus_Velretr();
void Minus_Velhome();
void Plus_Velhome();
void Minus_DExtru();
void Plus_DExtru();
void Minus_DRetra();
void Plus_DRetra();
void Minus_DCorte();
void Plus_DCorte();
void Minus_DPark();
void Plus_DPark();


#endif