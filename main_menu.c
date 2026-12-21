#include "black_box.h"

void display_main_menu(void) {
    CLEAR_DISP_SCREEN;
    unsigned char arrow = 0;
    char *menu[] = {"View Log", "Download Log", "Clear Log", "Set Time"};
    while (1) {
        key = read_switches(STATE_CHANGE);
        if (key == MK_SW1) {
            if (arrow < 3) {
                CLEAR_DISP_SCREEN;
                arrow++;
            }
        } else if (key == MK_SW2) {
            if (arrow > 0) {
                CLEAR_DISP_SCREEN;
                arrow--;
            }
        } else if (key == MK_SW3) {
            switch (arrow) {
                case 0:
                    //View Log
                    state = e_view_log;
                    return;

                case 1:
                    // Download Log
                    state = e_download_log;
                    return;

                case 2:
                    // Clear Log
                    state = e_clear_log;
                    return;

                case 3:
                    // Set Time
                    state = e_set_time;
                    return;
            }
        } else if (key == MK_SW11) {
            state = e_dashboard;
            break;
        }

        clcd_print("-> ", LINE1(0));
        clcd_print(menu[arrow], LINE1(2));

        if (arrow + 1 < 4) {
            clcd_print(menu[arrow + 1], LINE2(2));
        } else {
            clcd_print("             ", LINE2(2));
        }
    }
}

void event_store(void) {
    unsigned char i;
    /* Store time: 8 bytes */
    for (i = 0; i < 8; i++) {
        write_external_eeprom(write_addr++, time[i]);
    }
    /* Store event: 2 bytes */
    write_external_eeprom(write_addr++, events[pos][0]);
    write_external_eeprom(write_addr++, events[pos][1]);
    /* Store speed: 3 bytes */
    for (i = 0; i < 3; i++) {
        write_external_eeprom(write_addr++, speed[i]);
    }
    /* Update event count */
    if (log_count < 10) {
        ++log_count;
        write_external_eeprom(130, log_count);
    }
    unsigned char ch = read_external_eeprom(130);
    /* Wrap around after storing 10 events */
    if (write_addr >= 130) {
        write_addr = 0;
    }
}