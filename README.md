# Water Tank Level Monitoring System

An Arduino Uno reads an HC-SR04 ultrasonic sensor every 500 ms and controls a pump (through a relay), a buzzer and an I2C LCD.

![Wiring diagram](wiring_diagram.png)

## Behaviour
| Water level | Pump | Buzzer |
|---|---|---|
| 10% or below | ON | ON |
| 11% to 20% | ON | OFF |
| 21% to 89% | Holds last state | OFF |
| 90% to 94% | OFF | OFF |
| 95% or above | OFF | ON |

If the sensor returns no echo, the pump and buzzer turn off and the LCD shows an error.

Level (%) = (tank height - measured distance) / tank height x 100, with a tank height of 100 cm.

## Components
Arduino Uno, HC-SR04, 16x2 I2C LCD (address 0x27), relay module, buzzer, LED (stands in for the pump), 220 ohm resistor.

## Wiring
| Part | Pin | Connects to |
|---|---|---|
| HC-SR04 | VCC, GND | 5V, GND |
| HC-SR04 | TRIG | D9 |
| HC-SR04 | ECHO | D10 |
| Relay | VCC, GND, IN | 5V, GND, D7 |
| Relay | COM | 5V |
| Relay | NO | 220 ohm resistor, then LED anode |
| LED | Cathode | GND |
| Buzzer | +, - | D8, GND |
| LCD | VCC, GND | 5V, GND |
| LCD | SDA, SCL | A4, A5 |

## Run in the Wokwi simulator
1. Create a new Arduino Uno project on wokwi.com.
2. Copy in `sketch.ino` and `diagram.json`, and add the `LiquidCrystal I2C` library.
3. Start the simulation, click the HC-SR04 and change the distance. 90 cm is 10% full, 5 cm is 95% full.
