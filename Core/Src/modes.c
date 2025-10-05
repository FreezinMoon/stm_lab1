#include "modes.h"
#include "led.h"
#include "stm32f4xx_hal.h"

/* запрещаем R+Y одновременно (LED2|LED3) */
#define ALL (LED1|LED2|LED3)
#define N_MODES 4

/* последовательности: каждая маска не содержит LED2|LED3 одновременно */
static const uint8_t seq0[] = { LED1, LED2, LED3 };                  /* бегущий */
static const uint8_t seq1[] = { LED1|LED2, LED1|LED3 };              /* попеременные пары */
static const uint8_t seq2[] = { LED1|LED2, LED1|LED3, 0 };           /* мигание комб. */
static const uint8_t seq3[] = { LED2, LED1, LED3, LED1 };            /* волна */

typedef struct { uint32_t per, tPrev; uint8_t step; } State;
static State st[N_MODES];
static uint8_t cur = 0;

static void run(State *s, const uint8_t *seq, uint8_t len)
{
    uint32_t now = HAL_GetTick();
    if (now - s->tPrev < s->per) return;

    s->tPrev = now;
    LED_Off(ALL);
    LED_On(seq[s->step]);
    s->step = (s->step + 1) % len;
}

void Modes_Init(void)
{
    LED_Init();
    st[0].per = 200;  st[1].per = 150;
    st[2].per = 400;  st[3].per =  70;
}

void Modes_Next(void)
{
    LED_Off(ALL);
    cur = (cur + 1) % N_MODES;
}

void Modes_Task(void)
{
    switch (cur) {
        case 0: run(&st[0], seq0, sizeof seq0); break;
        case 1: run(&st[1], seq1, sizeof seq1); break;
        case 2: run(&st[2], seq2, sizeof seq2); break;
        case 3: run(&st[3], seq3, sizeof seq3); break;
    }
}
