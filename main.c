#include "header.h"
#include <LPC17xx.h>

/* ROAD1 */
#define R1_RED   (1<<19)
#define R1_ORG   (1<<20)
#define R1_GRN   (1<<21)

/* ROAD2 */
#define R2_RED   (1<<22)
#define R2_ORG   (1<<23)
#define R2_GRN   (1<<24)

/* ROAD3 */
#define R3_RED   (1<<25)
#define R3_GRN   (1<<26)

/* BUZZER */
#define BUZZER   (1<<27)

/* IR Sensors */
#define IR_R1    (1<<0)    // P0.0
#define IR_R2    (1<<1)    // P0.1
#define IR_R3    (1<<2)    // P0.2


#define ALL_LED (R1_RED|R1_ORG|R1_GRN|R2_RED|R2_ORG|R2_GRN|R3_RED|R3_GRN)

void delay_sec(unsigned int sec)
{
    unsigned int i,j;

    for(i=0;i<sec;i++)
        for(j=0;j<900000;j++);
}

void buzzer_on(void)
{
    LPC_GPIO1->FIOSET = BUZZER;
}

void buzzer_off(void)
{
    LPC_GPIO1->FIOCLR = BUZZER;
}

void green_beep(void)
{
    buzzer_on();
    delay(600);
    buzzer_off();
    delay(400);
}

void orange_beep(void)
{
    buzzer_on();
    delay(300);

    buzzer_off();
    delay(300);

    buzzer_on();
    delay(300);

    buzzer_off();
}

void show_count(char *msg,int n)
{
    lcd_cmd(0x01);

    lcd_string(msg);

    lcd_cmd(0xC0);

    lcd_string("TIME:");

    lcd_data(n+'0');
}

/* ROAD1 GREEN */
void road1_green(void)
{
    int i;
    int time;

    if(!(LPC_GPIO0->FIOPIN & IR_R1))
        time = 7;
    else
        time = 3;

    LPC_GPIO1->FIOCLR = ALL_LED;
    LPC_GPIO1->FIOSET = R1_GRN | R2_RED | R3_RED;

    for(i=time;i>=1;i--)
    {
        show_count("ROAD1 GREEN",i);

        if(i<=2)
            green_beep();
        else
            delay_sec(1);
    }
}

/* ROAD2 ORANGE */
void road2_orange(void)
{
    int i;

    LPC_GPIO1->FIOCLR = ALL_LED;
    LPC_GPIO1->FIOSET = R2_ORG | R1_RED | R3_RED;

    for(i=2;i>=1;i--)
    {
        show_count("ROAD2 ORANGE",i);

        if(i==1)
            orange_beep();
        else
            delay_sec(1);
    }
}

/* ROAD2 GREEN */
void road2_green(void)
{
    int i;
    int time;

    if(!(LPC_GPIO0->FIOPIN & IR_R2))
        time = 7;
    else
        time = 3;

    LPC_GPIO1->FIOCLR = ALL_LED;
    LPC_GPIO1->FIOSET = R2_GRN | R1_RED | R3_RED;

    for(i=time;i>=1;i--)
    {
        show_count("ROAD2 GREEN",i);

        if(i<=2)
            green_beep();
        else
            delay_sec(1);
    }
}

/* ROAD3 ORANGE */
void road3_orange(void)
{
    int i;

    LPC_GPIO1->FIOCLR = ALL_LED;
    LPC_GPIO1->FIOSET = R1_RED | R2_RED | R3_RED;

    for(i=2;i>=1;i--)
    {
        show_count("ROAD3 ORANGE",i);

        if(i==1)
            orange_beep();
        else
            delay_sec(1);
    }
}

/* ROAD3 GREEN */
void road3_green(void)
{
    int i;
    int time;

    if(!(LPC_GPIO0->FIOPIN & IR_R3))
        time = 7;
    else
        time = 3;

    LPC_GPIO1->FIOCLR = ALL_LED;
    LPC_GPIO1->FIOSET = R3_GRN | R2_RED | R1_RED;

    for(i=time;i>=1;i--)
    {
        show_count("ROAD3 GREEN",i);

        if(i<=2)
            green_beep();
        else
            delay_sec(1);
    }
}

/* ROAD1 ORANGE */
void road1_orange(void)
{
    int i;

    LPC_GPIO1->FIOCLR = ALL_LED;
    LPC_GPIO1->FIOSET = R1_ORG | R2_RED | R3_RED;

    for(i=2;i>=1;i--)
    {
        show_count("ROAD1 ORANGE",i);

        if(i==1)
            orange_beep();
        else
            delay_sec(1);
    }
}

int main(void)
{
    LPC_GPIO1->FIODIR |= ALL_LED | BUZZER;

    LPC_GPIO0->FIODIR &= ~(IR_R1 | IR_R2 | IR_R3);

    lcd_init();

    lcd_cmd(0x01);
    lcd_string("SMART TRAFFIC");
    lcd_cmd(0xC0);
    lcd_string("ROAD SYSTEM");
    delay_sec(2);

    while(1)
    {
        road1_green();
        road2_orange();

        road2_green();
        road3_orange();

        road3_green();
        road1_orange();
    }
}