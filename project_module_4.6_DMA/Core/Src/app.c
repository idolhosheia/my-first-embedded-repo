#include "app.h"
#include <stdio.h>
#include "ssd1306.h"
#include "ssd1306_fonts.h"

// Отримуємо доступ до структури шини I2C1, яка оголошена в main.c
extern I2C_HandleTypeDef hi2c1;

// Змінні для зберігання результатів сканування шини
static uint8_t found_addresses[128];
static uint8_t devices_count = 0;

// Буфер для форматування рядків перед виведенням на екран
static char display_buf[32];

// Допоміжна функція сканування всіх пристроїв на шині I2C
static void I2C_ScanBus(void)
{
    devices_count = 0; // Скидаємо лічильник перед скануванням

    // Перебираємо стандартні 7-бітні адреси від 1 до 127
    for (uint8_t i = 1; i < 128; i++)
    {
        // Зсуваємо адресу на 1 біт вліво, як того вимагає бібліотека HAL
        if (HAL_I2C_IsDeviceReady(&hi2c1, (uint16_t)(i << 1), 2, 10) == HAL_OK)
        {
            found_addresses[devices_count] = i;
            devices_count++;
        }
    }
}

// Допоміжна функція для виведення результатів сканування на OLED дисплей
static void Display_ShowScanResults(void)
{
    ssd1306_Fill(Black); // Очищаємо буфер екрана

    // Виводимо заголовок
    ssd1306_SetCursor(0, 0);
    ssd1306_WriteString("STM32 + BME280", Font_7x10, White);

    // Виводимо загальну кількість знайдених пристроїв
    snprintf(display_buf, sizeof(display_buf), "Devices: %d", devices_count);
    ssd1306_SetCursor(0, 15);
    ssd1306_WriteString(display_buf, Font_7x10, White);

    // Виводимо перші дві знайдені адреси (наприклад, дисплей 0x3C та датчик 0x76)
    if (devices_count > 0)
    {
        snprintf(display_buf, sizeof(display_buf), "Addr[0]: 0x%02X", found_addresses[0]);
        ssd1306_SetCursor(0, 28);
        ssd1306_WriteString(display_buf, Font_7x10, White);
    }

    if (devices_count > 1)
    {
        snprintf(display_buf, sizeof(display_buf), "Addr[1]: 0x%02X", found_addresses[1]);
        ssd1306_SetCursor(0, 40);
        ssd1306_WriteString(display_buf, Font_7x10, White);
    }

    ssd1306_UpdateScreen(); // Передаємо сформований кадр на дисплей
}

// Функція початкового налаштування (викликається один раз при старті)
void setup(void)
{
    // Ініціалізуємо OLED дисплей SSD1306
    ssd1306_Init();

    // Скануємо шину I2C
    I2C_ScanBus();

    // Відображаємо знайдені пристрої на екрані
    Display_ShowScanResults();
}

// Головний робочий цикл програми (викликається безперервно)
void loop(void)
{
    static uint32_t counter = 0; // Лічильник секунд роботи системи

    // Формуємо рядок із часом роботи (Uptime)
    snprintf(display_buf, sizeof(display_buf), "Uptime: %lu s", counter++);

    // Виводимо рядок у нижній частині екрана (координата Y = 53)
    ssd1306_SetCursor(0, 53);
    ssd1306_WriteString(display_buf, Font_7x10, White);

    // Оновлюємо зображення на дисплеї
    ssd1306_UpdateScreen();

    HAL_Delay(1000); // Пауза 1 секунда
}