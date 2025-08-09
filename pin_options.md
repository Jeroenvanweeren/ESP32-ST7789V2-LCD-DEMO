# ESP32 ST7789V2 Pin Configuration Options

## Option 1: Ultra-Safe (Current - Software SPI)
- DIN: GPIO21 (D21)
- CLK: GPIO22 (D22) 
- CS:  GPIO16 (D16)
- DC:  GPIO17 (D17)
- RST: GPIO19 (D19)
- BL:  GPIO32 (D32)

## Option 2: Hardware SPI Alternative
- DIN: GPIO23 (MOSI - Hardware SPI)
- CLK: GPIO18 (SCLK - Hardware SPI)
- CS:  GPIO33 (Safe GPIO)
- DC:  GPIO25 (Safe GPIO)
- RST: GPIO26 (Safe GPIO)
- BL:  GPIO27 (Safe GPIO)

## Option 3: Conservative Mix
- DIN: GPIO21 (Software SPI)
- CLK: GPIO22 (Software SPI)
- CS:  GPIO33 (Safe)
- DC:  GPIO25 (Safe)
- RST: GPIO26 (Safe)
- BL:  GPIO27 (Safe)

## Option 4: VSPI Alternative
- DIN: GPIO23 (MOSI)
- CLK: GPIO18 (SCLK)
- CS:  GPIO32 (Safe)
- DC:  GPIO33 (Safe)
- RST: GPIO25 (Safe)
- BL:  GPIO26 (Safe)

## Pins to AVOID:
- GPIO0: Boot mode selection
- GPIO6-11: Internal flash (NEVER use)
- GPIO12: Flash voltage during boot
- GPIO13-14: Can interfere with some boards
- GPIO15: Has pullup requirements
- GPIO34-39: Input only (can't be outputs)

## Notes:
- Option 1 is slowest but most reliable
- Option 2 is fastest but may need display disconnect for upload
- GPIO21/22 are I2C pins but work great for SPI
- GPIO32/33 are ADC pins, excellent for backlight PWM
