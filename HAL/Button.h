/*
 * Button.h
 *
 *  Created on: Apr 6, 2021
 *      Author: leyla
 */

#ifndef HAL_BUTTON_H_
#define HAL_BUTTON_H_

#define LAUNCHPAD_S1_PORT GPIO_PORT_P1
#define LAUNCHPAD_S1_PIN GPIO_PIN1

#define LAUNCHPAD_S2_PORT GPIO_PORT_P1
#define LAUNCHPAD_S2_PIN GPIO_PIN4

#define BOOSTERPACK_S1_PORT GPIO_PORT_P5
#define BOOSTERPACK_S1_PIN GPIO_PIN1

#define BOOSTERPACK_S2_PORT GPIO_PORT_P3
#define BOOSTERPACK_S2_PIN GPIO_PIN5

#define BOOSTERPACK_JS_PORT GPIO_PORT_P4
#define BOOSTERPACK_JS_PIN GPIO_PIN1

#include <HAL/Timer.h>
#include <ti/devices/msp432p4xx/driverlib/driverlib.h>
#define DEBOUNCE_TIME_MS 5
#define PRESSED 0
#define RELEASED 1

// This structure holds the tapping status of all the buttons in our kit
typedef struct {
  bool LB1tapped;
  bool LB2tapped;
  bool BB1tapped;
  bool BB2tapped;
  bool JSBtapped;
} buttons_t;

enum _DebounceState { StableP, TransitionPR, TransitionRP, StableR };
typedef enum _DebounceState DebounceState;

struct _Button {
  uint8_t port;  // The port on the Launchpad to which this Button is mapped
  uint16_t pin;  // The pin  on the Launchpad to which this Button is mapped

  // Keeps track of FSM progress in the Debouncing FSM
  DebounceState debounceState;

  // The timer which is used to wait out a bouncy input
  SWTimer timer;

  // The outputs of the FSM.
  int pushState;  // The output of the debouncing FSM (PRESSED or RELEASED)
  bool isTapped;  // The output of the buttonpushed FSM (true or false).
};
typedef struct _Button Button;
// This function initializes all buttons
void initButtons();

Button Button_construct(uint8_t port, uint16_t pin);

bool Button_isTapped(Button* button);
void Button_refresh(Button* button);
bool Button_isPressed(Button* button);

// This function updates the tapping status of all the buttons
buttons_t updateButtons();

#endif /* HAL_BUTTON_H_ */
