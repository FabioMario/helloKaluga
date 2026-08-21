#include <Adafruit_NeoPixel.h>

constexpr uint8_t LED_PIN = 2;
constexpr uint16_t LED_COUNT = 1;
constexpr unsigned long BLINK_INTERVAL_MS = 500;

Adafruit_NeoPixel pixels(LED_COUNT, LED_PIN, NEO_GRB + NEO_KHZ800);

bool ledOn = false;
unsigned long lastToggle = 0;

void setup() {
  Serial.begin(115200);
  while (!Serial) {
    delay(10);
  }

  pixels.begin();
  pixels.clear();
  pixels.show();

  Serial.println("Firmware base iniciado: LED RGB direccionable + monitor serie.");
}

void loop() {
  const unsigned long now = millis();
  if (now - lastToggle >= BLINK_INTERVAL_MS) {
    lastToggle = now;
    ledOn = !ledOn;

    if (ledOn) {
      pixels.setPixelColor(0, pixels.Color(0, 255, 0));
      Serial.println("LED RGB: ON (verde)");
    } else {
      pixels.setPixelColor(0, pixels.Color(0, 0, 0));
      Serial.println("LED RGB: OFF");
    }

    pixels.show();
  }
}
