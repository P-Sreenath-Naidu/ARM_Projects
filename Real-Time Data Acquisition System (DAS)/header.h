#ifndef HEADER_H
#define HEADER_H

typedef unsigned int u32;
typedef signed int s32;
typedef unsigned char u8;
typedef signed char s8;

typedef struct RTC
{
         unsigned char sec;
         unsigned char min;
         unsigned char hr;
         unsigned char day;
         unsigned char date;
         unsigned char month;
         unsigned char year;
}RTC;

extern RTC rtc_data;    

// TIMER DELAY
extern void delay_ms(unsigned int ms);
extern void delay_sec(unsigned int sec);

// LCD DRIVER
extern void lcd_data(unsigned char data);
extern void lcd_cmd(unsigned char cmd);
extern void lcd_init(void);
extern void lcd_string(char *p);
extern void lcd_integer(int n);
extern void lcd_float(double f);

// UART DRIVER
extern void uart0_init(unsigned int baud);
extern void uart0_tx(unsigned char data);
extern unsigned char uart0_rx(void);
extern void uart0_tx_string(unsigned char *p);
extern void uart0_integer(int n);
extern void uart0_float(double f);

// ADC DRIVER
extern void adc_init(void);
extern unsigned int adc_read(unsigned int ch_num);

// SENSOR FUNCTIONS
extern float ldr_read(void);
extern float Potentio_read(void);
extern unsigned int Flame_sensor(void);
extern unsigned int Vibration_sensor(void);

//INTERRUPTS
extern void init_timer1_intr(void);

// I2C and RTC
extern void i2c_init(void);
extern void i2c_send(unsigned sa, unsigned mr, unsigned data);
extern unsigned char i2c_receive(unsigned char sa, unsigned char mr);
extern void set_rtc(void);
extern void read_rtc(void);
extern void print_rtc(void);

// SPI and MCP3204
extern void spio_init(void);
extern u8 spio(u8 data);
extern u32 mcp3204_adc_read(u8 ch_num);      // must match mcp3204_adc_read.c


#endif

