
#include <avr/io.h>
#include "../config.h"
#include "led.h"


void led_init(void)
{
	DDRB |= (1 << LED_GREEN) | (1 << LED_RED);
	
	PORTB &= ~(1 << LED_GREEN);
	PORTB |= (1 << LED_RED);
}


void led_signal(uint8_t state)
{
	if(state)
	{
		// barrier opened
		PORTB &= ~(1 << LED_RED);
		PORTB |= (1 << LED_GREEN);
	}
	else
	{
		// barrier closed
		PORTB &= ~(1 << LED_GREEN);
		PORTB |= (1 << LED_RED);
	}
}