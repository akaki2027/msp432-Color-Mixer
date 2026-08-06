/*
 * API.c
 *
 *  Created on: Dec 29, 2019
 *      Author: Matthew Zhong
 *  Supervisor: Leyla Nazhand-Ali
 */

#include <HAL/HAL.h>
#define RED_TIMER TIMER_A0_BASE
#define RED_CHANNEL TIMER_A_CAPTURECOMPARE_REGISTER_3
#define BLU_TIMER TIMER_A2_BASE
#define BLU_CHANNEL TIMER_A_CAPTURECOMPARE_REGISTER_1
#define GRN_TIMER TIMER_A0_BASE
#define GRN_CHANNEL TIMER_A_CAPTURECOMPARE_REGISTER_1
#define PWM_PERIOD 1000


/**
 * Constructs a new API object. The API constructor should simply call the
 * constructors of each of its sub-members with the proper inputs.
 *
 * @return a properly constructed API object.
 */
HAL HAL_construct() {
  // The API object which will be returned at the end of construction
  HAL hal;

  // Initialize all LEDs by calling their constructors with correctly-defined
  // arguments.

  // Initialize all Buttons by calling their constructors with correctly-defined
  // arguments.

  hal.boosterpackS1 = Button_construct(GPIO_PORT_P5, GPIO_PIN1);  // Boosterpack S1
  hal.boosterpackS2 = Button_construct(GPIO_PORT_P3, GPIO_PIN5);  // Boosterpack S2
  hal.boosterpackJS = Button_construct(GPIO_PORT_P4, GPIO_PIN1);  // Joystick Button


  // Construct the GFX module inside of this HAL struct
  hal.gfx = GFX_construct(FG_COLOR, BG_COLOR);

  // Once we have finished building the API, return the completed struct.
  return hal;
}

/**
 * Upon every new cycle of the main super-loop, we MUST UPDATE the status of
 * all inputs. In this program, this function is called only once in the
 * Application_loop() function. Since the Application_loop() function is called
 * once per loop of the while (true) loop in main, we are effectively polling
 * all inputs once per loop.
 *
 * @param hal:  The API whose input modules we wish to refresh
 */
void HAL_refresh(HAL* hal) {

  // Refresh Boosterpack buttons
  Button_refresh(&hal->boosterpackS1);
  Button_refresh(&hal->boosterpackS2);
  Button_refresh(&hal->boosterpackJS);


}
//initializing the boosterpack leds
void initBoosterpackLED()
{
    Timer_A_PWMConfig pwmConfig;
    pwmConfig.clockSource = TIMER_A_CLOCKSOURCE_SMCLK;  //System clock
    pwmConfig.clockSourceDivider = TIMER_A_CLOCKSOURCE_DIVIDER_1;  //no division
    pwmConfig.timerPeriod = PWM_PERIOD;//1000ms
    pwmConfig.compareRegister = RED_CHANNEL;//init channel
    pwmConfig.compareOutputMode= TIMER_A_OUTPUTMODE_RESET_SET;
            pwmConfig.dutyCycle = 0;//0 duty cycle


    Timer_A_generatePWM(RED_TIMER, &pwmConfig);//initially is red

    pwmConfig.compareRegister = GRN_CHANNEL;//switch to green
    Timer_A_generatePWM(GRN_TIMER, &pwmConfig);

    pwmConfig.compareRegister = BLU_CHANNEL;//then blue
        Timer_A_generatePWM(BLU_TIMER, &pwmConfig);
}


void setDutyCycle(uint32_t timerBase, uint16_t compareRegister,uint8_t dutyCycle)// Set the duty cycle
{
    uint16_t compareVal = (dutyCycle * PWM_PERIOD)/100;
    Timer_A_setCompareValue(timerBase, compareRegister, compareVal);
}

//Assigning duty cycle to the RGB timers and channels with the input updating colors
void HAL_setBoosterpackLEDColor(uint16_t red, uint16_t green, uint16_t blue)
{
    setDutyCycle(RED_TIMER,RED_CHANNEL,red);
    setDutyCycle(GRN_TIMER,GRN_CHANNEL,green);
    setDutyCycle(BLU_TIMER,BLU_CHANNEL,blue);
}

