#include <LPC17xx.h>
#include "header.h"
#include <stdint.h>

#define RS   (1<<10)
#define EN   (1<<11)
#define DATA (0xFF<<15)

#define LCD LPC_GPIO0

void delay(uint16_t d)
{
    uint32_t i,j;

    for(i=0;i<d;i++)
    {
        for(j=0;j<3000;j++);
    }
}

static void lcd_enable(void)
{
    LCD->FIOSET = EN;
    delay(2);

    LCD->FIOCLR = EN;
    delay(2);
}

void lcd_cmd(uint8_t cmd)
{
    LCD->FIOCLR = DATA;
    LCD->FIOCLR = RS;

    LCD->FIOSET = ((uint32_t)cmd << 15);

    lcd_enable();
}

void lcd_data(uint8_t data)
{
    LCD->FIOCLR = DATA;
    LCD->FIOSET = RS;

    LCD->FIOSET = ((uint32_t)data << 15);

    lcd_enable();
}

void lcd_init(void)
{
    LCD->FIODIR |= RS | EN | DATA;

    delay(50);

    lcd_cmd(0x38);   // 8-bit, 2 line
    lcd_cmd(0x0C);   // Display ON
    lcd_cmd(0x06);   // Auto increment
    lcd_cmd(0x01);   // Clear display

    delay(10);
}

void lcd_string(char *s)
{
    while(*s)
    {
        lcd_data(*s++);
    }
}