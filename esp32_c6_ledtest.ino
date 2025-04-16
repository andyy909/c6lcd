// ESP32-C6 Basic Test Sketch
// Requirements: LovyanGFX, Adafruit NeoPixel, WiFi
//Created by AHughes after hours to reading stupid limited docs

#include <LovyanGFX.hpp>
#include <WiFi.h>
#include <Adafruit_NeoPixel.h>

#define LCD_BL 22
#define RGB_IO 8
#define NUMPIXELS 1

const char* ssid = "YOUR_SSID";
const char* password = "YOUR_PASSWORD";

Adafruit_NeoPixel pixels(NUMPIXELS, RGB_IO, NEO_GRB + NEO_KHZ800); //why is it a WS2812B LED?

class LGFX : public lgfx::LGFX_Device {
  lgfx::Panel_ST7789 _panel;
  lgfx::Bus_SPI _bus;
public:
  LGFX() {
    auto bcfg = _bus.config();
    bcfg.spi_host = SPI2_HOST;
    bcfg.spi_mode = 0;
    bcfg.freq_write = 40000000;
    bcfg.spi_3wire = true;
    bcfg.use_lock = true;
    bcfg.dma_channel = SPI_DMA_CH_AUTO;
    bcfg.pin_sclk = 7;
    bcfg.pin_mosi = 6;
    bcfg.pin_miso = -1;
    bcfg.pin_dc   = 15;
    _bus.config(bcfg);
    _panel.setBus(&_bus);

    auto pcfg = _panel.config();
    pcfg.pin_cs   = 14;
    pcfg.pin_rst  = 21;
    pcfg.pin_busy = -1;
    pcfg.panel_width  = 172;
    pcfg.panel_height = 320;
    pcfg.offset_x = 34;
    pcfg.offset_y = 0;
    pcfg.invert = true;
    pcfg.rgb_order = false;
    pcfg.bus_shared = true;
    _panel.config(pcfg);

    setPanel(&_panel);
  }
};

LGFX display;

void setup() {
  Serial.begin(115200);
  pinMode(LCD_BL, OUTPUT);
  analogWrite(LCD_BL, 128);

  display.init();
  display.setRotation(3);
  display.fillScreen(TFT_BLUE);
  display.setTextColor(TFT_WHITE);
  display.setFont(&fonts::Font2);
  display.setCursor(10, 40);
  display.println("ESP32-C6 Test");

  WiFi.begin(ssid, password);
  display.println("Connecting...");
  while (WiFi.status() != WL_CONNECTED) {
    delay(250);
  }

  display.println("WiFi connected!");
  display.println(WiFi.localIP());

  pixels.begin();
  pixels.setPixelColor(0, pixels.Color(0, 255, 0));
  pixels.setBrightness(255);
  pixels.show();
}

void loop() {
  delay(1000);
}
