# ESP32 ST7789V2 LCD Demo

This project demonstrates the capabilities of a 1.69" 240x280 pixel color LCD display with ST7789V2 controller connected to an ESP32-WROOM module.

## Hardware Requirements

- ESP32-WROOM development board
- 1.69" ST7789V2 240x280 pixel LCD display
- Jumper wires for connections

## Wiring Connections

| Display Pin | ESP32 Pin | Function |
|-------------|-----------|----------|
| DIN         | D23       | SPI MOSI (Hardware SPI) |
| CLK         | D18       | SPI Clock (Hardware SPI) |
| CS          | D5        | Chip Select |
| DC          | D2        | Data/Command |
| RST         | D4        | Reset |
| BL          | D15       | Backlight Control |
| VCC         | 3.3V      | Power Supply |
| GND         | GND       | Ground |

## Features Demonstrated

The demo cycles through 8 different display capabilities every 3 seconds:

1. **Color Test** - Shows primary color bars to test display colors
2. **Shapes Demo** - Demonstrates drawing rectangles, circles, triangles, and lines
3. **Text Demo** - Shows different text sizes and colors
4. **Gradient Demo** - Displays horizontal, vertical, and radial gradients
5. **Bouncing Ball** - Animated bouncing ball physics simulation
6. **Scrolling Text** - Horizontally scrolling text animation
7. **Analog Clock** - Real-time analog clock with moving hands
8. **Pixel Art** - Pixelated smiley face and random colored pixels

## Library Dependencies

- **TFT_eSPI**: Hardware-optimized graphics library for ESP32 and various displays
- **Adafruit GFX Library**: Core graphics library providing drawing primitives

## Configuration

The display is configured through build flags in `platformio.ini`:
- Display driver: ST7789_2_DRIVER
- Resolution: 240x280 pixels
- SPI frequency: 27MHz for optimal performance
- Pin assignments as per wiring diagram above

## Usage

1. Wire the display according to the connection table above
2. Upload the code to your ESP32
3. The demo will start automatically and cycle through different demonstrations
4. Monitor serial output at 115200 baud for debug information

## Display Capabilities Showcased

- **65K Colors**: Full 16-bit color depth (RGB565)
- **Fast SPI Communication**: 27MHz SPI for smooth animations
- **Hardware Acceleration**: Optimized drawing functions
- **Multiple Font Sizes**: From small text to large displays
- **Geometric Shapes**: Lines, rectangles, circles, triangles
- **Bitmap Graphics**: Pixel-level control for custom graphics
- **Smooth Animations**: Real-time graphics updates
- **Text Rendering**: Multiple fonts and sizes with color support

## Troubleshooting

If the display doesn't work:
1. Double-check all wiring connections
2. Ensure power supply is stable (3.3V)
3. Verify the display is ST7789V2 compatible
4. Check serial monitor for error messages
5. Try reducing SPI frequency if display is unstable

## Extending the Demo

You can easily add new demonstrations by:
1. Adding a new case to the `runDemo()` switch statement
2. Implementing your custom display function
3. Updating the modulo value in the main loop (currently 8)

The TFT_eSPI library provides many more functions for advanced graphics, including:
- Sprite handling for flicker-free animations
- Font loading from files
- Image display from memory or files
- Touch screen support (if available)
- DMA transfers for maximum performance
