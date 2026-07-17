#include "ili9488.h"
#include "font.h"
#include "stm32f2xx_hal.h"

// Basic delay for init sequence
static void ILI9488_Delay(uint32_t ms)
{
    HAL_Delay(ms);
}

void ILI9488_WriteReg(uint16_t reg)
{
    TFT_LCD_REG = reg;
}

void ILI9488_WriteData(uint16_t data)
{
    TFT_LCD_RAM = data;
}

void ILI9488_Init(void)
{
    ILI9488_Delay(50); // wait for power stabilize

    // PGAMCTRL (Positive Gamma Control)
    ILI9488_WriteReg(0xE0);
    ILI9488_WriteData(0x00);
    ILI9488_WriteData(0x03);
    ILI9488_WriteData(0x09);
    ILI9488_WriteData(0x08);
    ILI9488_WriteData(0x16);
    ILI9488_WriteData(0x0A);
    ILI9488_WriteData(0x3F);
    ILI9488_WriteData(0x78);
    ILI9488_WriteData(0x4C);
    ILI9488_WriteData(0x09);
    ILI9488_WriteData(0x0A);
    ILI9488_WriteData(0x08);
    ILI9488_WriteData(0x16);
    ILI9488_WriteData(0x1A);
    ILI9488_WriteData(0x0F);

    // NGAMCTRL (Negative Gamma Control)
    ILI9488_WriteReg(0xE1);
    ILI9488_WriteData(0x00);
    ILI9488_WriteData(0x16);
    ILI9488_WriteData(0x19);
    ILI9488_WriteData(0x03);
    ILI9488_WriteData(0x0F);
    ILI9488_WriteData(0x05);
    ILI9488_WriteData(0x32);
    ILI9488_WriteData(0x45);
    ILI9488_WriteData(0x46);
    ILI9488_WriteData(0x04);
    ILI9488_WriteData(0x0E);
    ILI9488_WriteData(0x0D);
    ILI9488_WriteData(0x35);
    ILI9488_WriteData(0x37);
    ILI9488_WriteData(0x0F);

    // Power Control 1
    ILI9488_WriteReg(0xC0);
    ILI9488_WriteData(0x17);
    ILI9488_WriteData(0x15);

    // Power Control 2
    ILI9488_WriteReg(0xC1);
    ILI9488_WriteData(0x41);

    // VCOM Control
    ILI9488_WriteReg(0xC5);
    ILI9488_WriteData(0x00);
    ILI9488_WriteData(0x12);
    ILI9488_WriteData(0x80);

    // Memory Access Control (Orientation)
    ILI9488_WriteReg(0x36);
    ILI9488_WriteData(0x28); // BGR layout, Landscape maybe? 0x28 or 0xE8

    // Pixel Format Set
    ILI9488_WriteReg(0x3A);
    ILI9488_WriteData(0x55); // 16-bit/pixel

    // Interface Mode Control
    ILI9488_WriteReg(0xB0);
    ILI9488_WriteData(0x00);

    // Frame Rate Control
    ILI9488_WriteReg(0xB1);
    ILI9488_WriteData(0xA0);

    // Display Inversion Control
    ILI9488_WriteReg(0xB4);
    ILI9488_WriteData(0x02);

    // Display Function Control
    ILI9488_WriteReg(0xB6);
    ILI9488_WriteData(0x02);
    ILI9488_WriteData(0x02);
    ILI9488_WriteData(0x3B);

    // Entry Mode Set
    ILI9488_WriteReg(0xB7);
    ILI9488_WriteData(0xC6);

    // Adjust Control 3
    ILI9488_WriteReg(0xF7);
    ILI9488_WriteData(0xA9);
    ILI9488_WriteData(0x51);
    ILI9488_WriteData(0x2C);
    ILI9488_WriteData(0x82);

    // Sleep Out
    ILI9488_WriteReg(0x11);
    ILI9488_Delay(120);

    // Display ON
    ILI9488_WriteReg(0x29);
}

void ILI9488_SetWindow(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1)
{
    ILI9488_WriteReg(0x2A); // Column Address Set
    ILI9488_WriteData(x0 >> 8);
    ILI9488_WriteData(x0 & 0xFF);
    ILI9488_WriteData(x1 >> 8);
    ILI9488_WriteData(x1 & 0xFF);

    ILI9488_WriteReg(0x2B); // Page Address Set
    ILI9488_WriteData(y0 >> 8);
    ILI9488_WriteData(y0 & 0xFF);
    ILI9488_WriteData(y1 >> 8);
    ILI9488_WriteData(y1 & 0xFF);

    ILI9488_WriteReg(0x2C); // Memory Write
}

void ILI9488_DrawPixel(uint16_t x, uint16_t y, uint16_t color)
{
    ILI9488_SetWindow(x, y, x, y);
    ILI9488_WriteData(color);
}

void ILI9488_FillScreen(uint16_t color)
{
    uint32_t i;
    ILI9488_SetWindow(0, 0, 479, 319); // 480x320 resolution
    for(i = 0; i < 480 * 320; i++)
    {
        ILI9488_WriteData(color);
    }
}

void ILI9488_DrawChar(uint16_t x, uint16_t y, char c, uint16_t color, uint16_t bg)
{
    uint8_t i, j;
    uint8_t temp;
    if (c < 32 || c > 126) return;

    ILI9488_SetWindow(x, y, x + 7, y + 15);
    for (i = 0; i < 16; i++) {
        temp = font8x16[c - 32][i];
        for (j = 0; j < 8; j++) {
            if (temp & (0x80 >> j)) {
                ILI9488_WriteData(color);
            } else {
                ILI9488_WriteData(bg);
            }
        }
    }
}

void ILI9488_DrawString(uint16_t x, uint16_t y, const char *str, uint16_t color, uint16_t bg)
{
    while (*str) {
        ILI9488_DrawChar(x, y, *str, color, bg);
        x += 8;
        if (x > 480 - 8) {
            x = 0;
            y += 16;
        }
        str++;
    }
}

void ILI9488_FillRect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color)
{
    uint32_t i;
    if((x >= 480) || (y >= 320)) return;
    if((x + w - 1) >= 480) w = 480 - x;
    if((y + h - 1) >= 320) h = 320 - y;

    ILI9488_SetWindow(x, y, x + w - 1, y + h - 1);
    for(i = 0; i < w * h; i++)
    {
        ILI9488_WriteData(color);
    }
}

void ILI9488_DrawRect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color)
{
    ILI9488_FillRect(x, y, w, 1, color);
    ILI9488_FillRect(x, y + h - 1, w, 1, color);
    ILI9488_FillRect(x, y, 1, h, color);
    ILI9488_FillRect(x + w - 1, y, 1, h, color);
}

void ILI9488_DrawLine(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1, uint16_t color)
{
    int dx = (x1 > x0) ? (x1 - x0) : (x0 - x1);
    int dy = (y1 > y0) ? (y1 - y0) : (y0 - y1);
    int sx = (x0 < x1) ? 1 : -1;
    int sy = (y0 < y1) ? 1 : -1;
    int err = (dx > dy ? dx : -dy) / 2;
    int e2;

    for (;;) {
        ILI9488_DrawPixel(x0, y0, color);
        if (x0 == x1 && y0 == y1) break;
        e2 = err;
        if (e2 > -dx) { err -= dy; x0 += sx; }
        if (e2 <  dy) { err += dx; y0 += sy; }
    }
}

void ILI9488_DrawScaledChar(uint16_t x, uint16_t y, char c, uint16_t color, uint16_t bg, uint8_t scale)
{
    uint8_t i, j;
    uint8_t temp;
    if (c < 32 || c > 126) return;
    
    if(scale == 1) {
        ILI9488_DrawChar(x, y, c, color, bg);
        return;
    }

    for (i = 0; i < 16; i++) {
        temp = font8x16[c - 32][i];
        for (j = 0; j < 8; j++) {
            if (temp & (0x80 >> j)) {
                ILI9488_FillRect(x + j*scale, y + i*scale, scale, scale, color);
            } else if (bg != color) {
                ILI9488_FillRect(x + j*scale, y + i*scale, scale, scale, bg);
            }
        }
    }
}

void ILI9488_DrawScaledString(uint16_t x, uint16_t y, const char *str, uint16_t color, uint16_t bg, uint8_t scale)
{
    while (*str) {
        ILI9488_DrawScaledChar(x, y, *str, color, bg, scale);
        x += 8 * scale;
        if (x > 480 - (8*scale)) {
            x = 0;
            y += 16 * scale;
        }
        str++;
    }
}
