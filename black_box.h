#ifndef BLACK_BOX_H
#define BLACK_BOX_H

#include <xc.h>
#include "clcd.h"
#include "adc.h"
#include "i2c.h"
#include "ds1307.h"
#include "matrix_keypad.h"
#include "external_eeprom.h"
#include "uart.h"

#define _XTAL_FREQ 20000000

/* Application states */
typedef enum
{
    e_dashboard,
    e_main_menu,
    e_view_log,
    e_set_time,
    e_download_log,
    e_clear_log
} State_t;

/* Global variable declarations */
extern State_t state;

extern unsigned char clock_reg[3];
extern unsigned char time[9];
extern unsigned char speed[4];
extern unsigned char key;
extern unsigned char date[11];
extern const char *events[8];

extern volatile unsigned char pos;

extern unsigned char log_count;
extern unsigned int write_addr;

extern unsigned char data[17];


/* Dashboard */
void view_dashboard(void);
void display_speed(void);
void display_gear_shifting(void);

/* Event storage */
void event_store(void);

/* Main menu */
void display_main_menu(void);

/* Log operations */
void view_log(void);
void event_reader(unsigned char event_pos);
void download_log(void);
void clear_log(void);

/* RTC */
void set_time(void);

#endif