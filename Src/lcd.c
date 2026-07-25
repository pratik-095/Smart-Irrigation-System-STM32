#include "lcd.h"


static void lcd_write_nibble(uint8_t nibble, uint8_t rs);
static void lcd_write_byte(uint8_t data, uint8_t rs);

static void lcd_write_nibble(uint8_t nibble, uint8_t rs)
{
    uint8_t data = 0;

    data |= (nibble & 0x0F) << 4;

    if(rs)
        data |= (1 << 0);

    data |= (1 << 3);

    i2c_start();
    i2c_send_address(LCD_ADDR);
    i2c_write(data | (1 << 2));
    for(volatile int i=0;i<500;i++);
    i2c_write(data);
    i2c_stop();
    for(volatile int i=0;i<1000;i++);
}

static void lcd_write_byte(uint8_t data, uint8_t rs)
{
    lcd_write_nibble(data >> 4, rs);
    lcd_write_nibble(data & 0x0F, rs);
}

void lcd_send_cmd(uint8_t cmd)
{
    lcd_write_byte(cmd,0);
}

void lcd_send_data(uint8_t data)
{
    lcd_write_byte(data,1);
}

void lcd_clear(void)
{
    lcd_send_cmd(0x01);

    for(volatile int i=0;i<50000;i++);
}

void lcd_set_cursor(uint8_t row, uint8_t col)
{
    uint8_t addr;

    if(row == 0)
        addr = 0x80 + col;
    else
        addr = 0xC0 + col;

    lcd_send_cmd(addr);
}

void lcd_print(char *str)
{
    while(*str)
    {
        lcd_send_data(*str++);
    }
}

void lcd_init(void)
{
    for(volatile int i=0;i<100000;i++);

    lcd_write_nibble(0x03,0);

    for(volatile int i=0;i<50000;i++);

    lcd_write_nibble(0x03,0);

    for(volatile int i=0;i<50000;i++);

    lcd_write_nibble(0x03,0);

    for(volatile int i=0;i<50000;i++);

    lcd_write_nibble(0x02,0);

    lcd_send_cmd(0x28);
    lcd_send_cmd(0x0C);
    lcd_send_cmd(0x06);
    lcd_send_cmd(0x01);

    for(volatile int i=0;i<50000;i++);
}
