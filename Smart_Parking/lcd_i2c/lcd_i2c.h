
#ifndef LCD_I2C_H_
#define LCD_I2C_H_

void LCD_pulse_enable(uint8_t data);
void LCD_write_nibble(uint8_t nibble, uint8_t rs);
void LCD_write_byte(uint8_t value, uint8_t rs);
void LCD_command(uint8_t cmd);
void LCD_data(uint8_t data);
void LCD_print_string(char *str);
void LCD_print_number(uint16_t number);
void LCD_init(void);
void LCD_setCursor(uint8_t row, uint8_t col);
void LCD_clear(void);
void LCD_update(uint8_t slot_left, uint8_t max_slot);
#endif /* LCD_I2C_H_ */