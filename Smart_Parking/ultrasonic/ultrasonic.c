#include <avr/io.h>
#include "../config.h"
#include <util/delay.h>
#include "ultrasonic.h"

#define ERR_DISTANCE   999                          // return 999cm = 9.99m if echo not detected after 30 ms

void ultrasonic_init(void)
{
	DDRD |= (1 << TRIG_IN) | (1 << TRIG_OUT);
	DDRD &= ~((1 << ECHO_IN) | (1 << ECHO_OUT));
}

void ultrasonic_trigger(uint8_t trigPin)
{
	PORTD &= ~(1<<trigPin);
	_delay_us(2);

	PORTD |= (1<<trigPin);
	_delay_us(10);

	PORTD &= ~(1<<trigPin);
}

uint16_t ultrasonic_read(uint8_t trigPin, uint8_t echoPin)
{
	uint16_t count = 0;
	uint16_t timeout;
	uint16_t distance;
	
	ultrasonic_trigger(trigPin);                                    
	
	timeout = 30000;
	while(!(PIND & (1 << echoPin)) && timeout)
	{
		timeout--;
		_delay_us(1);
	}
	
	if (timeout == 0)
		return ERR_DISTANCE;
	
	
	timeout = 30000;
	while((PIND & (1 << echoPin)) && timeout)
	{
		timeout--;
		count++;
		_delay_us(1);
	}
	
	distance = count / 58;
	
	return distance;
}