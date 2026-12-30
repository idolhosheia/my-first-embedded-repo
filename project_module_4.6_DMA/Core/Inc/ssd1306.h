#ifndef INC_SSD1306_H_
#define INC_SSD1306_H_

#include "main.h"
#include "ssd1306_fonts.h"

// Налаштування дисплея
#define SSD1306_I2C_ADDR        (0x3C << 1) // Стандартна адреса OLED 0x3C
#define SSD1306_WIDTH           128         // Ширина екрана в пікселях
#define SSD1306_HEIGHT          64          // Висота екрана в пікселях

// Кольори пікселів
typedef enum {
    Black = 0x00, // Вимкнений піксель (чорний)
    White = 0x01  // Увімкнений піксель (білий/синій)
} SSD1306_COLOR;

// Прототипи функцій керування дисплеєм
void ssd1306_Init(void);
void ssd1306_Fill(SSD1306_COLOR color);
void ssd1306_UpdateScreen(void);
void ssd1306_DrawPixel(uint8_t x, uint8_t y, SSD1306_COLOR color);
char ssd1306_WriteChar(char ch, FontDef Font, SSD1306_COLOR color);
char ssd1306_WriteString(char* str, FontDef Font, SSD1306_COLOR color);
void ssd1306_SetCursor(uint8_t x, uint8_t y);

#endif /* INC_SSD1306_H_ */
