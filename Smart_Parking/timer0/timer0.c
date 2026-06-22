#define F_CPU 16000000UL
#include <avr/io.h>
#include <avr/interrupt.h>

#include "timer0.h"

volatile uint32_t counter_ms = 0;



void timer0_init(void)
{
	TCCR0A = (1 << WGM01);                 // CTC mode
	TCCR0B |= (1<<CS01)|(1<<CS00);		   // Prescaler 64 --> 4 us/tick
	OCR0A = 249;                           // 1ms
	TIMSK0 |= (1<<OCIE0A);                 // Interrupt enable
	sei();
}


ISR(TIMER0_COMPA_vect)
{
	counter_ms ++;
}


uint32_t get_millis(void)
{
	return counter_ms;
}