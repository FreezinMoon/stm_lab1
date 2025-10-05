#ifndef LED_H_
#define LED_H_

#include "stm32f4xx.h"
#include <stdint.h>

/* ========== выводы светодиодов SDK-1.1M ========= */
#define LED1_PORT GPIOD      /* PD13 – зелёный  */
#define LED1_PIN  GPIO_PIN_13
#define LED2_PORT GPIOD      /* PD14 – красный  */
#define LED2_PIN  GPIO_PIN_14
#define LED3_PORT GPIOD      /* PD15 – жёлтый   */
#define LED3_PIN  GPIO_PIN_15
/* ================================================= */

#define LED1 (1U << 0)       /* bit-mask для вызовов */
#define LED2 (1U << 1)
#define LED3 (1U << 2)

void LED_Init(void);
void LED_On (uint8_t mask);
void LED_Off(uint8_t mask);
void LED_Toggle(uint8_t mask);

#endif /* LED_H_ */
