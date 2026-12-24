#include <lpc21xx.h>
#include "header.h"

void spio_init(void)
{
   IODIR0 |=(1<<7);

   IOSET0=(1<<7);
   PINSEL0 |=0x1500;

   S0SPCCR=16;          
   S0SPCR=0x20;
}
#define SPIF ((S0SPSR>>7)&1)
u8 spio(u8 data)
{
    S0SPDR=data; //data frame

    while(SPIF==0);

    return S0SPDR;
}



