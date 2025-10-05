#include "led.h"

static GPIO_TypeDef *ports[3] = { LED1_PORT, LED2_PORT, LED3_PORT };
static uint16_t      pins [3] = { LED1_PIN , LED2_PIN , LED3_PIN  };

void LED_Init(void)
{
    /* включаем тактирование GPIOD */
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIODEN;

    /* настраиваем каждый вывод как Push-Pull Output Low speed */
    for (int i = 0; i < 3; ++i) {
        GPIO_TypeDef *p = ports[i];
        uint32_t n = __builtin_ctz(pins[i]);

        p->MODER   &= ~(3U << (n*2));
        p->MODER   |=  (1U << (n*2));
        p->OTYPER  &= ~(1U <<  n);
        p->OSPEEDR &= ~(3U << (n*2));
        p->PUPDR   &= ~(3U << (n*2));
    }
}

/* низкоуровневые манипуляторы */
static inline void set(GPIO_TypeDef *p, uint16_t pin){ p->BSRR =  pin; }
static inline void clr(GPIO_TypeDef *p, uint16_t pin){ p->BSRR = (uint32_t)pin << 16; }
static inline void tgl(GPIO_TypeDef *p, uint16_t pin){ p->ODR  ^= pin; }

void LED_On (uint8_t m){ for(int i=0;i<3;++i) if(m&(1U<<i)) set(ports[i],pins[i]); }
void LED_Off(uint8_t m){ for(int i=0;i<3;++i) if(m&(1U<<i)) clr(ports[i],pins[i]); }
void LED_Toggle(uint8_t m){for(int i=0;i<3;++i) if(m&(1U<<i)) tgl(ports[i],pins[i]);}
