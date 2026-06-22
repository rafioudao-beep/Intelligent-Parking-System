
#ifndef ULTRASONIC_H_
#define ULTRASONIC_H_

void ultrasonic_init(void);
void ultrasonic_trigger(uint8_t trigPin);
uint16_t ultrasonic_read(uint8_t trigPin, uint8_t echoPin);

#endif /* ULTRASONIC_H_ */