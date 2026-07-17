#ifndef __ILI9488_H
#define __ILI9488_H

#ifdef __cplusplus
extern "C" {
#endif

#include "stm32f2xx_hal.h"

// FSMC Configuration for TFT
// Bank 1 NORSRAM 1 (NE1) -> 0x60000000
// A23 is used for RS (Data/Command). HADDR[24] corresponds to FSMC_A23.
// Wait, 1 << 24 is 0x1000000. Wait, actually 0x01000000. No wait.
// Let's define it cleanly:
#define TFT_LCD_BASE        ((uint32_t)(0x60000000))
#define TFT_LCD_REG         *(__IO uint16_t *)(TFT_LCD_BASE)
#define TFT_LCD_RAM         *(__IO uint16_t *)(TFT_LCD_BASE + (1 << 24))

// Basic Colors
#define TFT_WHITE           0xFFFF
#define TFT_BLACK           0x0000
#define TFT_BLUE            0x001F
#define TFT_RED             0xF800
#define TFT_MAGENTA         0xF81F
#define TFT_GREEN           0x07E0
#define TFT_CYAN            0x07FF
#define TFT_YELLOW          0xFFE0

#define TFT_ORANGE          0xFD20
#define TFT_DARKGREY        0x4208
#define TFT_LIGHTGREY       0xBDF7

void ILI9488_Init(void);
void ILI9488_WriteReg(uint16_t reg);
void ILI9488_WriteData(uint16_t data);
void ILI9488_FillScreen(uint16_t color);
void ILI9488_SetWindow(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1);
void ILI9488_DrawPixel(uint16_t x, uint16_t y, uint16_t color);
void ILI9488_DrawChar(uint16_t x, uint16_t y, char c, uint16_t color, uint16_t bg);
void ILI9488_DrawString(uint16_t x, uint16_t y, const char *str, uint16_t color, uint16_t bg);

// New primitives for Dashboard
void ILI9488_DrawRect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color);
void ILI9488_FillRect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color);
void ILI9488_DrawLine(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1, uint16_t color);
void ILI9488_DrawScaledChar(uint16_t x, uint16_t y, char c, uint16_t color, uint16_t bg, uint8_t scale);
void ILI9488_DrawScaledString(uint16_t x, uint16_t y, const char *str, uint16_t color, uint16_t bg, uint8_t scale);

#ifdef __cplusplus
}
#endif

#endif /* __ILI9488_H */