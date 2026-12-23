#include <lpc21xx.h>
#include "header.h"

#define Flame_sw ((IOPIN0>>16)&1)
#define VIB_sw ((IOPIN0>>17)&1)

unsigned int Flame_sensor(void)
{
	if(Flame_sw == 0)
		return 1;

	return 0;
}
unsigned int Vibration_sensor(void)
{
	if(VIB_sw == 0)
		return 1;

	return 0;
}
float ldr_read(void)						//optional we can use this one also insted of external data
{
    unsigned int adc_value;
    float volt;

    adc_value=adc_read(1);

    volt=(adc_value * 3.3) / 1023;

    return volt;
}
float Potentio_read(void)					//optional we can use this one also insted of external data
{
    unsigned int adc_value;
    float volt;

    adc_value=adc_read(2);

    volt=(adc_value * 3.3) / 1023;

    return volt;
}

