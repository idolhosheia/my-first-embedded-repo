#ifndef INC_SSD1306_FONTS_H_
#define INC_SSD1306_FONTS_H_

#include <stdint.h>

typedef struct {
    const uint8_t width;    // Ширина символу в пікселях
    const uint8_t height;   // Висота символу в пікселях
    const uint16_t *data;   // Вказівник на масив пікселів
} FontDef;

extern FontDef Font_7x10;

#endif /* INC_SSD1306_FONTS_H_ */
