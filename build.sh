#!/bin/bash
# build.sh — avr-gcc build script for Smart Parking System
# Target: ATmega328P @ 16MHz
# Usage:
#   ./build.sh          — compile only
#   ./build.sh flash    — compile + upload via avrdude

MCU=atmega328p
F_CPU=16000000UL
PORT=/dev/ttyUSB0   # Windows: COM3 or COM4
BAUD=115200
SRC=Smart_Parking
OUT=build

mkdir -p $OUT

avr-gcc -mmcu=$MCU -DF_CPU=$F_CPU -Os -std=c99 -Wall \
  $SRC/main.c \
  $SRC/timer0/timer0.c \
  $SRC/servo/servo.c \
  $SRC/ultrasonic/ultrasonic.c \
  $SRC/twi/twi.c \
  $SRC/lcd_i2c/lcd_i2c.c \
  $SRC/buzzer/buzzer.c \
  $SRC/led/led.c \
  -o $OUT/smart_parking.elf

avr-objcopy -O ihex -R .eeprom $OUT/smart_parking.elf $OUT/smart_parking.hex

echo "Build OK → $OUT/smart_parking.hex"
avr-size --format=avr --mcu=$MCU $OUT/smart_parking.elf

if [ "$1" = "flash" ]; then
  avrdude -c arduino -p $MCU -P $PORT -b $BAUD -U flash:w:$OUT/smart_parking.hex:i
fi
