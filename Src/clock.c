#include "stm32f1xx.h"

void systick_init(void){
    SysTick->CTRL |= SysTick_CTRL_CLKSOURCE_Msk;
    SysTick->CTRL |= SysTick_CTRL_TICKINT_Msk;
    SysTick->LOAD = 7999;
    SysTick->CTRL |= SysTick_CTRL_ENABLE_Msk;
}