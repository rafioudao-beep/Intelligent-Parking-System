
#include <avr/io.h>
#include "../config.h"
#include "servo.h"

typedef enum
{
	BARRIER_DOWN,
	BARRIER_UP
	
}BarrierState;

BarrierState barrier;


void servo_init(void)
{
	DDRB |= (1 << SERVO_PIN);

	TCCR1A = (1 << COM1A1) | (1 << WGM11);                    // Fast PWM mode 14 + non inverting

	TCCR1B = (1 << WGM12) | (1 << WGM13) | (1 << CS11);       // Prescaler = 8

	ICR1 = 39999;                                             // TOP --> ICR1

	barrier_close();
}

void barrier_open(void)
{
	OCR1A = 3000;                                             // 90 deg
	barrier = BARRIER_UP;
}

void barrier_close(void)
{
	OCR1A = 2000;											  // 0 deg
	barrier = BARRIER_DOWN;
}