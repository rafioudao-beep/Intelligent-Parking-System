#include <avr/io.h>
#include "../config.h"
#include <util/delay.h>

#include "buzzer.h"


void buzzer_init(void)
{
	DDRD |= (1 << BUZZER_PIN);
	PORTD &= ~(1 << BUZZER_PIN); 
}


void buzzer_on(void)
{
	PORTD |= (1 << BUZZER_PIN);
}


void buzzer_off(void)
{
	PORTD &= ~(1 << BUZZER_PIN);
}


void buzzer_beep(uint16_t duration)
{
	buzzer_on();
	
	while(duration--)
	{
		_delay_ms(1);
	}
	
	buzzer_off();
}
