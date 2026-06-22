# 🚗 Intelligent Parking System (Embedded Project)


## 📌 Overview

**Intelligent Parking System** is an embedded system project designed to automate the management of a parking entrance and exit.

The system detects vehicles using ultrasonic sensors, controls an automatic barrier using a servo motor, displays the number of available parking slots on an LCD screen, and provides visual and acoustic feedback depending on the parking state.

The project is developed using low-level embedded C programming on an **AVR microcontroller (ATmega328P / Arduino Uno)**, with direct register manipulation to control hardware peripherals — no Arduino libraries (`Servo.h`, `Wire.h`, `LiquidCrystal_I2C.h`, ...) are used.

## 🎯 Objectives

The main goals of this project are:

- Detect vehicles entering and leaving a parking area.
- Automatically open and close a barrier.
- Track the number of available parking spaces.
- Display real-time parking information.
- Provide user feedback using LEDs and a buzzer.
- Build a modular embedded software architecture.

## ⚙️ System Behavior

The system operates using three main states:

```
             +---------+
             |  IDLE   |
             +---------+
                  |
        Vehicle detected
                  |
        +---------+---------+
        |                   |
     Entrance            Exit
        |                   |
 ENTRY_PROCESS       EXIT_PROCESS
        |                   |
        +---------+---------+
                  |
          Barrier closing
                  |
                IDLE
```

> - If both entrance and exit are triggered in the same cycle, **entrance detection takes priority** (checked first in the firmware).
> - If the parking is full, an entrance detection does **not** open the barrier — it only triggers the buzzer alert and an LCD refresh; the state machine stays in `IDLE`.

### 🚘 Vehicle Entry

When a vehicle is detected by the entrance ultrasonic sensor:

- The system checks available parking slots.
- If a slot is available:
  - The barrier opens.
  - Green LED turns ON.
  - A timer starts.
  - The system enters `ENTRY_PROCESS`.
  - After the configured opening duration elapses (`BARRIER_UP_TIME`):
    - The barrier closes.
    - The available slot counter decreases.
    - LCD information is updated.

If the parking is full:

- The barrier remains closed.
- The buzzer generates an alert.
- The LCD displays that no space is available.

### 🚗 Vehicle Exit

When a vehicle is detected at the exit:

- The system checks that the parking is not empty (at least one slot occupied).
- The barrier opens, the green LED turns ON, and a timer starts.
- After the configured opening duration elapses:
  - The barrier closes.
  - The available slots counter increases.
  - LCD is refreshed.

> Barrier closing is purely **timer-based** (`BARRIER_UP_TIME`) — the firmware does not re-check the sensors to confirm the vehicle has actually passed through.

## 🧩 Hardware Architecture

### Main Components

| Component                                      | Function                            |
| ---------------------------------------------- | ----------------------------------- |
| AVR Microcontroller (ATmega328P / Arduino Uno) | Main control unit                   |
| HC-SR04 x2                                     | Vehicle detection (entrance / exit) |
| SG90 Servo Motor                               | Automatic barrier actuator          |
| 16x2 LCD + PCF8574 I2C Expander                | User information display            |
| Buzzer                                         | Warning signal (parking full)       |
| Red/Green LEDs                                 | Barrier status indication           |

## 🔌 Pin Configuration

### Ultrasonic Sensors

| Sensor        | Pin      | AVR Register | Arduino Uno Pin |
| ------------- | -------- | ------------ | --------------- |
| Entrance TRIG | TRIG_IN  |     PD2      |       D2        |
| Entrance ECHO | ECHO_IN  |     PD3      |       D3        |
| Exit TRIG     | TRIG_OUT |     PD4      |       D4        |
| Exit ECHO     | ECHO_OUT |     PD5      |       D5        |

### Servo Motor

| Signal            | AVR Register | Arduino Uno Pin |
| ----------------- | ------------ | --------------- |
| PWM Output (OC1A) |      PB1     |        D9       |

The servo is controlled using **Timer1 Fast PWM Mode 14** (50 Hz signal, 20 ms period).

### LEDs

| LED       | AVR Register | Arduino Uno Pin |
| --------- | ------------ | --------------- |
| Green LED |      PB2     |       D10       |
| Red LED   |      PB3     |       D11       |

### Buzzer

| Component | AVR Register | Arduino Uno Pin |
| --------- | ------------ | --------------- |
| Buzzer    |      PD6     |        D6       |

### LCD (I2C)

| Signal | AVR Register | Arduino Uno Pin |
| ------ | ------------ | --------------- |
| SDA    |      PC4     |        A4       |
| SCL    |      PC5     |        A5       |

> The TWI peripheral drives `SDA`/`SCL` automatically in open-drain mode once `TWEN` is set — no manual `DDRC` configuration is needed. Pull-up resistors are provided by the PCF8574 module. LCD I2C address: `0x27`.

## 🛠️ Software Architecture

The project follows a modular embedded architecture:

```
.
├── main.c
│
├── config.h
│
├── ultrasonic/
│   ├── ultrasonic.c
│   └── ultrasonic.h
│
├── servo/
│   ├── servo.c
│   └── servo.h
│
├── lcd_i2c/
│   ├── lcd_i2c.c
│   └── lcd_i2c.h
│
├── twi/
│   ├── twi.c
│   └── twi.h
│
├── timer0/
│   ├── timer0.c
│   └── timer0.h
│
├── buzzer/
│   ├── buzzer.c
│   └── buzzer.h
│
└── led/
    ├── led.c
    └── led.h
```

Each hardware module has:

- a `.c` file containing implementation,
- a `.h` file exposing public functions.

This improves readability, maintenance, and scalability.

## 💻 Software Stack

### Programming Language

- **Embedded C**

### Platform

- AVR Microcontroller (ATmega328P)

### Development Approach

- Direct register programming
- Modular drivers
- Interrupt-based timing
- Hardware abstraction

## 🔧 Peripheral Implementation

### Ultrasonic Measurement (HC-SR04)

The distance measurement follows:

- Pull `TRIG` low for 2 µs, then high for 10 µs to generate the trigger pulse.
- Measure the `ECHO` pulse duration via active polling.
- Convert time to distance:

```
Distance(cm) = Echo_Time(µs) / 58
```

A timeout (30,000 µs ≈ 30 ms) on each waiting phase prevents the program from blocking forever if no echo is received; a sentinel value (999 cm) is returned in that case.

### ⏱️ Timer0 — Millisecond Counter

Timer0 is configured in:

- CTC mode
- Prescaler = 64
- `OCR0A = 249` → interrupt every 1 ms (`16 MHz / 64 / 250 = 1000 Hz`)
- Interrupt enabled

The interrupt increments a global millisecond counter:

```c
counter_ms++;
```

This provides a non-blocking timing system, exposed via `get_millis()`, used for the barrier opening duration and general system timing.

### 🚧 Servo Barrier Control (Timer1 PWM)

The barrier uses Timer1 PWM.

Configuration:

- Fast PWM Mode 14 (`TOP = ICR1`)
- Prescaler = 8
- `ICR1 = 39999` → PWM frequency = `16 MHz / (8 × 40000) = 50 Hz` (20 ms period), matching standard RC servo timing.

Servo positions:

|    Action   |    PWM value   | Pulse width |
| ----------- | -------------- | ----------- |
| Closed (0°) | `OCR1A = 2000` | 1.0 ms      |
| Open (90°)  | `OCR1A = 3000` | 1.5 ms      |

### 🔗 I2C / TWI Communication

The TWI peripheral is configured as a 100 kHz I2C master:

- `TWBR = 72`, prescaler = 1 → SCL frequency = `16 MHz / (16 + 2 × 72) = 100 kHz`

A minimal driver (`TWI_init`, `TWI_start`, `TWI_stop`, `TWI_write`) implements the master-transmit sequence used by `PCF8574_write()` to send a full byte to the I2C expander (address `0x27`) on every LCD update.

### 📟 LCD Communication

The LCD communicates through:

```
AVR
 |
 | TWI / I2C
 |
PCF8574 Expander
 |
LCD 16x2
```

The PCF8574 reduces the number of required GPIO pins by converting I2C communication into parallel LCD signals (4-bit mode).

LCD features implemented:

- Initialization
- Commands
- Character writing
- String display
- Number display
- Parking slot update

## ⚙️ Configuration

All main parameters are centralized in `config.h`:

```c
#define F_CPU 16000000UL
#define MAX_SLOTS 5
#define DETECTION_DISTANCE 10
#define BARRIER_UP_TIME 3000
```

This allows easy modification without changing application logic.

## 🚀 Build & Upload

### Requirements

- AVR-GCC toolchain
- avrdude
- Arduino Uno (bootloader via USB)

### Using the build script (recommended)

A `build.sh` script is provided at the root of the repository.

```bash
# Compile only
./build.sh

# Compile + flash
./build.sh flash
```

> On Windows, edit `PORT` in `build.sh` to match your COM port (e.g. `COM3`).

### Manual build

```bash
avr-gcc -mmcu=atmega328p -DF_CPU=16000000UL -Os -std=c99 -Wall \
  Smart_Parking/main.c \
  Smart_Parking/timer0/timer0.c \
  Smart_Parking/servo/servo.c \
  Smart_Parking/ultrasonic/ultrasonic.c \
  Smart_Parking/twi/twi.c \
  Smart_Parking/lcd_i2c/lcd_i2c.c \
  Smart_Parking/buzzer/buzzer.c \
  Smart_Parking/led/led.c \
  -o smart_parking.elf

avr-objcopy -O ihex -R .eeprom smart_parking.elf smart_parking.hex

avrdude -c arduino -p atmega328p -P /dev/ttyUSB0 -b 115200 -U flash:w:smart_parking.hex:i
```

> Replace `/dev/ttyUSB0` with the correct serial port (`COMx` on Windows).

## ⚠️ Known Limitations

- No debouncing on vehicle detection: a vehicle still present after the barrier closes will immediately re-trigger the state machine.
- Ultrasonic readings are blocking (active polling with timeout), which briefly stalls the main loop.
- Sensors are not polled while in `ENTRY_PROCESS` / `EXIT_PROCESS` — the system does not detect new vehicles while the barrier is active.
- Slot counting is purely event-based; there is no per-slot occupancy sensor.

## 🔮 Possible Improvements

Future improvements could include:

- Debounce / anti-bounce filtering on ultrasonic detection.
- EEPROM storage for slot count persistence.
- RFID access control.
- Real-time clock integration.
- Wireless monitoring (ESP8266 / ESP32).
- Web dashboard.
- Interrupt-based ultrasonic measurement.
- Better fault detection.

## 👨‍💻 Project Structure Philosophy

This project follows embedded software engineering principles:

✅ Modular drivers
✅ Hardware abstraction
✅ Clear separation between application and peripherals
✅ Configurable parameters
✅ Low-level register control

The objective is not only to build a working prototype, but also to demonstrate a maintainable embedded system architecture.

## 📄 License

This project is intended for educational and demonstration purposes.
