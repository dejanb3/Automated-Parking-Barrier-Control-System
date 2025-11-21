#include "serial.h"
#include "gpio.h"
#include "timers.h"
#include "display.h"
//inicijalizacija
sPin_t pinP0_0;
sPin_t pinP0_1;
sPin_t pinP0_2;
sPin_t pinP0_3;
//COBS
uint8_t j;
uint8_t niz_auta[1];//[1]	   
uint8_t niz_auta_1[1];
uint8_t niz_auta_2[2];
uint8_t prvi;
uint8_t poslednji;
//za in
uint8_t temp_status = 0;
uint8_t in=0;
uint8_t debounce = 0;
uint8_t debounce_cnt = 0;
//za out
uint8_t out=0;
uint8_t debounce_out = 0;
uint8_t temp_out = 0;
uint8_t debounce_out_brojac = 0;
//za podignuta
uint8_t podignuta=0;
uint8_t podignuta_debounce=0;
uint8_t podignuta_temp=0;
uint8_t podignuta_cnt=0;
//za spustena
uint8_t spustena=0xFF;
uint8_t spustena_debounce=0;
uint8_t spustena_temp=0;
uint8_t spustena_cnt=0;
//flag-ovi
uint8_t flag_5=0;
uint8_t podizanje=0;
uint8_t spustanje=0;
uint8_t br_auta =0;

uint8_t flag_pomocni =0;
	
		
				 
uint8_t len;	 

void main(void)
{
	

	uint8_t msg[] = {0x02, 0xFF, 0x02, 0xFF, 0x00};

	initGPIO();
	initPin(&pinP0_0, P0_0);
	initPin(&pinP0_1, P0_1);
	initPin(&pinP0_2, P0_2);
	initPin(&pinP0_3, P0_3);
	initTIM0(0x10, 0xEE, 0x00, 2);

	
	initUART(1, 0, 253);
	enableUART_IT(1);
	enableGlobal_IT(1);
	enableGlobalIT(1);
	

	startTIM0();
//	len=3;
//	potvrda[0]= 0xAA;
//	potvrda[1]= 0x00;
//	potvrda[2]= 0xAA;
//	dekodirani = decode(&msg); //	dekodirani = decode(&msg); 
//	 encode(potvrda,len);
//	 parse(dekodirani);

 	while(1){
	 
	 	updateState(&pinP0_0, P0_0);
		
		if(risingEdge(&pinP0_0) && !debounce){
			debounce = 1;
			temp_status = ~temp_status;
		} 

		// Ako je pritisnuto dugme i prosla je 1ms
		if(tim0_int_debounce && debounce){
			tim0_int_debounce = 0;
			
			if(pinP0_0.last_state == pinP0_0.state){
				++debounce_cnt;
			} else {
			 	debounce_cnt = 0;
			}
			
			if(debounce_cnt > 5-1){
			  	debounce = 0;
				debounce_cnt = 0;
			  	in = temp_status;
				temp_status = ~temp_status;
				
				resetTIM0(0xEE, 0x00);
			}					
		}

		updateLastState(&pinP0_0);
		
		updateState(&pinP0_1, P0_1);
		

		if(risingEdge(&pinP0_1) && !debounce_out){
			debounce_out = 1;
			temp_out = ~temp_out;
		} 

		if(tim0_int_debounce && debounce_out){
			tim0_int_debounce = 0;
			
			if(pinP0_1.last_state == pinP0_1.state){
				++debounce_out_brojac;
			} else {
			 	debounce_out_brojac = 0;
			}
			
			if(debounce_out_brojac > 5-1){
			  	debounce_out = 0;
				debounce_out_brojac = 0;
			  	out = temp_out;
				temp_out = ~temp_out;
				
				resetTIM0(0xEE, 0x00);
			}					
		}
			  	
		updateLastState(&pinP0_1);

	updateState(&pinP0_2, P0_2);
		

		if(risingEdge(&pinP0_2) && !podignuta_debounce){
			podignuta_debounce = 1;
			podignuta_temp = ~podignuta_temp;
		} 

		if(tim0_int_debounce && podignuta_debounce){
			tim0_int_debounce = 0;
			
			if(pinP0_2.last_state == pinP0_2.state){
				++podignuta_cnt;
			} else {
			 	podignuta_cnt = 0;
			}
			
			if(podignuta_cnt > 5-1){
			  	podignuta_debounce = 0;
				podignuta_cnt = 0;
			  	podignuta = podignuta_temp;
				 spustena = ~podignuta;
				podignuta_temp = ~podignuta_temp;
				
				resetTIM0(0xEE, 0x00);
			}					
		}
			  	
		updateLastState(&pinP0_2);
	
		   updateState(&pinP0_3, P0_3);
		

		if(risingEdge(&pinP0_3) && !spustena_debounce){
			spustena_debounce = 1;
			spustena_temp = ~spustena_temp;
		} 

		if(tim0_int_debounce && spustena_debounce){
			tim0_int_debounce = 0;
			
			if(pinP0_3.last_state == pinP0_3.state){
				++spustena_cnt;
			} else {
			 	spustena_cnt = 0;
			}
			
			if(spustena_cnt > 5-1){
			  	spustena_debounce = 0;
				spustena_cnt = 0;
			  	spustena = spustena_temp;
				podignuta = ~spustena;
				spustena_temp = ~spustena_temp;
				
				resetTIM0(0xEE, 0x00);
			}					
		}
			  	
		updateLastState(&pinP0_3);
			/*ALGORITAM*/

			
			if(spustanje == 1)
			{
				in =0;
				out=0;
			}


			if(podizanje == 1 && podignuta ==0xFF && spustena ==0)
			{
			podizanje =0;
					P2 =0x00;	
			}


			if( (in == 0xFF || out == 0xFF) && spustena ==0xFF && podignuta==0 && br_auta <15)		 
			{
				 podizanje = 1;
				 P2= 0x01;
					
			
			}

			if(spustanje == 1 && spustena == 0xFF && podignuta ==0 )
			{
				spustanje =0;
					P2 = 0x00;
			}

			if( in == 0 && out ==0 && podignuta ==0xFF && spustena ==0 && br_auta > 0 && br_auta < 16)
			{
				

				setTIM0_reg(0xEE,0x00,1000);
				if(flag_5 == 1){
				spustanje = 1;
				P2 = 0x02;
				flag_5 =0;
				 }
			
			
			}
			
			if(in == 0xFF && out ==0 && podignuta == 0xFF && spustena == 0 && br_auta < 15 && podizanje ==0 && spustanje ==0)
			{
				
				in =0;
				br_auta ++;
				flag_5 =0;
				
				 tim0_cnt=0;
			}
			if(in == 0 && out ==0xFF && podignuta == 0xFF && spustena == 0 && br_auta>0 && br_auta < 16 && podizanje ==0 && spustanje ==0)
			{
				out =0;
				br_auta --;
				flag_5 =0;
				tim0_cnt=0;	
			}			



			
			  
				 len = 1;
				 niz_auta[0] = br_auta;
				 encode(niz_auta,len);
			  	
			  
			//display
			initDisplay();
			clearDisplay(); 
			writeLine(niz_auta);
			

			
			
				
	}
}