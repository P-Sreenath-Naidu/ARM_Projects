#include <lpc21xx.h>
#include "header.h"

//volatile unsigned long int flag = 0;
unsigned int flag = 0;

#define SET_RTC_TIME 1

int main(void)
{
    unsigned int adc_val;
    double temp[20], avg, sum;

    float Percent;
    float potentio, Vout;

    unsigned int Flame, Vibr, ldr;

    int i;

    uart0_init(9600);
    adc_init();
    spio_init();
    lcd_init();
    i2c_init();

//#if SET_RTC_TIME
    set_rtc();
//#endif

    init_timer1_intr();

    while(1)
    {
        if(flag == 1)
        {
            flag = 0;

            avg = 0;
            sum = 0;

            /* Temperature Reading */
            for(i = 0; i < 20; i++)
            {
                adc_val = adc_read(0);

                Vout = (adc_val * 3.3) / 1023;

                temp[i] = Vout * 100;
            }

            /* Temperature Average */
            for(i = 0; i < 20; i++)
            {
                sum = sum + temp[i];
            }

            avg = sum / 20;

            /* LDR Reading */
            ldr = mcp3204_adc_read(2);

            Percent = ((float)ldr / 4095) * 100;
            potentio =mcp3204_adc_read(1);   //Potentio_read();

            Flame = Flame_sensor();

            Vibr = Vibration_sensor();

            uart0_tx_string("\r\n------------------------------------\r\n");

            uart0_tx_string("TEMP : ");
            uart0_float(avg);
            uart0_tx_string(" C\r\n");

            uart0_tx_string("VIBRATION : ");

            if(Vibr)
                uart0_tx_string("DETECTED\r\n");
            else
                uart0_tx_string("NOT DETECTED\r\n");

            uart0_tx_string("FLAME : ");

            if(Flame )
			{
                uart0_tx_string("FIRE\r\n");

			}
            else
                uart0_tx_string("NO FIRE\r\n");

            uart0_tx_string("POT : ");
            uart0_float(potentio);
            uart0_tx_string(" V\r\n");

            uart0_tx_string("LDR : ");
            uart0_integer((int)Percent);
            uart0_tx_string(" % Light\r\n");

  
            uart0_tx_string("\r\n Time & Date ");

            print_rtc();

            uart0_tx_string("\r\n");

            lcd_cmd(0x01);

            lcd_cmd(0x80);
			lcd_string("LDR: ");
			lcd_integer((int)Percent);
            lcd_string("%");



            uart0_tx_string("------------------------------------\r\n");
        }
    }
}

