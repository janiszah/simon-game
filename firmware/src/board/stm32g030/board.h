#ifndef _BOARD_H
#define _BOARD_H

#include <stdint.h>
#include <stdbool.h>
#include "stm32g0xx_hal.h"
#include "board_pins.h"

enum btn_e {
  RED = 0,
  GREEN,
  YELLOW,
  BLUE,
};

#define BTN_COUNT (4)
#define LED_COUNT (4)

typedef struct {
  GPIO_TypeDef* port;
  uint32_t pin;
} io_t;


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

#endif // _BOARD_H