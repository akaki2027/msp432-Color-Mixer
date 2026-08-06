// Starter code for Project 3. Good luck!

/* TI includes */
#include <LcdDriver/Crystalfontz128x128_ST7735.h>
#include <ti/devices/msp432p4xx/driverlib/driverlib.h>
#include <ti/grlib/grlib.h>

/* Standard includes */
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>

/* HAL and App includes */
#include "HAL/Button.h"
#include "HAL/LED.h"
#include "HAL/Timer.h"
#include "HAL/HAL.h"
#include <Application.h>


//Defines
#define TITLE_SCREEN_WAIT 3000
#define ADC_MIN 1800
#define ADC_MAX 12000





void initialize();
void initGraphics(Graphics_Context *g_sContext_p);
void main_loop(Graphics_Context *g_sContext_p, Application* app, HAL* hal);
void sleep();

int main(void) {
  initialize();
  HAL hal = HAL_construct();
  Application app = Application_construct();
  Graphics_Context g_sContext;
    initGraphics(&g_sContext);
  proj3_main_showTitleScreen(&hal.gfx);
  /* Graphics context. Works in the same as it did in the previous projects.
     You may choose to make a HAL struct and store the Graphics context in there
     instead. You may also choose to use the GFX struct from Guess the Color. */


  while (1) {
    sleep();
   app.PotVal = getAveragePotVal();
   app.PotVal = normalizePotVal(app.PotVal);
    main_loop(&g_sContext,&app,&hal);
  }
}

Application Application_construct() {
  Application app;

  app.state = TITLE_SCREEN;
  app.cursor = CURSOR_0;
  app.Preview_color = BLACK;
  app.Rcount = 10;
  app.Bcount = 10;
  app.Gcount = 10;
  app.BB1Tap = false;
  app.BB2Tap = false;
  app.JSBTap = false;
  app.PotVal = 0;

  app.timer = SWTimer_construct(TITLE_SCREEN_WAIT);//pausing screen for 3 seconds to menu
          SWTimer_start(&app.timer);

  return app;
}

void sleep() {
  // The Launchpad Green LED is used to signify the processor is in low-power
  // mode. From the human perspective, it should seem the processor is always
  // asleep except for fractions of second here and there.

  TurnOn_LLG();
  // Enters the Low Power Mode 0 - the processor is asleep and only responds to
  // interrupts
  PCM_gotoLPM0();
  TurnOff_LLG();
}
void main_loop(Graphics_Context *g_sContext_p, Application* app_p, HAL* hal_p) {
  // The first step is update the tapping status of all buttons
  buttons_t buttons = updateButtons();//Stops sleeping once interupt
  app_p->BB1Tap = buttons.BB1tapped;
  app_p->BB2Tap = buttons.BB2tapped;
  app_p->JSBTap = buttons.JSBtapped;

  switch(app_p->state)
    {
    case TITLE_SCREEN:
       proj3_main_handleTitleScreen(app_p, hal_p);
                        break;
    case MENU_SCREEN:
               proj3_main_handleMenuScreen(app_p, hal_p);
               break;
    case INSTRUCTIONS_SCREEN:
               proj3_main_handleInstructionsScreen(app_p, hal_p);
                break;
    case GAME_SCREEN:
             proj3_main_handleGameScreen(app_p, hal_p);
                break;
    }

  // Do not remove this statement. This is the non-blocking code for this project
  // Tapping the Joystick push button (JSB) toggles the BoosterPack Green LED
  if (buttons.JSBtapped) Toggle_BLG();

  // TODO: You probably want to define a state variable and an enum associated
  // with it You can then control the state of your application based on the
  // hardware inputs Refer to the Guess-the-color example.


}

// Initialization part is always device dependent and therefore does not change
// much with HAL
void initialize() {
  // Stop watchdog timer
  WDT_A_hold(WDT_A_BASE);
  InitSystemTiming();

  initLEDs();
  initButtons();

  // TODO: Add other initializations here
  initADC();
  initPot();
  startADC();


 //Initializing boosterpack RGB
  GPIO_setAsOutputPin(GPIO_PORT_P2, GPIO_PIN6);//RED
  GPIO_setOutputLowOnPin(GPIO_PORT_P2, GPIO_PIN6);
  GPIO_setAsPeripheralModuleFunctionOutputPin(GPIO_PORT_P2, GPIO_PIN6, GPIO_PRIMARY_MODULE_FUNCTION);
  GPIO_setAsOutputPin(GPIO_PORT_P2, GPIO_PIN4);//GREEN
  GPIO_setOutputLowOnPin(GPIO_PORT_P2, GPIO_PIN4);
  GPIO_setAsPeripheralModuleFunctionOutputPin(GPIO_PORT_P2, GPIO_PIN4, GPIO_PRIMARY_MODULE_FUNCTION);
  GPIO_setAsOutputPin(GPIO_PORT_P5, GPIO_PIN6);//BLUE
  GPIO_setOutputLowOnPin(GPIO_PORT_P5, GPIO_PIN6);
  GPIO_setAsPeripheralModuleFunctionOutputPin(GPIO_PORT_P5, GPIO_PIN6, GPIO_PRIMARY_MODULE_FUNCTION);
}

//Initializiing ADC
void initADC() {
    ADC14_enableModule();
    ADC14_initModule(ADC_CLOCKSOURCE_SYSOSC,
                     ADC_PREDIVIDER_1,
                     ADC_DIVIDER_1,
                      0 );
    ADC14_configureMultiSequenceMode(ADC_MEM0, ADC_MEM1, true);
    ADC14_enableSampleTimer(ADC_AUTOMATIC_ITERATION);
}

void startADC() {
   // Starts the ADC with the first conversion
   // in repeat-mode, subsequent conversions run automatically
   ADC14_enableConversion();
   ADC14_toggleConversionTrigger();
}

//Starting peripheral for potentiometer
void initPot()
{
    ADC14_configureConversionMemory(ADC_MEM0,
                                      ADC_VREFPOS_AVCC_VREFNEG_VSS,
                                      ADC_INPUT_A6,
                                      ADC_NONDIFFERENTIAL_INPUTS);
        GPIO_setAsPeripheralModuleFunctionInputPin(GPIO_PORT_P4,
                                                   GPIO_PIN7,
                                                   GPIO_TERTIARY_MODULE_FUNCTION);
}

//Reading Pot value
void getPotVal(uint_fast16_t *val) {
    *val = ADC14_getResult(ADC_MEM0);
}

//Averages out the pot values
//Test different sample values
uint32_t getAveragePotVal() {
    uint32_t sum = 0;
    const int samples = 32;
    int i;
    for (i = 0; i < samples; i++) {
        sum += ADC14_getResult(ADC_MEM0);
    }
    return sum / samples;
}

//Normalizes the pot by assigning to a 0 to 100 scale
uint32_t normalizePotVal(uint32_t raw) {

    if (raw < ADC_MIN) raw = ADC_MIN;
    if (raw > ADC_MAX) raw = ADC_MAX;

    //making it 0 to 100
    return ((raw - ADC_MIN) * 100) / (ADC_MAX - ADC_MIN);
}

//Initializing graphics
void initGraphics(Graphics_Context *g_sContext_p) {
  // initializing the display
  Crystalfontz128x128_Init();
  Crystalfontz128x128_SetOrientation(LCD_ORIENTATION_UP);

  // setting up the graphics
  Graphics_initContext(g_sContext_p, &g_sCrystalfontz128x128,
                       &g_sCrystalfontz128x128_funcs);
  Graphics_setFont(g_sContext_p, &g_sFontFixed6x8);

  // set colors
  Graphics_setForegroundColor(g_sContext_p, GRAPHICS_COLOR_BLACK);
  Graphics_setBackgroundColor(g_sContext_p, GRAPHICS_COLOR_WHITE);

  // apply changes by clearing background
  Graphics_clearDisplay(g_sContext_p);
}

//Showing title screen
void proj3_main_showTitleScreen(GFX* gfx_p)
{
    GFX_clear(gfx_p);
        Graphics_setForegroundColor(gfx_p, GRAPHICS_COLOR_WHITE);
        GFX_print(gfx_p, "Color Mixer!", 0, 0);
        GFX_print(gfx_p, "By: Aditya Kaki   ", 2, 0);

}

//Title screen switches based off of an interrupt and goes to menu screen
void proj3_main_handleTitleScreen(Application* app_p, HAL* hal_p)
{
    buttons_t buttons = updateButtons();
    if(app_p->BB1Tap || app_p->BB2Tap || app_p->JSBTap)
    {
        app_p->state = MENU_SCREEN;
        proj3_main_showMenuScreen(&hal_p->gfx);
    }
}

//Showing the menu screen
void proj3_main_showMenuScreen(GFX* gfx_p)
{
    GFX_clear(gfx_p);
    Graphics_setForegroundColor(gfx_p, GRAPHICS_COLOR_WHITE);
    GFX_print(gfx_p, "Press BB1 to Start.",4,0);
    GFX_print(gfx_p, "Press BB2 to view ",5 , 0);
    GFX_print(gfx_p, "Instructions.",6,0);
}

//Lets user go to the game or instructions screen based on BB2 and BB1
void proj3_main_handleMenuScreen(Application* app_p, HAL* hal_p)
{
    buttons_t buttons = updateButtons();
    if(app_p->BB1Tap)
    {
        proj3_main_showGameScreen(&hal_p->gfx);
        app_p->state = GAME_SCREEN;
        proj3_main_handleGameScreen(app_p,hal_p);
        app_p->cursor = CURSOR_0;
    }
    else if(app_p->BB2Tap)
        {
        app_p->state = INSTRUCTIONS_SCREEN;
        proj3_main_showInstructionsScreen(&hal_p->gfx);
        }
}

//Showing the instructions screen
void proj3_main_showInstructionsScreen(GFX* gfx_p)
{
    GFX_clear(gfx_p);
    Graphics_setForegroundColor(gfx_p, GRAPHICS_COLOR_WHITE);
    GFX_print(gfx_p, "RBG Mixer:",1,0);
    GFX_print(gfx_p, "Use the potentiometer",2,0);
    GFX_print(gfx_p, "on the breadboard to ",3 , 0);
    GFX_print(gfx_p, "change the level of",4,0);
    GFX_print(gfx_p, "color. Tap BB1 change",5,0);
    GFX_print(gfx_p, "selected the color.",6,0);
    GFX_print(gfx_p, "Tap BB2 to combine",7,0);
    GFX_print(gfx_p, "all colors on BLED.",8,0);
    GFX_print(gfx_p, "Tap BB2 to return.",9,0);
}

//If BB2 is tapped the user returns back to the menu screen
void proj3_main_handleInstructionsScreen(Application* app_p, HAL* hal_p)
{
    buttons_t buttons = updateButtons();
    if(app_p->BB2Tap)
        {
        app_p->state = MENU_SCREEN;
        proj3_main_showMenuScreen(&hal_p->gfx);
        }
}

//Game screen with all pre made circles set
void proj3_main_showGameScreen(GFX* gfx_p)
{
    GFX_clear(gfx_p);
    GFX_print(gfx_p, "RBG Mixer:",1,0);
    GFX_print(gfx_p, "Preview",8,7);

    //RED Circle
    Graphics_setForegroundColor(gfx_p, GRAPHICS_COLOR_RED);
        Graphics_drawCircle(gfx_p,20, 90, 12);
        Graphics_fillCircle(gfx_p,20, 90, 12);

        //GREEN Circle
    Graphics_setForegroundColor(gfx_p, GRAPHICS_COLOR_GREEN);
      Graphics_drawCircle(gfx_p,62, 90, 12);
        Graphics_fillCircle(gfx_p,62, 90, 12);

        //BLUE Circle
        Graphics_setForegroundColor(gfx_p, GRAPHICS_COLOR_BLUE);
              Graphics_drawCircle(gfx_p,104, 90, 12);
                Graphics_fillCircle(gfx_p,104, 90, 12);

        //Preview BASE Circle
     Graphics_setForegroundColor(gfx_p, GRAPHICS_COLOR_WHITE);
     Graphics_drawCircle(gfx_p,62, 40, 18);
       Graphics_fillCircle(gfx_p,62, 40, 18);

}

//Dictating game logic by using cursor dictation and RGB calculations and assignments
//Function has its own software timer which dictates the refresh of the circle
void proj3_main_handleGameScreen(Application* app_p, HAL* hal_p)
{
    char Cmoves[20];
    static int cursorColumns[3] = {2, 9, 16};
    GFX_print(&hal_p->gfx, "^",15, cursorColumns[app_p->cursor] );

    static SWTimer previewTimer;
    static bool timerStart = false;

    //Timer Logic - Resets every 1000ms(1sec), dictates preview circle refresh
    if(!timerStart)
    {
        previewTimer = SWTimer_construct(1);
        SWTimer_start(&previewTimer);
        timerStart = true;
    }
    if(SWTimer_expired(&previewTimer)){
           uint32_t red = (app_p->Rcount*255)/100;
           uint32_t green = (app_p->Gcount*255)/100;
           uint32_t blue = (app_p->Bcount*255)/100;
           uint32_t previewColor = (red << 16) | (green << 8) | blue; //Bit assignment for RGB

           //Drawn circle
           Graphics_setForegroundColor(&hal_p->gfx, previewColor);
           Graphics_drawCircle(&hal_p->gfx,62, 40, 18);
           Graphics_fillCircle(&hal_p->gfx,62, 40, 18);
           proj3_main_updateGameScreen(app_p, &hal_p->gfx);
    }
    if (app_p->BB1Tap)// BB1 iterates the cursor
              {
        app_p->cursor = (Cursor)(((int)app_p->cursor + 1)%3);
        proj3_main_updateGameScreen(app_p, &hal_p->gfx);
              }
    if (app_p->BB2Tap)// BB2 updates the current mixed color onto the Booster pack LED
                  {
        initBoosterpackLED();
        HAL_setBoosterpackLEDColor((app_p->Rcount), (app_p->Gcount), (app_p->Bcount)); //Assigning the colors
        Toggle_BLR();//Toggle each pin
        Toggle_BLG();
        Toggle_BLB();

                  }
    //Cursor dictation
    switch (app_p->cursor)
                  {
    case CURSOR_0: //makes sure red is currently being updated
        app_p->Rcount = app_p->PotVal;
        Graphics_setForegroundColor(&(hal_p->gfx),  GRAPHICS_COLOR_RED);
                     sprintf(Cmoves, "%d", (app_p->Rcount));
                     GFX_print(&(hal_p->gfx), Cmoves, 13, 2);
        break;
    case CURSOR_1://makes sure green is currently being updated
        app_p->Gcount = app_p->PotVal;
        Graphics_setForegroundColor(&(hal_p->gfx),  GRAPHICS_COLOR_GREEN);
                    sprintf(Cmoves, "%d", app_p->Gcount);
                    GFX_print(&(hal_p->gfx), Cmoves, 13, 9);
        break;
    case CURSOR_2://makes sure Blue is currently being updated
        app_p->Bcount = app_p->PotVal;
        Graphics_setForegroundColor(&(hal_p->gfx),  GRAPHICS_COLOR_BLUE);
                     sprintf(Cmoves, "%d", app_p->Bcount);
                    GFX_print(&(hal_p->gfx), Cmoves, 13, 16);
                break;
                  }
}

//Cleans screen for redraw
void proj3_main_updateGameScreen(Application* app_p, GFX* gfx_p)
{
    static int cursorColumns[3] = {2, 9, 16};
    // Clear the cursors from any previous game screen

    GFX_print(gfx_p, "  ", 15, 2);
    GFX_print(gfx_p, "  ", 15, 9);
    GFX_print(gfx_p, "  ", 15, 16);

    // Draw the cursor
    GFX_print(gfx_p, "^",15, cursorColumns[app_p->cursor]);
}

