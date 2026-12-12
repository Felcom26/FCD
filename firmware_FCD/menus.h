#ifndef MENUS_H
#define MENUS_H

#include <Adafruit_SSD1306.h>

void updateMenu();

//Menu 0
void TelaInicial();
void Error();
//Menu 1
void MenuPrincipal();
//Menu 2
void MenuMacros();
void MenuEditMat();
void MenuConfigs();
void MenuSobre();
//Menu 3
void MenuCorte();
void MenuCarregar();
void MenuDescarregar();
void MenuMaterial();
void MenuSteps();
void MenuParametros();
void MenuTMC();
//Menu 4
void MenuParamGeral();
void MenuParamTools();
//Menu 5
void MenuParamVel();
void MenuParamCorte();
void MenuParamSelector();

#endif // MENUS_H