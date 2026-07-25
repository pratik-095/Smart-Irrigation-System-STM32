#include "gpio.h"
#include "adc.h"
#include "exti.h"
#include "i2c.h"
#include "lcd.h"

#include <stdio.h>

volatile uint16_t value;
char buffer[20];

int main(void)
{
    gpio_init();
    adc_init();
    exti_init();
    i2c_init();
    lcd_init();

    lcd_clear();
    lcd_set_cursor(0,0);
    lcd_print("MODE:");

    while(1)
    {
        value = adc_read();
        value = value/40.95;
        sprintf(buffer,"%u",value);
        if(mode == 0)
        {
            write(GPIOC,13,0);
            lcd_set_cursor(0,6);

            lcd_print("MANUAL   ");
            lcd_set_cursor(1,0);
            lcd_print("PUMP IS OFF    ");
        }
        else if(mode == 1)
        {
            write(GPIOC,13,1);

            lcd_set_cursor(0,6);
            lcd_print("MANUAL   ");

            lcd_set_cursor(1,0);
            lcd_print("PUMP IS ON   ");
        }
        else if(mode == 2)
        {
            if(value < 80)
            {
                write(GPIOC,13,0);
                lcd_set_cursor(0,6);
                lcd_print("AUTO(OFF)   ");
            }
            else
            {
                write(GPIOC,13,1);
                lcd_set_cursor(0,6);
                lcd_print("AUTO(ON)  ");
            }
            lcd_set_cursor(1,0);
			lcd_print("MOISTURE: ");

			lcd_set_cursor(1,10);
			lcd_print(buffer);
			lcd_set_cursor(1,12);
			lcd_print("%");
        }
        else
        {
            mode = 0;
        }
        delay(100);
    }
}
