#ifndef PROTOCOL_H
#define PROTOCOL_H

//#include <at89c51RC2.h>
#include "types.h"
#include "serial.h"

void send(uint8_t *msg);

uint8_t* decode(uint8_t *msg);
void encode(uint8_t *msg , uint8_t len);
void parse(uint8_t *dekodirani_niz);
#endif