#include <PicoDVI.h>                 
#include <Fonts/FreeSansBold18pt7b.h>

DVIGFX16 display(DVI_RES_320x240p60, pico_sock_cfg);

uint32_t pixelIndex = 0;

void setup() {
  // Adapted from PicoDVI Github page, ensures the board has enough memory to actually run the video stream
  if (!display.begin()) {
    pinMode(LED_BUILTIN, OUTPUT);
    for (;;) digitalWrite(LED_BUILTIN, (millis() / 500) & 1);
  }
}

#define PAUSE 25

void slow_fill() {
  if(pixelIndex >= display.width() * display.height()) { return; }

  uint32_t x = pixelIndex % display.width();
  uint32_t y = pixelIndex / display.width();
  display.drawPixel(x, y, pixelIndex);  

  pixelIndex++;

  delay(PAUSE);
  
}


void loop() {
  slow_fill();
}
