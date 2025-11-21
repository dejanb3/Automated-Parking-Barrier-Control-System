#ifndef TIMERS_H
#define TIMERS_H

#include "types.h"

extern volatile uint8_t tim0_int;
extern volatile uint8_t tim0_int_debounce;
extern volatile uint8_t flag_5;
extern volatile uint8_t flag_rampa;
extern volatile uint16_t tim0_cnt;
// inicijalizacija timera 0
void initTIM0(uint8_t mode, uint8_t TH0_reg, uint8_t TL0_reg, uint16_t max);
void resetTIM0(uint8_t TH0_reg, uint8_t TL0_reg);
void setTIM0_reg(uint8_t TH0_reg, uint8_t TL0_reg, uint16_t max);
void startTIM0(void);
void stopTIM0(void);

void enableGlobalIT(uint8_t on);

#endif