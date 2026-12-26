#include <ESP32-HUB75-MatrixPanel-I2S-DMA.h>
#include "panel_config.h"

HUB75_I2S_CFG::i2s_pins pins = {
    R1_PIN, G1_PIN, B1_PIN,
    R2_PIN, G2_PIN, B2_PIN,
    A_PIN, B_PIN, C_PIN, D_PIN, E_PIN,
    LAT_PIN, OE_PIN, CLK_PIN
};

HUB75_I2S_CFG config(
    PANEL_WIDTH,
    PANEL_HEIGHT,
    PANEL_CHAIN,
    pins
);

MatrixPanel_I2S_DMA *display = nullptr;

void setup() {
    HUB75_I2S_CFG config(64, 32, 1, pins);

config.driver = HUB75_I2S_CFG::FM6124;
config.clkphase = true;
config.i2sspeed = HUB75_I2S_CFG::HZ_10M;
config.latch_blanking = 2;

display = new MatrixPanel_I2S_DMA(config);
display->begin();
display->setBrightness8(80);
display->clearScreen();

display->drawPixel(0, 0, display->color565(255, 0, 0));
display->drawPixel(10, 10, display->color565(0, 255, 0));
display->drawPixel(20, 20, display->color565(0, 0, 255));
}

void loop() {}