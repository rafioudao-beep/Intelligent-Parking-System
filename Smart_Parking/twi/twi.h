
#ifndef TWI_H_
#define TWI_H_

void TWI_init(void);
void TWI_start(void);
void TWI_stop(void);
void TWI_write(uint8_t data);

uint8_t TWI_read_ACK(void);
uint8_t TWI_read_NACK(void);


void PCF8574_write(uint8_t data);

#endif /* TWI_H_ */