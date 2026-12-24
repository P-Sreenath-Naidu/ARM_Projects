
#include <lpc21xx.h>
#include "header.h"

typedef unsigned char u8;

#define SI ((I2CONSET >> 3) & 1)

RTC t1;

/* I2C Initialization */
void i2c_init(void)
{
    PINSEL0 |= 0x50;

    I2CONSET = (1 << 6);

    I2SCLH = 75;
    I2SCLL = 75;
}

/* I2C Write */
void i2c_write(u8 sa, u8 mr, u8 data)
{
    /* START condition */
    I2CONSET = (1 << 5);
    I2CONCLR = (1 << 3);

    while (SI == 0);

    I2CONCLR = (1 << 5);

    /* Slave address + Write */
    I2DAT = sa;
    I2CONCLR = (1 << 3);

    while (SI == 0);

    if (I2STAT == 0x20)
    {
        uart0_tx_string("ERR : SA + W\r\n");
        goto exit;
    }

    /* Memory address */
    I2DAT = mr;
    I2CONCLR = (1 << 3);

    while (SI == 0);

    if (I2STAT == 0x30)
    {
        uart0_tx_string("ERR : Memory address\r\n");
        goto exit;
    }

    /* Data */
    I2DAT = data;
    I2CONCLR = (1 << 3);

    while (SI == 0);

    if (I2STAT == 0x30)
    {
        uart0_tx_string("ERR : Data\r\n");
        goto exit;
    }

exit:
    I2CONSET = (1 << 4);
    I2CONCLR = (1 << 3);
}

/* I2C Read */
unsigned char i2c_read(u8 sa, u8 mr)
{
    u8 temp = 0;

    /* START condition */
    I2CONSET = (1 << 5);
    I2CONCLR = (1 << 3);

    while (SI == 0);

    I2CONCLR = (1 << 5);

    /* Slave address + Write */
    I2DAT = sa ^ 1;
    I2CONCLR = (1 << 3);

    while (SI == 0);

    if (I2STAT != 0x18)
    {
        uart0_tx_string("ERR : SA + W\r\n");
        goto exit;
    }

    /* memory address */
    I2DAT = mr;
    I2CONCLR = (1 << 3);

    while (SI == 0);

    if (I2STAT != 0x28)
    {
        uart0_tx_string("ERR : Memory address\r\n");
        goto exit;
    }

    /* Repeat START */
    I2CONSET = (1 << 5);
    I2CONCLR = (1 << 3);

    while (SI == 0);

    I2CONCLR = (1 << 5);

    /* Slave address + Read */
    I2DAT = sa;
    I2CONCLR = (1 << 3);

    while (SI == 0);

    if (I2STAT != 0x40)
    {
        uart0_tx_string("ERR : SA + R\r\n");
        goto exit;
    }

    /* Receive one byte  */
    I2CONCLR = (1 << 2);
    I2CONCLR = (1 << 3);

    while (SI == 0);

    if (I2STAT == 0x58)
        temp = I2DAT;
    else
        uart0_tx_string("ERR : Data receive\r\n");

exit:
    I2CONSET = (1 << 4);
    I2CONCLR = (1 << 3);

    return temp;
}

/* Set RTC */
void set_rtc(void)
{
    i2c_write(0xD0, 0x00, 0x00);  // Seconds
    i2c_write(0xD0, 0x01, 0x10);  // Minutes
    i2c_write(0xD0, 0x02, 0x12);  // Hours
   // i2c_write(0xD0, 0x03, 0x01);  // Day
    i2c_write(0xD0, 0x04, 0x17);  // Date
    i2c_write(0xD0, 0x05, 0x12);  // Month
    i2c_write(0xD0, 0x06, 0x26);  // Year
}

/* Read RTC */
void read_rtc(void)
{
    t1.sec   = i2c_read(0xD1, 0x00);
    t1.min   = i2c_read(0xD1, 0x01);
    t1.hr    = i2c_read(0xD1, 0x02);
    t1.day   = i2c_read(0xD1, 0x03);
    t1.date  = i2c_read(0xD1, 0x04);
    t1.month = i2c_read(0xD1, 0x05);
    t1.year  = i2c_read(0xD1, 0x06);
}

/* Print RTC */
void print_rtc(void)
{
    unsigned char sec, min, hr;
    unsigned char date, month, year;

    read_rtc();

    sec   = t1.sec & 0x7F;
    min   = t1.min & 0x7F;
    hr    = t1.hr & 0x3F;
    date  = t1.date;
    month = t1.month;
    year  = t1.year;

    uart0_tx_string("\r\nDate : ");

    uart0_tx((date >> 4) + '0');
    uart0_tx((date & 0x0F) + '0');

    uart0_tx('/');

    uart0_tx((month >> 4) + '0');
    uart0_tx((month & 0x0F) + '0');

    uart0_tx('/');

    uart0_tx((year >> 4) + '0');
    uart0_tx((year & 0x0F) + '0');

    uart0_tx_string("\r\nTime : ");

    uart0_tx((hr >> 4) + '0');
    uart0_tx((hr & 0x0F) + '0');

    uart0_tx(':');

    uart0_tx((min >> 4) + '0');
    uart0_tx((min & 0x0F) + '0');

    uart0_tx(':');

    uart0_tx((sec >> 4) + '0');
    uart0_tx((sec & 0x0F) + '0');

    uart0_tx_string("\r\n");

	lcd_cmd(0xC0);

	lcd_data((hr >> 4) + '0');
	lcd_data((hr & 0x0F) + '0');
	lcd_data(':');

	lcd_data((min >> 4) + '0');
	lcd_data((min & 0x0F) + '0');
	lcd_data(':');

	lcd_data((sec >> 4) + '0');
	lcd_data((sec & 0x0F) + '0');
}


