#include <SPI.h>
#include <math.h>
#include "epd2in13_V4.h"
#include "epdpaint.h"
#include "star.h"

#define COLORED     0
#define UNCOLORED   1

// ESP32 has enough RAM for the full 128 x 250 frame buffer:
// 128 / 8 = 16 bytes per row, 16 * 250 = 4000 bytes.
#define IMAGE_WIDTH  128
#define IMAGE_HEIGHT EPD_HEIGHT

unsigned char image[(IMAGE_WIDTH / 8) * IMAGE_HEIGHT];
Paint paint(image, IMAGE_WIDTH, IMAGE_HEIGHT);
Epd epd;

void setup()
{
  Serial.begin(115200);
  delay(200);

  Serial.println("epd FAST: init");
  int initResult = epd.Init(FAST);
  Serial.printf("epd FAST: init returned %d\r\n", initResult);
  if (initResult != 0) {
    return;
  }

  // Splash screen: the star image.
  Serial.println("splash: draw star");
  epd.Display_Fast(star);
  Serial.println("splash: star done");
  delay(2000);

  Serial.println("epd FULL: init");
  initResult = epd.Init(FULL);
  Serial.printf("epd FULL: init returned %d\r\n", initResult);
  if (initResult != 0) {
    return;
  }

  // Screen 1: title and border.
  Serial.println("screen 1: title");
  paint.Clear(UNCOLORED);
  paint.DrawStringAt(20, 15, "Smart Display", &Font12, COLORED);
  paint.DrawRectangle(5, 5, 115, 35, COLORED);
  epd.Display(image);
  Serial.println("screen 1: done");
  delay(1500);

  // Screen 2: weather information and sun icon.
  Serial.println("screen 2: weather");
  paint.Clear(UNCOLORED);
  paint.DrawStringAt(10, 5, "Weather:", &Font12, COLORED);
  paint.DrawStringAt(10, 25, "Sun 26C", &Font12, COLORED);

  int centerX = 90;
  int centerY = 20;
  int radius = 8;

  paint.DrawFilledCircle(centerX, centerY, radius, COLORED);

  for (int i = 0; i < 8; i++) {
    float angle = i * PI / 4;
    int x1 = centerX + cos(angle) * (radius + 2);
    int y1 = centerY + sin(angle) * (radius + 2);
    int x2 = centerX + cos(angle) * (radius + 10);
    int y2 = centerY + sin(angle) * (radius + 10);
    paint.DrawLine(x1, y1, x2, y2, COLORED);
  }

  for (int i = 0; i < 8; i++) {
    float angle = i * PI / 4 + PI / 8;
    int x1 = centerX + cos(angle) * (radius + 2);
    int y1 = centerY + sin(angle) * (radius + 2);
    int x2 = centerX + cos(angle) * (radius + 6);
    int y2 = centerY + sin(angle) * (radius + 6);
    paint.DrawLine(x1, y1, x2, y2, COLORED);
  }

  epd.Display(image);
  Serial.println("screen 2: done");
  delay(1500);

  // Screen 3: progress bar. Every step is a complete, valid screen.
  Serial.println("screen 3: progress");
  paint.Clear(UNCOLORED);
  paint.DrawStringAt(15, 5, "System Init...", &Font12, COLORED);
  paint.DrawRectangle(10, 25, 110, 35, COLORED);
  epd.Display(image);
  Serial.println("screen 3: 0%");

  for (int i = 20; i <= 100; i += 20) {
    paint.DrawFilledRectangle(11, 26, 11 + i, 34, COLORED);
    epd.Display(image);
    Serial.printf("screen 3: %d%%\r\n", i);
    delay(300);
  }
  delay(1000);

  // Screen 4: final message. Keep it on the display.
  Serial.println("screen 4: ready");
  paint.Clear(UNCOLORED);
  paint.DrawStringAt(20, 15, "Ready to use", &Font12, COLORED);
  epd.Display(image);
  Serial.println("screen 4: done");
  delay(2000);

  // Deep sleep without clearing so the final image stays visible.
  Serial.println("e-Paper sleep (image retained)");
  epd.Sleep();
}

void loop()
{
}
