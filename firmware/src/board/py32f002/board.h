/**************************************************************************************************
 * @file    board.h
 * @author  Janis Zaharans
 * @brief   Board header file.
 **************************************************************************************************/

#ifndef _BOARD_H_
#define _BOARD_H_

/* > Includes *************************************************************************************/
#include <stdint.h>
#include <stdbool.h>
#include "py32f0xx_hal.h"

/* > Definitions **********************************************************************************/

// Pins & peripherals

// Buzzer
#define BUZZER_PIN               GPIO_PIN_2
#define BUZZER_PORT              GPIOB
#define BUZZER_GPIO_AF           GPIO_AF2_TIM1
#define BUZZER_TIM               TIM1
#define BUZZER_TIM_CH            TIM_CHANNEL_3
#define BUZZER_TIM_CLK_ENABLE()  __HAL_RCC_TIM1_CLK_ENABLE()

// Buttons
#define BTN_COUNT       (4)
#define RED_BTN_PIN     GPIO_PIN_7
#define RED_BTN_PORT    GPIOB
#define GREEN_BTN_PIN   GPIO_PIN_1
#define GREEN_BTN_PORT  GPIOB
#define YELLOW_BTN_PIN  GPIO_PIN_0
#define YELLOW_BTN_PORT GPIOA
#define BLUE_BTN_PIN    GPIO_PIN_4
#define BLUE_BTN_PORT   GPIOA

// LEDs
#define LED_COUNT       (4)
#define RED_LED_PIN     GPIO_PIN_1
#define RED_LED_PORT    GPIOC
#define GREEN_LED_PIN   GPIO_PIN_0
#define GREEN_LED_PORT  GPIOB
#define YELLOW_LED_PIN  GPIO_PIN_1
#define YELLOW_LED_PORT GPIOA
#define BLUE_LED_PIN    GPIO_PIN_6
#define BLUE_LED_PORT   GPIOA

#define LED_TIM     TIM14
#define LED_TIM_CLK_ENABLE()  __HAL_RCC_TIM14_CLK_ENABLE()
#define LED_TIM_IRQn          TIM14_IRQn


/* > Enumerations *********************************************************************************/
enum btn_e {
  RED = 0,
  GREEN,
  YELLOW,
  BLUE,
};

/* > Type Definitions *****************************************************************************/
typedef struct {
  GPIO_TypeDef* port;
  uint32_t pin;
} io_t;

/* > Function Declarations ************************************************************************/

#ifdef __cplusplus
extern "C" {
#endif

void Board_init(void);
void Board_deinit(void);
void Board_sleep(void);
void Board_standby(void);

void Buzzer_beep(uint32_t freq);
void Buzzer_stop(void);

void Led_setState(uint8_t led, bool state);

bool Key_isPress(uint8_t key);
bool Key_isRelease(uint8_t key);
bool Key_getState(uint8_t key);
void Key_flush(void);
void Key_process(void);

#ifdef __cplusplus
}
#endif

#endif // _BOARD_H_