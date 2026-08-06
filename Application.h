/*
 * Application.h
 *
 *  Created on: Apr 23, 2025
 *      Author: adity
 */

#ifndef APPLICATION_H_
#define APPLICATION_H_
#include <HAL/Timer.h>
#include <HAL/HAL.h>
#include <HAL/Graphics.h>

enum _GameState
{
    TITLE_SCREEN, MENU_SCREEN, GAME_SCREEN, INSTRUCTIONS_SCREEN
};
typedef enum _GameState GameState;
enum _Cursor
{
    CURSOR_0 = 0, CURSOR_1 = 1, CURSOR_2 = 2
};
typedef enum _Cursor Cursor;

enum _Color { RED, GREEN, BLUE, BLACK};
typedef enum _Color Color;

struct _Application {
  // Put your application members and FSM state variables here!
  // =========================================================================
  bool firstCall;

  GameState state;
  Cursor cursor;
  Color Preview_color;
  uint16_t Rcount;
  uint16_t Bcount;
  uint16_t Gcount;
  uint32_t PotVal;

  bool BB1Tap;
  bool BB2Tap;
  bool JSBTap;

  SWTimer timer;



};
typedef struct _Application Application;

// Called only a single time - inside of main(), where the application is
// constructed
Application Application_construct();

// Called once per super-loop of the main application.
void Application_loop(Application* app, HAL* hal);


// Generic circular increment function
uint32_t CircularIncrement(uint32_t value, uint32_t maximum);

//Screens:
//Title:
void proj3_main_showTitleScreen(GFX* gfx_p);
void proj3_main_handleTitleScreen(Application* app_p, HAL* hal_p);

//Menu
void proj3_main_showMenuScreen(GFX* gfx_p);
void proj3_main_handleMenuScreen(Application* app_p, HAL* hal_p);

//Pot Config
void initADC();
void startADC();
void initPot();
void getPotVal(uint_fast16_t *val);
uint32_t getAveragePotVal();
uint32_t normalizePotVal(uint32_t raw);



//Instructions
void proj3_main_showInstructionsScreen(GFX* gfx_p);
void proj3_main_handleInstructionsScreen(Application* app_p, HAL* hal_p);

//Initializing game
void proj3_main_showGameScreen(GFX* gfx_p);
void proj3_main_handleGameScreen(Application* app_p, HAL* hal_p);
void proj3_main_updateGameScreen(Application* app_p, GFX* gfx_p);

#endif /* APPLICATION_H_ */
