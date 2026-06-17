# A320 EFIS Panel

## Instruments
All the projects have been tested on Arduino Uno R3.

## Projects

### [a320_efis_adf_vor_tumbler](a320_efis_adf_vor_tumbler)

Consists of:
- 2 ADF / OFF / VOR tumblers
- 2 potentiometers for change map range and map view type. 

### [a320_efis_pressure](a320_efis_pressure)

Used 4-digit 7-segment TM1637 orange display.
Consists of:
- TM1637 display for show barometric pressure or "Std " phrase
- button for change baro type: inHg or hPa
- encoder for change pressure and change baro mode (STD or specific pressure) during press on encoder button

### [a320_efis_korry_buttons](a320_efis_korry_buttons)

Each physical Korry button has 4 wires:
- GND
- Green LED (with 300 Ohm resistor)
- White LED (with 300 Ohm resistor)
- Tact button (each button has resistor with custom resistance)

There are 2 lines of buttons:
- A0: FD, LS
- A1: CSTR, WPT, VOR.D, NDB, ARPT

Resistance of each button:
Line A0:
- FD - 100 Ohm
- LS - 6.8 kOhm

Line A1:
- CSTR - 100 Ohm
- WPT - 470 Ohm
- VOR.D - 1 kOhm
- NDB - 2.2 kOhm
- ARPT - 6.8 kOhm
