#ifndef _HEADER_H
#define _HEADER_H

#include <stdint.h>

void delay(uint16_t k);
void lcd_cmd(uint8_t com);
void lcd_data(uint8_t d);
void lcd_init(void);
void lcd_string(char *s);

#endif