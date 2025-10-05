#include "button.h"

#define BTN_PORT GPIOC
#define BTN_PIN  GPIO_PIN_15        /* nBTN: отпущена = 1, нажата = 0 */
#define DEB_MS   50

static uint8_t stable = 1, lastStable = 1;
static uint32_t lastTick = 0;
static bool pressEvt = false;

void BTN_Init(void)
{
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOCEN;

    BTN_PORT->MODER &= ~(3U << (15*2));      /* input */
    BTN_PORT->PUPDR &= ~(3U << (15*2));
    BTN_PORT->PUPDR |=  (1U << (15*2));      /* pull-up */
}

void BTN_Update(void)
{
    uint8_t raw = (BTN_PORT->IDR & BTN_PIN) ? 1 : 0;
    uint32_t now = HAL_GetTick();

    if (raw != stable) {
        if (now - lastTick >= DEB_MS) {
            stable = raw;
            lastTick = now;
            if (lastStable && !stable) pressEvt = true;   /* фронт 1→0 */
            lastStable = stable;
        }
    } else {
        lastTick = now;
    }
}

bool BTN_WasPressed(void)
{
    if (pressEvt) { pressEvt = false; return true; }
    return false;
}
