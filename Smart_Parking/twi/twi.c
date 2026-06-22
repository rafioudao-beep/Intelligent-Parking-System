#define F_CPU 16000000UL
#include <avr/io.h>
#include "twi.h"

#define LCD_ADDR 0x27                      // Slave address

void TWI_init(void)
{
	TWBR = 72;                             // 100 kHz for SCL
	TWSR = 0x00;                           // prescaler = 1
	TWCR = (1 << TWEN);					   // enable TWI
}


void TWI_start(void)
{
	TWCR = (1 << TWINT) | (1 << TWSTA) | (1 << TWEN);

	while (!(TWCR & (1 << TWINT)));        // wait end --> TWINT = 1
}


void TWI_stop(void)
{
	TWCR = (1 << TWINT) | (1 << TWSTO) | (1 << TWEN);
}


void TWI_write(uint8_t data)
{
	TWDR = data;								 // load TWI Data Register with data

	TWCR = (1 << TWINT) | (1 << TWEN);           // clear and transmit

	while (!(TWCR & (1 << TWINT)));              // wait end
}



/************************************************************************/
/* Master(Atmega-I2C/TWI) --> PCF8574(expander) --> Slave(LCD)                                                                      */
/************************************************************************/
void PCF8574_write(uint8_t data)
{
	TWI_start();

	TWI_write((LCD_ADDR << 1) | 0);             // 7 address bits + 1 R/W bit (RW = 0)

	TWI_write(data);

	TWI_stop();
}



/***************** Optional functions - for reading *******************/

uint8_t TWI_read_ACK(void)
{
	TWCR = (1 << TWINT) | (1 << TWEN) | (1 << TWEA);

	while (!(TWCR & (1 << TWINT)));

	return TWDR;
}


uint8_t TWI_read_NACK(void)
{
	TWCR = (1 << TWINT) | (1 << TWEN);

	while (!(TWCR & (1 << TWINT)));

	return TWDR;
}