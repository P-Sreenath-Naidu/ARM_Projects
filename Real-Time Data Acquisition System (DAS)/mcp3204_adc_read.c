#include <lpc21xx.h>
#include "header.h"

#define cs0 (1<<7) 

u32 mcp3204_adc_read(u8 ch_num)
{
     u8 b,c;
		 
		 u32 result=0;
		 
		 ch_num=ch_num<<6;
		 
		 IOCLR0=cs0;
		 
		 spio(0x06);
		 
		 b=spio(ch_num);
		 c=spio(0x00);
		 
		 IOSET0=cs0;
		 
		 b=b&0x0f;
		 
		 result=(b<<8)|c;
		 
		 return result;
}

