#include "stdint.h"
volatile uint32_t tick;

void timer_tick(void){
    tick++;
}

uint32_t millis(void){
    return tick;
}