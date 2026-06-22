
#define F_CPU 16000000UL
#include <avr/io.h>
#include <util/delay.h>
#include <stdlib.h>

#include "../twi/twi.h"
#include "lcd_i2c.h"


/************************************************************************/
				/* 
				 PCF8574 ? LCD
			
					P0   ? RS
					P1   ? RW
					P2   ? E
					P3   ? Backlight
					P4   ? D4
					P5   ? D5
					P6   ? D6
					P7   ? D7
				*/
/************************************************************************/

void LCD_pulse_enable(uint8_t data)
{
	PCF8574_write(data | (1<<2));                // E = 1

	_delay_us(1);

	PCF8574_write(data & ~(1<<2));				 // E = 0

	_delay_us(100);
}


void LCD_write_nibble(uint8_t nibble, uint8_t rs)
{
	uint8_t data = 0;

	data |= (nibble & 0xF0);
	
	if (rs)                               // RS
		data |= (1 << 0);
	else
		data &= ~(1 << 0);
	
	
	data |= (1 << 3);                       // Backlight ON	

	LCD_pulse_enable(data);
}


void LCD_write_byte(uint8_t byte, uint8_t rs)
{
	LCD_write_nibble(byte, rs);

	LCD_write_nibble(byte << 4, rs);
}


void LCD_command(uint8_t cmd)
{
	LCD_write_byte(cmd, 0);
}


void LCD_data(uint8_t data)
{
	LCD_write_byte(data, 1);
}


void LCD_print_string(char *str)
{
	while(*str)
	{
		LCD_data(*str);
		str++;
	}
}


void LCD_print_number(uint16_t number)
{
	char buffer[6];
	itoa(number, buffer, 10);
	LCD_print_string(buffer);
}


void LCD_init(void)
{
	_delay_ms(50);

	LCD_write_nibble(0x30, 0); _delay_ms(5);
	LCD_write_nibble(0x30, 0); _delay_ms(1);
	LCD_write_nibble(0x30, 0); _delay_us(200);
	LCD_write_nibble(0x20, 0);
	LCD_command(0x28);
	LCD_command(0x0C);
	LCD_command(0x06);
	LCD_command(0x01);
	_delay_ms(2);
}


void LCD_setCursor(uint8_t row, uint8_t col)
{
	uint8_t address;

	if(row == 0)
		address = 0x80 + col;
	else
		address = 0xC0 + col;

	LCD_command(address);
	_delay_us(100);
}


void LCD_clear(void)
{
	LCD_command(0x01);
	_delay_ms(2);
}


void LCD_update(uint8_t slot_left, uint8_t max_slot)
{
	LCD_clear();

	if(slot_left == 0)
	{
		LCD_print_string("PARKING FULL");
		LCD_setCursor(1,0);
		LCD_print_string("Access Denied");
	}
	
	else
	{
		LCD_print_string("WELCOME");
		LCD_setCursor(1,0);
		LCD_print_string("Slots left: ");
		LCD_print_number(slot_left);
		LCD_print_string("/");
		LCD_print_number(max_slot);
	}
}