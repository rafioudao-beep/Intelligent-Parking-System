

#ifndef CONFIG_H_
#define CONFIG_H_


#define F_CPU 16000000UL

#define MAX_SLOTS             5
#define DETECTION_DISTANCE   10        // 10cm
#define BARRIER_UP_TIME    3000        // 3s

#define TRIG_IN		PD2
#define ECHO_IN		PD3
#define TRIG_OUT	PD4
#define ECHO_OUT	PD5

#define BUZZER_PIN  PD6

#define SERVO_PIN   PB1

#define LED_GREEN   PB2
#define LED_RED	    PB3



#endif /* CONFIG_H_ */