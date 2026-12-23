#include <lpc21xx.h>
#include "header.h"
//extern volatile unsigned long int flag;
extern unsigned long int flag;
void Timer1_Handler() __irq
{
	flag=1;
	T1IR=1;
	VICVectAddr=0;
}
void init_timer1_intr()
{
	T1PC=0;
	T1PR=14999999;
	T1TC=0;
	T1MR0=1;
	T1MCR=3;

	VICIntSelect=0;
	VICVectCntl1=5|(1<<5);
	VICVectAddr1=(unsigned int)Timer1_Handler;
	VICIntEnable=1<<5;
	T1TCR=1;
}








  