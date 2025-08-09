#include <Arduino.h>
#include <TFT_eSPI.h>
#include <SPI.h>
#include <esp_log.h>

// Initialize display
TFT_eSPI tft = TFT_eSPI();

// Logging tag
static const char* TAG = "ST7789V2_DEMO";

// Function declarations
void runDemo(int step);
void colorTest();
void shapeDemo();
void textDemo();
void gradientDemo();
void bouncing_ball();
void scrollingText();
void analogClock();
void pixelArt();

// Demo variables
int demo_step = 0;
unsigned long last_update = 0;
const unsigned long demo_interval = 3000; // 3 seconds per demo

// Color definitions
#define TFT_GREY 0x5AEB

void setup() {
  Serial.begin(115200);
  
  // Set log level for verbose output
  esp_log_level_set(TAG, ESP_LOG_VERBOSE);
  
  ESP_LOGI(TAG, "=== ST7789V2 LCD Demo Starting ===");
  
  // Initialize pin modes first
  pinMode(25, OUTPUT); // Old backlight pin for compatibility
  pinMode(15, OUTPUT); // New backlight pin
  digitalWrite(25, HIGH);
  digitalWrite(15, HIGH);
  ESP_LOGV(TAG, "Backlight pins initialized (GPIO25 and GPIO15)");
  
  // Initialize the display
  ESP_LOGD(TAG, "Initializing TFT display...");
  tft.init();
  ESP_LOGV(TAG, "TFT init() completed successfully");
  
  tft.setRotation(0); // Portrait mode
  ESP_LOGV(TAG, "Display rotation set to 0 (portrait mode)");
  
  // Test basic display functionality
  ESP_LOGD(TAG, "Testing display with color sequence...");
  tft.fillScreen(TFT_RED);
  delay(1000);
  
  tft.fillScreen(TFT_GREEN);
  delay(1000);
  
  tft.fillScreen(TFT_BLUE);
  delay(1000);
  
  // Clear screen with black
  tft.fillScreen(TFT_BLACK);
  ESP_LOGV(TAG, "Color test sequence completed");
  
  // Welcome message with larger, more visible text
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextSize(3);
  tft.setCursor(20, 50);
  tft.println("ST7789V2");
  ESP_LOGV(TAG, "Title text rendered");
  
  tft.setTextSize(2);
  tft.setCursor(30, 100);
  tft.println("240x280");
  tft.setCursor(50, 130);
  tft.println("Demo");
  ESP_LOGV(TAG, "Subtitle text rendered");
  
  // Draw a test rectangle to verify drawing functions
  tft.drawRect(10, 10, 220, 260, TFT_WHITE);
  tft.fillRect(50, 180, 140, 40, TFT_RED);
  ESP_LOGV(TAG, "Test shapes drawn (border rectangle and filled rectangle)");
  
  delay(3000);
  last_update = millis();
  ESP_LOGI(TAG, "Setup completed successfully - starting main demo loop");
}

void loop() {
  unsigned long current_time = millis();
  
  if (current_time - last_update >= demo_interval) {
    ESP_LOGV(TAG, "Demo interval reached, switching to next demo");
    runDemo(demo_step);
    demo_step = (demo_step + 1) % 8; // 8 different demos
    ESP_LOGD(TAG, "Next demo will be step %d", demo_step);
    last_update = current_time;
  }
  
  // Continue running animated demos during their time slot
  // We need to check the PREVIOUS demo_step since it was just incremented
  int current_demo = (demo_step == 0) ? 7 : demo_step - 1;
  unsigned long time_in_demo = current_time - last_update;
  
  if(time_in_demo < demo_interval) {
    switch(current_demo) {
      case 4: // Bouncing ball
        bouncing_ball();
        break;
      case 5: // Scrolling text  
        scrollingText();
        break;
      case 6: // Analog clock
        analogClock();
        break;
      default:
        // Static demos don't need continuous updates
        delay(50);
        break;
    }
  }
}

void runDemo(int step) {
  ESP_LOGD(TAG, "Running demo step %d", step);
  switch(step) {
    case 0:
      ESP_LOGV(TAG, "Starting color test demo");
      colorTest();
      break;
    case 1:
      ESP_LOGV(TAG, "Starting shapes demo");
      shapeDemo();
      break;
    case 2:
      ESP_LOGV(TAG, "Starting text demo");
      textDemo();
      break;
    case 3:
      ESP_LOGV(TAG, "Starting gradient demo");
      gradientDemo();
      break;
    case 4:
      ESP_LOGV(TAG, "Starting bouncing ball demo");
      bouncing_ball();
      break;
    case 5:
      ESP_LOGV(TAG, "Starting scrolling text demo");
      scrollingText();
      break;
    case 6:
      ESP_LOGV(TAG, "Starting analog clock demo");
      analogClock();
      break;
    case 7:
      ESP_LOGV(TAG, "Starting pixel art demo");
      pixelArt();
      break;
  }
}

void colorTest() {
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_WHITE);
  tft.setTextSize(2);
  tft.setCursor(30, 10);
  tft.println("Color Test");
  
  // Draw color bars
  int barHeight = 30;
  int y_start = 50;
  
  tft.fillRect(0, y_start, 240, barHeight, TFT_RED);
  tft.fillRect(0, y_start + barHeight, 240, barHeight, TFT_GREEN);
  tft.fillRect(0, y_start + 2*barHeight, 240, barHeight, TFT_BLUE);
  tft.fillRect(0, y_start + 3*barHeight, 240, barHeight, TFT_YELLOW);
  tft.fillRect(0, y_start + 4*barHeight, 240, barHeight, TFT_MAGENTA);
  tft.fillRect(0, y_start + 5*barHeight, 240, barHeight, TFT_CYAN);
  tft.fillRect(0, y_start + 6*barHeight, 240, barHeight, TFT_WHITE);
}

void shapeDemo() {
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_WHITE);
  tft.setTextSize(2);
  tft.setCursor(30, 10);
  tft.println("Shapes Demo");
  
  // Draw various shapes
  tft.drawRect(20, 40, 80, 60, TFT_RED);
  tft.fillRect(120, 40, 80, 60, TFT_GREEN);
  
  tft.drawCircle(60, 140, 30, TFT_BLUE);
  tft.fillCircle(160, 140, 30, TFT_YELLOW);
  
  tft.drawTriangle(20, 200, 50, 180, 80, 200, TFT_MAGENTA);
  tft.fillTriangle(120, 200, 150, 180, 180, 200, TFT_CYAN);
  
  // Draw lines
  for(int i = 0; i < 10; i++) {
    tft.drawLine(0, 230 + i*2, 240, 230 + i*2, tft.color565(255, i*25, 0));
  }
}

void textDemo() {
  tft.fillScreen(TFT_NAVY);
  
  tft.setTextColor(TFT_WHITE);
  tft.setTextSize(1);
  tft.setCursor(80, 10);
  tft.println("Text Demo");
  
  // Different text sizes
  tft.setTextSize(1);
  tft.setCursor(10, 30);
  tft.setTextColor(TFT_WHITE);
  tft.println("Size 1: Hello World!");
  
  tft.setTextSize(2);
  tft.setCursor(10, 50);
  tft.setTextColor(TFT_RED);
  tft.println("Size 2: ESP32");
  
  tft.setTextSize(3);
  tft.setCursor(10, 80);
  tft.setTextColor(TFT_GREEN);
  tft.println("Size 3");
  
  // Different colors
  const char* colors[] = {"RED", "GREEN", "BLUE", "YELLOW", "MAGENTA", "CYAN"};
  uint16_t colorValues[] = {TFT_RED, TFT_GREEN, TFT_BLUE, TFT_YELLOW, TFT_MAGENTA, TFT_CYAN};
  
  tft.setTextSize(1);
  for(int i = 0; i < 6; i++) {
    tft.setCursor(10, 130 + i*20);
    tft.setTextColor(colorValues[i]);
    tft.println(colors[i]);
  }
}

void gradientDemo() {
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_WHITE);
  tft.setTextSize(2);
  tft.setCursor(20, 10);
  tft.println("Gradient Demo");
  
  // Horizontal gradient
  for(int x = 0; x < 240; x++) {
    uint16_t color = tft.color565(x*255/240, 0, 255-x*255/240);
    tft.drawFastVLine(x, 40, 60, color);
  }
  
  // Vertical gradient
  for(int y = 0; y < 80; y++) {
    uint16_t color = tft.color565(0, y*255/80, 255-y*255/80);
    tft.drawFastHLine(0, 120+y, 240, color);
  }
  
  // Radial gradient effect
  for(int r = 0; r < 40; r++) {
    uint16_t color = tft.color565(255-r*6, r*6, 128);
    tft.drawCircle(120, 240, r, color);
  }
}

void bouncing_ball() {
  static bool first_call = true;
  static int x = 120, y = 140;
  static int old_x = 120, old_y = 140;  // Store previous position
  static int dx = 3, dy = 4;
  static int ball_size = 10;
  static unsigned long last_ball_update = 0;
  static unsigned long demo_start_time = 0;
  
  // Initialize on first call
  if(first_call) {
    tft.fillScreen(TFT_BLACK);
    tft.setTextColor(TFT_WHITE);
    tft.setTextSize(2);
    tft.setCursor(10, 10);
    tft.println("Bouncing Ball");
    
    // Reset ball position and timing
    x = 120;
    y = 140;
    old_x = x;
    old_y = y;
    dx = 3;
    dy = 4;
    demo_start_time = millis();
    last_ball_update = millis();
    first_call = false;
    
    // Draw initial ball
    tft.fillCircle(x, y, ball_size, TFT_RED);
    
    ESP_LOGV(TAG, "Bouncing ball demo initialized");
  }
  
  // Animate the ball continuously for 3 seconds
  unsigned long current_time = millis();
  if(current_time - demo_start_time < 3000) {
    // Update ball position every 50ms for smooth animation
    if(current_time - last_ball_update >= 50) {
      // Store old position
      old_x = x;
      old_y = y;
      
      // Update position
      x += dx;
      y += dy;
      
      // Bounce off walls (considering ball size)
      if(x <= ball_size || x >= 240-ball_size) {
        dx = -dx;
        ESP_LOGV(TAG, "Ball bounced horizontally at x=%d", x);
      }
      if(y <= 30+ball_size || y >= 280-ball_size) {
        dy = -dy;
        ESP_LOGV(TAG, "Ball bounced vertically at y=%d", y);
      }
      
      // Keep ball within bounds (safety check)
      x = constrain(x, ball_size, 240-ball_size);
      y = constrain(y, 30+ball_size, 280-ball_size);
      
      // Only redraw if position actually changed
      if(x != old_x || y != old_y) {
        // Clear old ball position with black circle
        tft.fillCircle(old_x, old_y, ball_size, TFT_BLACK);
        
        // Draw new ball position
        tft.fillCircle(x, y, ball_size, TFT_RED);
      }
      
      last_ball_update = current_time;
    }
    
    // Minimal delay to prevent overwhelming the display
    delay(10);
  } else {
    // Demo time is up, reset for next time
    first_call = true;
  }
}

void scrollingText() {
  static bool first_call = true;
  static int scroll_pos = 240;
  static int old_scroll_pos = 240;
  static unsigned long last_scroll_update = 0;
  static unsigned long demo_start_time = 0;
  
  // Initialize on first call
  if(first_call) {
    tft.fillScreen(TFT_BLACK);
    tft.setTextColor(TFT_GREEN);
    tft.setTextSize(2);
    tft.setCursor(30, 10);
    tft.println("Scrolling Text");
    
    scroll_pos = 240;
    old_scroll_pos = 240;
    demo_start_time = millis();
    last_scroll_update = millis();
    first_call = false;
    
    ESP_LOGV(TAG, "Scrolling text demo initialized");
  }
  
  // Animate scrolling for 3 seconds
  unsigned long current_time = millis();
  if(current_time - demo_start_time < 3000) {
    // Update scroll position every 75ms (slower for less flicker)
    if(current_time - last_scroll_update >= 75) {
      // Store old position
      old_scroll_pos = scroll_pos;
      scroll_pos -= 3; // Slower movement
      
      if(scroll_pos < -400) scroll_pos = 240;
      
      // Only redraw if position changed significantly
      if(abs(scroll_pos - old_scroll_pos) >= 3) {
        // Clear only the text area, not the entire region
        tft.fillRect(0, 100, 240, 80, TFT_BLACK);
        
        // Draw scrolling text at new position
        tft.setTextColor(TFT_CYAN);
        tft.setCursor(scroll_pos, 120);
        tft.println("ESP32 with ST7789V2 Display Demo!");
        
        tft.setTextColor(TFT_YELLOW);
        tft.setCursor(scroll_pos, 150);
        tft.println("240x280 pixels, 65K colors");
      }
      
      last_scroll_update = current_time;
    }
    
    delay(20); // Longer delay to reduce update frequency
  } else {
    // Demo time is up, reset for next time
    first_call = true;
  }
}

void analogClock() {
  static bool first_call = true;
  static unsigned long last_clock_update = 0;
  static unsigned long demo_start_time = 0;
  static int last_seconds = -1;  // Track when seconds change
  static bool clock_face_drawn = false;
  
  // Initialize on first call
  if(first_call) {
    tft.fillScreen(TFT_BLACK);
    tft.setTextColor(TFT_WHITE);
    tft.setTextSize(2);
    tft.setCursor(50, 10);
    tft.println("Analog Clock");
    
    demo_start_time = millis();
    last_clock_update = millis();
    last_seconds = -1;
    clock_face_drawn = false;
    first_call = false;
    
    ESP_LOGV(TAG, "Analog clock demo initialized");
  }
  
  // Update clock for 3 seconds
  unsigned long current_time = millis();
  if(current_time - demo_start_time < 3000) {
    // Update clock every 200ms (less frequent updates)
    if(current_time - last_clock_update >= 200) {
      int centerX = 120;
      int centerY = 150;
      int radius = 60;
      
      // Get current time (simulated)
      unsigned long currentTime = millis() / 1000;
      int seconds = currentTime % 60;
      int minutes = (currentTime / 60) % 60;
      int hours = (currentTime / 3600) % 12;
      
      // Only redraw if seconds changed (reduces flicker)
      if(seconds != last_seconds) {
        // Draw clock face only once or when seconds change significantly
        if(!clock_face_drawn || (seconds % 5 == 0)) {
          // Clear clock area
          tft.fillCircle(centerX, centerY, radius + 5, TFT_BLACK);
          
          // Draw clock face
          tft.drawCircle(centerX, centerY, radius, TFT_WHITE);
          tft.drawCircle(centerX, centerY, radius-1, TFT_WHITE);
          
          // Draw hour markers
          for(int i = 0; i < 12; i++) {
            float angle = i * 30 * PI / 180;
            int x1 = centerX + (radius-10) * cos(angle - PI/2);
            int y1 = centerY + (radius-10) * sin(angle - PI/2);
            int x2 = centerX + (radius-5) * cos(angle - PI/2);
            int y2 = centerY + (radius-5) * sin(angle - PI/2);
            tft.drawLine(x1, y1, x2, y2, TFT_WHITE);
          }
          
          clock_face_drawn = true;
        } else {
          // Just clear the hands area
          tft.fillCircle(centerX, centerY, radius-10, TFT_BLACK);
        }
        
        // Draw hands
        // Hour hand
        float hourAngle = (hours + minutes/60.0) * 30 * PI / 180;
        int hourX = centerX + 30 * cos(hourAngle - PI/2);
        int hourY = centerY + 30 * sin(hourAngle - PI/2);
        tft.drawLine(centerX, centerY, hourX, hourY, TFT_RED);
        tft.drawLine(centerX+1, centerY, hourX+1, hourY, TFT_RED); // Thicker line
        
        // Minute hand
        float minuteAngle = minutes * 6 * PI / 180;
        int minuteX = centerX + 45 * cos(minuteAngle - PI/2);
        int minuteY = centerY + 45 * sin(minuteAngle - PI/2);
        tft.drawLine(centerX, centerY, minuteX, minuteY, TFT_GREEN);
        
        // Second hand (thinner, only draw every other update to reduce flicker)
        if(seconds % 2 == 0) {
          float secondAngle = seconds * 6 * PI / 180;
          int secondX = centerX + 50 * cos(secondAngle - PI/2);
          int secondY = centerY + 50 * sin(secondAngle - PI/2);
          tft.drawLine(centerX, centerY, secondX, secondY, TFT_YELLOW);
        }
        
        // Center dot
        tft.fillCircle(centerX, centerY, 3, TFT_WHITE);
        
        last_seconds = seconds;
      }
      
      last_clock_update = current_time;
    }
    
    delay(50); // Reasonable delay for clock updates
  } else {
    // Demo time is up, reset for next time
    first_call = true;
  }
}

void pixelArt() {
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_WHITE);
  tft.setTextSize(2);
  tft.setCursor(40, 10);
  tft.println("Pixel Art");
  
  // Draw a simple pixel art smiley face
  int startX = 70;
  int startY = 60;
  int pixelSize = 8;
  
  // Define smiley face pattern (12x12)
  uint16_t smiley[12][12] = {
    {0,0,0,1,1,1,1,1,1,0,0,0},
    {0,0,1,1,1,1,1,1,1,1,0,0},
    {0,1,1,1,1,1,1,1,1,1,1,0},
    {1,1,1,2,2,1,1,2,2,1,1,1},
    {1,1,1,2,2,1,1,2,2,1,1,1},
    {1,1,1,1,1,1,1,1,1,1,1,1},
    {1,1,1,1,1,1,1,1,1,1,1,1},
    {1,1,2,1,1,1,1,1,1,2,1,1},
    {1,1,1,2,1,1,1,1,2,1,1,1},
    {0,1,1,1,2,2,2,2,1,1,1,0},
    {0,0,1,1,1,1,1,1,1,1,0,0},
    {0,0,0,1,1,1,1,1,1,0,0,0}
  };
  
  for(int y = 0; y < 12; y++) {
    for(int x = 0; x < 12; x++) {
      uint16_t color = TFT_BLACK;
      if(smiley[y][x] == 1) color = TFT_YELLOW;
      else if(smiley[y][x] == 2) color = TFT_BLACK;
      
      if(smiley[y][x] != 0) {
        tft.fillRect(startX + x*pixelSize, startY + y*pixelSize, pixelSize, pixelSize, color);
      }
    }
  }
  
  // Draw some decorative pixels around
  for(int i = 0; i < 50; i++) {
    int x = random(240);
    int y = random(80) + 200;
    uint16_t color = tft.color565(random(256), random(256), random(256));
    tft.fillRect(x, y, 4, 4, color);
  }
}