#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
// Joystick pins
#define JOYSTICK_X A0
#define JOYSTICK_Y A1
#define JOYSTICK_BUTTON 2
void setup() {
  pinMode(JOYSTICK_BUTTON, INPUT_PULLUP);
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
    for (;;);
  }
  display.clearDisplay();
  display.display();
}
void drawEye(int x, int y) {
  display.drawCircle(32, 32, 15, SSD1306_WHITE); // Left eye
  display.drawCircle(96, 32, 15, SSD1306_WHITE); // Right eye
  display.fillCircle(32 + x, 32 + y, 5, SSD1306_WHITE); // Left pupil
  display.fillCircle(96 + x, 32 + y, 5, SSD1306_WHITE); // Right pupil
}
void drawEyelids() {
  display.drawLine(17, 32, 47, 32, SSD1306_WHITE);  // Left lid
  display.drawLine(81, 32, 111, 32, SSD1306_WHITE); // Right lid
}
void loop() {
  int joystickX = analogRead(JOYSTICK_X);
  int joystickY = analogRead(JOYSTICK_Y);
  bool buttonPressed = !digitalRead(JOYSTICK_BUTTON);
  int pupilX = map(joystickX, 0, 1023, -7, 7);
  int pupilY = map(joystickY, 0, 1023, -7, 7);
  display.clearDisplay();
  if (buttonPressed) {
    drawEyelids(); // Close eyes
  } else {
    drawEye(pupilX, pupilY); // Move pupils
  }
  display.display();
  delay(50);
}
