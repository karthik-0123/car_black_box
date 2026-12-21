
#include "black_box.h"

/* 
 * DS1307 Slave address
 * D0  -  Write Mode
 * D1  -  Read Mode
 */

void init_ds1307(void) {
    unsigned char dummy;
    /* Stop the clock */
    dummy = read_ds1307(SEC_ADDR);
    write_ds1307(SEC_ADDR, dummy | 0x80);

    /* Configure 24-hour format: clear bit 6 */
    dummy = read_ds1307(HOUR_ADDR);
    dummy = dummy & 0x3F;
    write_ds1307(HOUR_ADDR, dummy);
    /* Configure control register */
    write_ds1307(CNTL_ADDR, 0x00);
    /* Start the clock */
    dummy = read_ds1307(SEC_ADDR);
    write_ds1307(SEC_ADDR, dummy & 0x7F);
}

void write_ds1307(unsigned char address, unsigned char data) {
    i2c_start();
    i2c_write(SLAVE_WRITE);
    i2c_write(address);
    i2c_write(data);
    i2c_stop();
}

unsigned char read_ds1307(unsigned char address) {
    unsigned char data;
    i2c_start();
    i2c_write(SLAVE_WRITE);
    i2c_write(address);
    i2c_rep_start();
    i2c_write(SLAVE_READ);
    data = i2c_read();
    i2c_stop();

    return data;
}

void display_time(void) {
    clcd_print(time, LINE2(0));
    //	if (clock_reg[0] & 0x40)
    //	{
    //		if (clock_reg[0] & 0x20)
    //		{
    //			clcd_print("PM", LINE2(12));
    //		}
    //		else
    //		{
    //			clcd_print("AM", LINE2(12));
    //		}
    //	}
}

void get_time(void) {
    clock_reg[0] = read_ds1307(HOUR_ADDR);
    clock_reg[1] = read_ds1307(MIN_ADDR);
    clock_reg[2] = read_ds1307(SEC_ADDR);

    if (clock_reg[0] & 0x40) {
        time[0] = '0' + ((clock_reg[0] >> 4) & 0x01);
        time[1] = '0' + (clock_reg[0] & 0x0F);
    } else {
        time[0] = '0' + ((clock_reg[0] >> 4) & 0x03);
        time[1] = '0' + (clock_reg[0] & 0x0F);
    }
    time[2] = ':';
    time[3] = '0' + ((clock_reg[1] >> 4) & 0x0F);
    time[4] = '0' + (clock_reg[1] & 0x0F);
    time[5] = ':';
    time[6] = '0' + ((clock_reg[2] >> 4) & 0x0F);
    time[7] = '0' + (clock_reg[2] & 0x0F);
    time[8] = '\0';
}

void get_date(void) {
    unsigned char date_reg;
    unsigned char month_reg;
    unsigned char year_reg;
    /* Read date, month and year from DS1307 */
    date_reg = read_ds1307(DATE_ADDR);
    month_reg = read_ds1307(MONTH_ADDR);
    year_reg = read_ds1307(YEAR_ADDR);
    /* Convert date from BCD to ASCII */
    date[0] = ((date_reg >> 4) & 0x0F) + '0';
    date[1] = (date_reg & 0x0F) + '0';
    date[2] = '/';
    /* Convert month from BCD to ASCII */
    date[3] = ((month_reg >> 4) & 0x0F) + '0';
    date[4] = (month_reg & 0x0F) + '0';
    date[5] = '/';
    /* Convert year from BCD to ASCII */
    date[6] = '2';
    date[7] = '0';
    date[8] = ((year_reg >> 4) & 0x0F) + '0';
    date[9] = (year_reg & 0x0F) + '0';
}
