#pragma once

#include <ESP32-HUB75-MatrixPanel-I2S-DMA.h>
#include "Arduino.h"


namespace matrix
{
    uint16_t rgb(uint8_t r, uint8_t g, uint8_t b);

    struct rgb_t
    {
        uint8_t r;
        uint8_t g;
        uint8_t b;

        // convert to 16-bit integer
        operator uint16_t() const {
            return rgb(r, g, b);
        };

        explicit operator uint16_t*() const { return nullptr; };
    };

    uint16_t rgb(rgb_t color);


    class Matrix
    {
        private:
            HUB75_I2S_CFG config;
            HUB75_I2S_CFG::i2s_pins pins;

        public:
            MatrixPanel_I2S_DMA *display = nullptr;
            Matrix();

            void setup();

            void clear();
            void clear(rgb_t color);

            void fillAntiAliaseRect(double x, double y, double width, double height, rgb_t color);
            void fillRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color);
            void drawPixel(int16_t x, int16_t y, uint16_t color);
    };
}
