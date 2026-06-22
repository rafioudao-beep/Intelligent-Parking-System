#include <avr/io.h>

#include "config.h"
#include "servo/servo.h"
#include "ultrasonic/ultrasonic.h"
#include "twi/twi.h"
#include "lcd_i2c/lcd_i2c.h"
#include "timer0/timer0.h"
#include "buzzer/buzzer.h"
#include "led/led.h"


typedef enum


{
	IDLE,
	ENTRY_PROCESS,
	EXIT_PROCESS
	
} systemState;

systemState state = IDLE;

uint8_t slot_left = MAX_SLOTS;
uint32_t start_time = 0;


int main(void)
{
	
	timer0_init();
	servo_init();
	ultrasonic_init();
	TWI_init();
	LCD_init();
	
	buzzer_init();
	led_init();
	 
	LCD_update(slot_left, MAX_SLOTS);
	
	while(1)
	{
			
		if (state == IDLE)
		{
			uint16_t dist_in  = ultrasonic_read(TRIG_IN, ECHO_IN);
			uint16_t dist_out = ultrasonic_read(TRIG_OUT, ECHO_OUT);
			
			
			/* ------------------ENTRY MANAGEMENT------------------ */
			
			if (dist_in < DETECTION_DISTANCE) 
			{
				if (slot_left > 0)
				{
					barrier_open();
					led_signal(1);
					start_time = get_millis();
			 		state = ENTRY_PROCESS;
				}
				else
				{
					buzzer_beep(500);
					LCD_update(slot_left, MAX_SLOTS);
				}
			}
			
			
			/* ------------------EXIT MANAGEMENT------------------ */
			
			else if (dist_out < DETECTION_DISTANCE)
			{
				if (slot_left < MAX_SLOTS)
				{
					barrier_open();
					led_signal(1);
					start_time = get_millis();
					state = EXIT_PROCESS;
				}
			}
		} 
		
		
		
		/* ----------------BARRIER CLOSING MANAGEMENT---------------- */
		
		if ((state != IDLE) && (get_millis() - start_time >= BARRIER_UP_TIME))
		{
			switch(state)
			{
				case ENTRY_PROCESS:
				slot_left --;
				break;
				
				case EXIT_PROCESS:
				slot_left ++;
				break;
				
				case IDLE:
				break;
			}
			
			barrier_close();
			
			led_signal(0);
				
			LCD_update(slot_left, MAX_SLOTS);
			
			state = IDLE;
		}
			
	}
	
	return 0;   
}
