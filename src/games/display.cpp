#include <cmath>
#include "display.hpp"
#include "panel_config.h"


uint16_t matrix::rgb(uint8_t r, uint8_t g, uint8_t b)
{
    // rgb as int: 5 - 6 - 5
    return ((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3);
}

uint16_t matrix::rgb(rgb_t color)
{
    return color;
}

using namespace matrix;

Matrix::Matrix()
    : pins(
        R1_PIN, G1_PIN, B1_PIN,
        R2_PIN, G2_PIN, B2_PIN,
        A_PIN, B_PIN, C_PIN, D_PIN, E_PIN,
        LAT_PIN, OE_PIN, CLK_PIN
      ),
      config(
        PANEL_WIDTH,
        PANEL_HEIGHT,
        PANEL_CHAIN,
        pins
      )
{}


void Matrix::setup()
{
    HUB75_I2S_CFG config(
        64,
        32,
        1,
        pins
    );

    config.driver = HUB75_I2S_CFG::FM6124;

    display = new MatrixPanel_I2S_DMA(config);

    display->begin();
    display->clearScreen();

    display->setBrightness8(80);
}


void Matrix::clear()
{
    display->clearScreen();
}

void Matrix::clear(rgb_t color)
{
    display->fillScreen(display->color565(color.r, color.g, color.b));
}


void Matrix::fillRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color)
{
    display->fillRect(x, y, w, h, color);
}


void Matrix::fillAntiAliaseRect(double x, double y, double width, double height, rgb_t color)
{
    const double top_multiplier = 1 - (y - floor(y));
    const double bottom_multiplier = y - floor(y);
    const double left_multiplier = 1 - (x - floor(x));
    const double right_multiplier = x - floor(x);

    // draw base rectangle
    display->fillRect(x + 1, y + 1, width - 1, height - 1, color);

    // if over line, half-draw
    /// top
    display->fillRect(
        x + 1,
        y,
        width - 1,
        1,
        rgb(
            color.r * top_multiplier,
            color.g * top_multiplier,
            color.g * top_multiplier));

    /// bottom
    display->fillRect(
        x,
        y + height,
        width,
        1,
        rgb(
            color.r * bottom_multiplier,
            color.g * bottom_multiplier,
            color.g * bottom_multiplier));

    /// left
    display->fillRect(
        x,
        y + 1,
        1,
        height - 1,
        rgb(
            color.r * left_multiplier,
            color.g * left_multiplier,
            color.g * left_multiplier));

    /// right
    display->fillRect(
        x + width,
        y,
        1,
        height,
        rgb(
            color.r * right_multiplier,
            color.g * right_multiplier,
            color.g * right_multiplier));

    // upper left pixel
    display->drawPixel(
        x,
        y,
        rgb(
            color.r * min(left_multiplier, top_multiplier),
            color.g * min(left_multiplier, top_multiplier),
            color.g * min(left_multiplier, top_multiplier)));
}


void Matrix::drawPixel(int16_t x, int16_t y, uint16_t color)
{
    display->drawPixel(x, y, color);
}
