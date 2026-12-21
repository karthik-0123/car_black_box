#include "black_box.h"
#include <stdio.h>
#include <string.h>
#include <stdint.h>

/* Application state */
State_t state;

/* RTC variables */
unsigned char clock_reg[3];
unsigned char time[9];
unsigned char date[11];
/* Dashboard variables */
unsigned char speed[4] = "000";
unsigned char key;
const char *events[8] = {"GN", "G1", "G2", "G3", "G4", "G5", "GR", "CO"};

/* Gear/event position */
volatile unsigned char pos = 0;

/* EEPROM logging variables */
unsigned char log_count = 0;
unsigned int write_addr = 0;

/* Buffer for reading stored events */
unsigned char data[17];

/* Initialize all peripherals */
void init_config(void) {
    state = e_dashboard;
    init_clcd();
    init_adc();
    init_i2c();
    init_ds1307();
    init_uart();
    init_matrix_keypad();
}

void main(void) {
    /* Initialize peripherals */
    init_config();

    /* Start a new logging session after every restart.The previous event count is reset.
     * The first new event will be written at address 0.*/
    write_addr = 0;
    log_count = 0;
    write_external_eeprom(130, 0);
    while (1) {
        /* Read keypad input */
        key = read_switches(STATE_CHANGE);
        /* Enter main menu */
        if (key == MK_SW11) {
            unsigned char char_count = 0;
            unsigned char att_count = 0;
            char pass[9] = "01010101";
            char check[9];
            while (att_count < 5) {
                char_count = 0;
                CLEAR_DISP_SCREEN;
                clcd_print("ENTER PASSWORD", LINE1(0));
                while (char_count < 8) {
                    clcd_putch('_', LINE2(char_count));
                    __delay_ms(50);
                    clcd_putch(' ', LINE2(char_count));
                    __delay_ms(50);
                    key = read_switches(STATE_CHANGE);
                    if (key == MK_SW1) {
                        check[char_count++] = '0';
                        clcd_putch('*', LINE2(char_count - 1));
                    } else if (key == MK_SW2) {
                        check[char_count++] = '1';
                        clcd_putch('*', LINE2(char_count - 1));
                    }
                }
                check[8] = '\0';
                if (strcmp(check, pass) == 0) {
                    CLEAR_DISP_SCREEN;
                    clcd_print("LOGGED IN", LINE1(0));
                    __delay_ms(1000);
                    state = e_main_menu;
                    break;
                } else {
                    att_count++;
                    CLEAR_DISP_SCREEN;
                    clcd_print("WRONG PASSWORD", LINE1(0));
                    clcd_putch('0' + (5 - att_count), LINE2(0));
                    clcd_print(" Attempts left", LINE2(1));
                    __delay_ms(1500);
                }
            }
            if (att_count == 5) {
                CLEAR_DISP_SCREEN;
                state = e_dashboard;
            }
            CLEAR_DISP_SCREEN;
        }
        /* Execute the selected application state */
        switch (state) {
            case e_dashboard:
                view_dashboard();
                break;

            case e_main_menu:
                display_main_menu();
                break;

            case e_view_log:
                view_log();
                break;

            case e_download_log:
                download_log();
                break;

            case e_clear_log:
                clear_log();
                break;

            case e_set_time:
                set_time();
                break;
                
            default:
                state = e_dashboard;
                break;
        }
    }
}