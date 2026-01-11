/*
 * LiquidCrystal.h
 *
 *      Author: alxgfh
 */

#ifndef INC_LIQUIDCRYSTAL_H_
#define INC_LIQUIDCRYSTAL_H_

#include "stdbool.h"
#include "stdint.h"
#include "main.h"

// commands
#define LCD_CLEARDISPLAY 0x01
#define LCD_RETURNHOME 0x02
#define LCD_ENTRYMODESET 0x04
#define LCD_DISPLAYCONTROL 0x08
#define LCD_CURSORSHIFT 0x10
#define LCD_FUNCTIONSET 0x20
#define LCD_SETCGRAMADDR 0x40
#define LCD_SETDDRAMADDR 0x80

// flags for display entry mode
#define LCD_ENTRYRIGHT 0x00
#define LCD_ENTRYLEFT 0x02
#define LCD_ENTRYSHIFTINCREMENT 0x01
#define LCD_ENTRYSHIFTDECREMENT 0x00

// flags for display on/off control
#define LCD_DISPLAYON 0x04
#define LCD_DISPLAYOFF 0x00
#define LCD_CURSORON 0x02
#define LCD_CURSOROFF 0x00
#define LCD_BLINKON 0x01
#define LCD_BLINKOFF 0x00

// flags for display/cursor shift
#define LCD_DISPLAYMOVE 0x08
#define LCD_CURSORMOVE 0x00
#define LCD_MOVERIGHT 0x04
#define LCD_MOVELEFT 0x00

// flags for function set
#define LCD_8BITMODE 0x10
#define LCD_4BITMODE 0x00
#define LCD_2LINE 0x08
#define LCD_1LINE 0x00
#define LCD_5x10DOTS 0x04
#define LCD_5x8DOTS 0x00

extern uint8_t _displayfunction;
extern uint8_t _displaycontrol;
extern uint8_t _displaymode;
extern uint8_t _initialized;
extern uint8_t _numlines;
extern uint8_t _row_offsets[4];

typedef struct {
    GPIO_TypeDef* GPIOx;
    uint16_t GPIO_Pin;
} lcd_pins;

typedef struct {
    lcd_pins rs;
    lcd_pins rw;
    lcd_pins enable;
    lcd_pins d0;
    lcd_pins d1;
    lcd_pins d2;
    lcd_pins d3;
    lcd_pins d4;
    lcd_pins d5;
    lcd_pins d6;
    lcd_pins d7;
} LiquidCrystal;

// Core functions
HAL_StatusTypeDef LCD_init_4bit(LiquidCrystal* LCD, uint8_t cols, uint8_t lines, uint8_t dotsize);
HAL_StatusTypeDef LCD_init_8bit(LiquidCrystal* LCD, uint8_t cols, uint8_t lines, uint8_t dotsize);

// Basic commands
HAL_StatusTypeDef LCD_clear(LiquidCrystal* LCD);
HAL_StatusTypeDef LCD_home(LiquidCrystal* LCD);
HAL_StatusTypeDef LCD_setCursor(LiquidCrystal* LCD, uint8_t row, uint8_t col);

// Display control
HAL_StatusTypeDef LCD_noDisplay(LiquidCrystal* LCD);
HAL_StatusTypeDef LCD_display(LiquidCrystal* LCD);
HAL_StatusTypeDef LCD_noBlink(LiquidCrystal* LCD);
HAL_StatusTypeDef LCD_blink(LiquidCrystal* LCD);
HAL_StatusTypeDef LCD_noCursor(LiquidCrystal* LCD);
HAL_StatusTypeDef LCD_cursor(LiquidCrystal* LCD);

// Text direction
HAL_StatusTypeDef LCD_leftToRight(LiquidCrystal* LCD);
HAL_StatusTypeDef LCD_rightToLeft(LiquidCrystal* LCD);

// Scrolling
HAL_StatusTypeDef LCD_scrollDisplayLeft(LiquidCrystal* LCD);
HAL_StatusTypeDef LCD_scrollDisplayRight(LiquidCrystal* LCD);

// Autoscroll
HAL_StatusTypeDef LCD_autoScroll(LiquidCrystal* LCD);
HAL_StatusTypeDef LCD_noAutoScroll(LiquidCrystal* LCD);

// Custom characters
HAL_StatusTypeDef LCD_createChar(LiquidCrystal* LCD, uint8_t location, uint8_t charmap[]);

// Internal configuration
HAL_StatusTypeDef LCD_setRowOffsets(LiquidCrystal* LCD, int row1, int row2, int row3, int row4);

// Printing functions
HAL_StatusTypeDef LCD_print(LiquidCrystal* LCD, const char* str);
HAL_StatusTypeDef LCD_printInt(LiquidCrystal* LCD, int num);

#endif /* INC_LIQUIDCRYSTAL_H_ */
