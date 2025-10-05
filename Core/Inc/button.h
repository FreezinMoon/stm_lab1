#ifndef BUTTON_H_
#define BUTTON_H_

#include "stm32f4xx.h"
#include <stdbool.h>

void  BTN_Init(void);     /* настройка PC15 как input-pull-up */
void  BTN_Update(void);   /* вызывать в основном цикле */
bool  BTN_WasPressed(void);

#endif
