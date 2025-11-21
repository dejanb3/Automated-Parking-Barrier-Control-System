#include "timers.h"
#include "types.h"

//extern uint8_t status;

uint16_t tim0_cnt = 0;
uint16_t tim0_cnt_max;

uint8_t tim0_int = 0;
uint8_t tim0_int_debounce = 0;

uint8_t TH0_val = 0;
uint8_t TL0_val = 0;


extern uint8_t flag_5=0;


void initTIM0(uint8_t mode, uint8_t TH0_reg, uint8_t TL0_reg, uint16_t max)
{
	setTIM0_reg(TH0_reg, TL0_reg, max);

	TMOD |= mode;
	TH1 = TH0_reg;
	TL1 = TL0_reg;
	ET1 = 1;
}

void setTIM0_reg(uint8_t TH0_reg, uint8_t TL0_reg, uint16_t max)
{
   	TH0_val = TH0_reg;
	TL0_val = TL0_reg;
	tim0_cnt_max = max;
}

void resetTIM0(uint8_t TH0_reg, uint8_t TL0_reg)
{
 	TH1 = TH0_reg;
	TL1 = TL0_reg;
	tim0_cnt = 0;
}

void startTIM0(void)
{
	TR1 = 1;
}

void stopTIM0(void)
{
 	TR1 = 0;
}

void enableGlobalIT(uint8_t on)
{
 	EA = (on & 0x01);
}

void TIM0_IT(void) interrupt 3
{
	stopTIM0();
	TH1 = TH0_val;
	TL1 = TL0_val;
 	
	++tim0_cnt;
	if(TH1 == 0xEE && TL1 == 0x00 && tim0_cnt_max == 1000)
	{
	if(tim0_cnt == tim0_cnt_max ){
		tim0_cnt = 0;
		tim0_int = 1;
		flag_5 = 1;
				
	}
	}
	else
	{
	 if(tim0_cnt == tim0_cnt_max ){
		tim0_cnt = 0;
		tim0_int = 1;
				
	}
	}
	
	 
	// svaki prekid
	tim0_int_debounce = 1;
	startTIM0();
}