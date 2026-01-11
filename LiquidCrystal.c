/*
 * LiquidCrystal.c
 *
 *  Created on: Jan 10, 2026
 *      Author: alxgfh
 */

#include "LiquidCrystal.h"
#include "main.h"
#include <string.h>

static inline void lcd_cmd(LiquidCrystal* LCD, uint8_t value);
static void lcd_send(LiquidCrystal* LCD, uint8_t value, uint8_t mode);
static inline HAL_StatusTypeDef lcd_write(LiquidCrystal* LCD, uint8_t value);
static void write4bits(LiquidCrystal* LCD, uint8_t value);
static void write8bits(LiquidCrystal* LCD, uint8_t value);
static void pulseEnable(LiquidCrystal* LCD);

// Remove the static declarations - they should be in the header
uint8_t _displayfunction;
uint8_t _displaycontrol;
uint8_t _displaymode;
uint8_t _initialized;
uint8_t _numlines;
uint8_t _row_offsets[4];

HAL_StatusTypeDef LCD_init_4bit(LiquidCrystal* LCD, uint8_t cols, uint8_t lines, uint8_t dotsize)
{
    // Initialize display function
    _displayfunction = LCD_4BITMODE | LCD_1LINE | LCD_5x8DOTS;
    _numlines = lines;

    if (lines > 1) {
        _displayfunction |= LCD_2LINE;
    }

    // Set row offsets
    LCD_setRowOffsets(LCD, 0x00, 0x40, 0x00 + cols, 0x40 + cols);

    // For some 1-line displays you can select a 10 pixel high font
    if ((dotsize != LCD_5x8DOTS) && (lines == 1)) {
        _displayfunction |= LCD_5x10DOTS;
    }

    // Initialize GPIO pins
    // Note: GPIO should be initialized in main.c before calling this function

    // Wait for LCD to power up
    HAL_Delay(50);

    // Put RS and Enable low
    HAL_GPIO_WritePin(LCD->rs.GPIOx, LCD->rs.GPIO_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(LCD->enable.GPIOx, LCD->enable.GPIO_Pin, GPIO_PIN_RESET);

    if (LCD->rw.GPIOx != NULL) {
        HAL_GPIO_WritePin(LCD->rw.GPIOx, LCD->rw.GPIO_Pin, GPIO_PIN_RESET);
    }

    // Initialize 4-bit mode (specific sequence)
    write4bits(LCD, 0x03);
    HAL_Delay(5);

    write4bits(LCD, 0x03);
    HAL_Delay(5);

    write4bits(LCD, 0x03);
    HAL_Delay(1);

    write4bits(LCD, 0x02);

    // Set function: # lines, font size, etc.
    lcd_cmd(LCD, LCD_FUNCTIONSET | _displayfunction);
    HAL_Delay(5);

    // Turn display on with no cursor or blinking
    _displaycontrol = LCD_DISPLAYON | LCD_CURSOROFF | LCD_BLINKOFF;
    lcd_cmd(LCD, LCD_DISPLAYCONTROL | _displaycontrol);

    // Clear display
    LCD_clear(LCD);

    // Set entry mode
    _displaymode = LCD_ENTRYLEFT | LCD_ENTRYSHIFTDECREMENT;
    lcd_cmd(LCD, LCD_ENTRYMODESET | _displaymode);

    _initialized = 1;

    return HAL_OK;
}

HAL_StatusTypeDef LCD_init_8bit(LiquidCrystal* LCD, uint8_t cols, uint8_t lines, uint8_t dotsize)
{
    // Initialize display function
    _displayfunction = LCD_8BITMODE | LCD_1LINE | LCD_5x8DOTS;
    _numlines = lines;

    if (lines > 1) {
        _displayfunction |= LCD_2LINE;
    }

    // Set row offsets
    LCD_setRowOffsets(LCD, 0x00, 0x40, 0x00 + cols, 0x40 + cols);

    // For some 1-line displays you can select a 10 pixel high font
    if ((dotsize != LCD_5x10DOTS) && (lines == 1)) {
        _displayfunction |= LCD_5x10DOTS;
    }

    // Initialize GPIO pins
    // Note: GPIO should be initialized in main.c before calling this function

    // Wait for LCD to power up
    HAL_Delay(50);

    // Put RS and Enable low
    HAL_GPIO_WritePin(LCD->rs.GPIOx, LCD->rs.GPIO_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(LCD->enable.GPIOx, LCD->enable.GPIO_Pin, GPIO_PIN_RESET);

    if (LCD->rw.GPIOx != NULL) {
        HAL_GPIO_WritePin(LCD->rw.GPIOx, LCD->rw.GPIO_Pin, GPIO_PIN_RESET);
    }

    // Initialize 8-bit mode
    lcd_cmd(LCD, LCD_FUNCTIONSET | _displayfunction);
    HAL_Delay(5);

    lcd_cmd(LCD, LCD_FUNCTIONSET | _displayfunction);
    HAL_Delay(1);

    lcd_cmd(LCD, LCD_FUNCTIONSET | _displayfunction);

    // Set function: # lines, font size, etc.
    lcd_cmd(LCD, LCD_FUNCTIONSET | _displayfunction);

    // Turn display on with no cursor or blinking
    _displaycontrol = LCD_DISPLAYON | LCD_CURSOROFF | LCD_BLINKOFF;
    lcd_cmd(LCD, LCD_DISPLAYCONTROL | _displaycontrol);

    // Clear display
    LCD_clear(LCD);

    // Set entry mode
    _displaymode = LCD_ENTRYLEFT | LCD_ENTRYSHIFTDECREMENT;
    lcd_cmd(LCD, LCD_ENTRYMODESET | _displaymode);

    _initialized = 1;

    return HAL_OK;
}

HAL_StatusTypeDef LCD_clear(LiquidCrystal* LCD)
{
    lcd_cmd(LCD, LCD_CLEARDISPLAY);
    HAL_Delay(2);  // This command takes a long time
    return HAL_OK;
}

HAL_StatusTypeDef LCD_home(LiquidCrystal* LCD)
{
    lcd_cmd(LCD, LCD_RETURNHOME);
    HAL_Delay(2);  // This command takes a long time
    return HAL_OK;
}

HAL_StatusTypeDef LCD_noDisplay(LiquidCrystal* LCD)
{
    _displaycontrol &= ~LCD_DISPLAYON;
    lcd_cmd(LCD, LCD_DISPLAYCONTROL | _displaycontrol);
    return HAL_OK;
}

HAL_StatusTypeDef LCD_display(LiquidCrystal* LCD)
{
    _displaycontrol |= LCD_DISPLAYON;
    lcd_cmd(LCD, LCD_DISPLAYCONTROL | _displaycontrol);
    return HAL_OK;
}

HAL_StatusTypeDef LCD_noBlink(LiquidCrystal* LCD)
{
    _displaycontrol &= ~LCD_BLINKON;
    lcd_cmd(LCD, LCD_DISPLAYCONTROL | _displaycontrol);
    return HAL_OK;
}

HAL_StatusTypeDef LCD_blink(LiquidCrystal* LCD)
{
    _displaycontrol |= LCD_BLINKON;
    lcd_cmd(LCD, LCD_DISPLAYCONTROL | _displaycontrol);
    return HAL_OK;
}

HAL_StatusTypeDef LCD_noCursor(LiquidCrystal* LCD)
{
    _displaycontrol &= ~LCD_CURSORON;
    lcd_cmd(LCD, LCD_DISPLAYCONTROL | _displaycontrol);
    return HAL_OK;
}

HAL_StatusTypeDef LCD_cursor(LiquidCrystal* LCD)
{
    _displaycontrol |= LCD_CURSORON;
    lcd_cmd(LCD, LCD_DISPLAYCONTROL | _displaycontrol);
    return HAL_OK;
}

HAL_StatusTypeDef LCD_scrollDisplayLeft(LiquidCrystal* LCD)
{
    lcd_cmd(LCD, LCD_CURSORSHIFT | LCD_DISPLAYMOVE | LCD_MOVELEFT);
    return HAL_OK;
}

HAL_StatusTypeDef LCD_scrollDisplayRight(LiquidCrystal* LCD)
{
    lcd_cmd(LCD, LCD_CURSORSHIFT | LCD_DISPLAYMOVE | LCD_MOVERIGHT);
    return HAL_OK;
}

HAL_StatusTypeDef LCD_leftToRight(LiquidCrystal* LCD)
{
    _displaymode |= LCD_ENTRYLEFT;
    lcd_cmd(LCD, LCD_ENTRYMODESET | _displaymode);
    return HAL_OK;
}

HAL_StatusTypeDef LCD_rightToLeft(LiquidCrystal* LCD)
{
    _displaymode &= ~LCD_ENTRYLEFT;
    lcd_cmd(LCD, LCD_ENTRYMODESET | _displaymode);
    return HAL_OK;
}

HAL_StatusTypeDef LCD_autoScroll(LiquidCrystal* LCD)
{
    _displaymode |= LCD_ENTRYSHIFTINCREMENT;
    lcd_cmd(LCD, LCD_ENTRYMODESET | _displaymode);
    return HAL_OK;
}

HAL_StatusTypeDef LCD_noAutoScroll(LiquidCrystal* LCD)
{
    _displaymode &= ~LCD_ENTRYSHIFTINCREMENT;
    lcd_cmd(LCD, LCD_ENTRYMODESET | _displaymode);
    return HAL_OK;
}

HAL_StatusTypeDef LCD_setRowOffsets(LiquidCrystal* LCD, int row1, int row2, int row3, int row4)
{
    _row_offsets[0] = row1;
    _row_offsets[1] = row2;
    _row_offsets[2] = row3;
    _row_offsets[3] = row4;
    return HAL_OK;
}

HAL_StatusTypeDef LCD_createChar(LiquidCrystal* LCD, uint8_t location, uint8_t charmap[])
{
    location &= 0x07; // Only 8 locations (0-7)
    lcd_cmd(LCD, LCD_SETCGRAMADDR | (location << 3));

    for (int i = 0; i < 8; i++) {
        lcd_write(LCD, charmap[i]);
    }

    return HAL_OK;
}

HAL_StatusTypeDef LCD_setCursor(LiquidCrystal* LCD, uint8_t row, uint8_t col)
{
    const size_t max_lines = sizeof(_row_offsets) / sizeof(*_row_offsets);

    if (row >= max_lines) {
        row = max_lines - 1;
    }

    if (row >= _numlines) {
        row = _numlines - 1;
    }

    lcd_cmd(LCD, LCD_SETDDRAMADDR | (col + _row_offsets[row]));

    return HAL_OK;
}

// Additional helper function to print strings
HAL_StatusTypeDef LCD_print(LiquidCrystal* LCD, const char* str)
{
    while (*str) {
        lcd_write(LCD, *str++);
    }
    return HAL_OK;
}

// Helper function to print numbers
HAL_StatusTypeDef LCD_printInt(LiquidCrystal* LCD, int num)
{
    char buffer[12];
    sprintf(buffer, "%d", num);
    return LCD_print(LCD, buffer);
}

// Helper function to print float
HAL_StatusTypeDef LCD_printFloat(LiquidCrystal* LCD, float num, int decimalPlaces)
{
    char buffer[20];
    sprintf(buffer, "%.*f", decimalPlaces, num);
    return LCD_print(LCD, buffer);
}

static inline void lcd_cmd(LiquidCrystal* LCD, uint8_t value)
{
    lcd_send(LCD, value, 0);
}

static inline HAL_StatusTypeDef lcd_write(LiquidCrystal* LCD, uint8_t value)
{
    lcd_send(LCD, value, 1);
    return HAL_OK;
}

static void lcd_send(LiquidCrystal* LCD, uint8_t value, uint8_t mode)
{
    HAL_GPIO_WritePin(LCD->rs.GPIOx, LCD->rs.GPIO_Pin, mode ? GPIO_PIN_SET : GPIO_PIN_RESET);

    if(LCD->rw.GPIOx != NULL){
        HAL_GPIO_WritePin(LCD->rw.GPIOx, LCD->rw.GPIO_Pin, GPIO_PIN_RESET);
    }

    if(_displayfunction & LCD_8BITMODE) {
        write8bits(LCD, value);
    } else {
        write4bits(LCD, value >> 4);
        write4bits(LCD, value & 0x0F);
    }
}

static void write4bits(LiquidCrystal* LCD, uint8_t value)
{
    // Set data pins
    HAL_GPIO_WritePin(LCD->d4.GPIOx, LCD->d4.GPIO_Pin, (value & 0x01) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(LCD->d5.GPIOx, LCD->d5.GPIO_Pin, (value & 0x02) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(LCD->d6.GPIOx, LCD->d6.GPIO_Pin, (value & 0x04) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(LCD->d7.GPIOx, LCD->d7.GPIO_Pin, (value & 0x08) ? GPIO_PIN_SET : GPIO_PIN_RESET);

    pulseEnable(LCD);
}

static void write8bits(LiquidCrystal* LCD, uint8_t value)
{
    // Set data pins for 8-bit mode
    HAL_GPIO_WritePin(LCD->d0.GPIOx, LCD->d0.GPIO_Pin, (value & 0x01) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(LCD->d1.GPIOx, LCD->d1.GPIO_Pin, (value & 0x02) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(LCD->d2.GPIOx, LCD->d2.GPIO_Pin, (value & 0x04) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(LCD->d3.GPIOx, LCD->d3.GPIO_Pin, (value & 0x08) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(LCD->d4.GPIOx, LCD->d4.GPIO_Pin, (value & 0x10) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(LCD->d5.GPIOx, LCD->d5.GPIO_Pin, (value & 0x20) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(LCD->d6.GPIOx, LCD->d6.GPIO_Pin, (value & 0x40) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(LCD->d7.GPIOx, LCD->d7.GPIO_Pin, (value & 0x80) ? GPIO_PIN_SET : GPIO_PIN_RESET);

    pulseEnable(LCD);
}

static void pulseEnable(LiquidCrystal* LCD)
{
    HAL_GPIO_WritePin(LCD->enable.GPIOx, LCD->enable.GPIO_Pin, GPIO_PIN_RESET);
    HAL_Delay(1);
    HAL_GPIO_WritePin(LCD->enable.GPIOx, LCD->enable.GPIO_Pin, GPIO_PIN_SET);
    HAL_Delay(1);
    HAL_GPIO_WritePin(LCD->enable.GPIOx, LCD->enable.GPIO_Pin, GPIO_PIN_RESET);
    HAL_Delay(1);
}
