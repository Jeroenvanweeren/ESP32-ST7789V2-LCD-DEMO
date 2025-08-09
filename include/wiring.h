/*
ESP32 ST7789V2 1.69" LCD Display Wiring Diagram (Ultra-Safe Configuration)
========================================================================

Display Pin  ->  ESP32 Pin  ->  Function
-----------------------------------------
DIN          ->  D21 (GPIO21) ->  SPI MOSI (Software SPI)
CLK          ->  D22 (GPIO22) ->  SPI Clock (Software SPI)
CS           ->  D33 (GPIO33) ->  Chip Select
DC           ->  D25 (GPIO25) ->  Data/Command
RST          ->  D19 (GPIO19) ->  Reset
BL           ->  D32 (GPIO32) ->  Backlight (PWM capable)
VCC          ->  3.3V         ->  Power
GND          ->  GND          ->  Ground

Display Specifications:
- Resolution: 240 x 280 pixels
- Controller: ST7789V2
- Color Depth: 65K colors (16-bit RGB565)
- Size: 1.69 inches diagonal
- Interface: Software SPI (no upload conflicts)

ULTRA-SAFE PIN SELECTION:
- GPIO21/22: I2C pins, totally safe for SPI
- GPIO16/17: Safe GPIO pins, no boot conflicts
- GPIO19: Safe GPIO, no special functions
- GPIO32: ADC pin, excellent for backlight PWM control
- NO pins that interfere with boot/flash operations

UPLOAD ADVANTAGE:
- These pins will NEVER interfere with ESP32 upload
- No need to disconnect display during programming
- Reliable uploads every time

Performance Notes:
- Software SPI is slower than hardware SPI
- Still very adequate for 240x280 display
- SPI frequency optimized at 8MHz for reliability
*/
