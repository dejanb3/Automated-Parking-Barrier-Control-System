#include "protocol.h"

uint8_t status;



//dekodira
uint8_t cnt=0;
uint8_t duzina=0;
uint8_t index=0;
uint8_t dekodiran[20];
uint8_t i;
uint8_t brojac;

//kodira
uint8_t encodedMsg[5];


	uint8_t* decode(uint8_t *niz)				
	{
		i=1;
	   cnt = niz[0];
	   while(niz[i++] != 0)
	   {
	   	brojac++;
	   }

	   for(i=0;i<brojac;i++)
	   {
	   		if(i == cnt-1)
			{
				dekodiran[i] = 0x00;
				cnt = i + niz[i+1] - 1;
			}
			else{
				dekodiran[i] = niz[i+1];
			}
			
	   }
	   return dekodiran;	
	}
	 
	   void encode(uint8_t *msg, uint8_t len){						  
	uint8_t i = 0;
	uint8_t previos0Index = 0;
	uint8_t current0Index = 0;						  

	for(i = 0; i < len; i++){
		if(msg[i] != 0x00){
			encodedMsg[i+1] = msg[i];			 
		}else{
		 	current0Index = i+1;				  
			encodedMsg[previos0Index] = current0Index - previos0Index;
			previos0Index = current0Index;
		}
	}

   	current0Index = i + 1;
	encodedMsg[previos0Index] = current0Index - previos0Index;
	encodedMsg[i+1] = 0x00;
	send(encodedMsg);
}

void parse(uint8_t * dekodirani_niz)
{
	uint8_t poruka[2] = {0xBB, 0xBB};	 
	 if(dekodirani_niz[0] == 0xFF && dekodirani_niz[1] == 0x00 && dekodirani_niz[2] ==0xFF)
	 {
	 		P2 = ~P2;
			encode(poruka, 2);
	 }

}

void send(uint8_t *msg){
	t_buff.buff = msg;

	// Inicijalno slanje
	SBUF = *t_buff.buff;	
}