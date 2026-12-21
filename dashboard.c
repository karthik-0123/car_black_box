#include "black_box.h"
#include <stdio.h>
int backup = 0;

void view_dashboard(void) {
    //Display the title on 1st line of the clcd
    clcd_print("  TIME   EV  SP ", LINE1(0));
    clcd_putch(' ', LINE2(8));
    clcd_putch(' ', LINE2(11));
    //fetch data from rtc
    get_time();
    //Display time
    display_time();
    //fetch data from pot(adc)
    display_speed();
    //display gear shiftings
    display_gear_shifting();
    if (backup != pos) {
        event_store();
        backup = pos;
    }
}

void display_speed(void) {
    unsigned short adc_val;
    adc_val = (read_adc(CHANNEL4) * 20U) / 1023U;
    if (pos == 7 || pos == 0) {
        adc_val = 0;
    } else if (pos == 2) {
        adc_val = 20 + adc_val;
    }else if (pos == 3) {
        adc_val = 40 + adc_val;
    }else if (pos == 4) {
        adc_val = 60 + adc_val;
    }else if (pos == 5) {
        adc_val = 80 + adc_val;
    }
    sprintf((char *) speed, "%03u", adc_val);
    clcd_print(speed, LINE2(12));
}

void display_gear_shifting() {
    if (key == MK_SW1) {//incrementing the gear
        if (pos >= 0 && pos < 6) {
            pos++;
        }
    } else if (key == MK_SW2) {//decrementing the gear
        if (pos >= 1 && pos <= 6) {
            pos--;
        }
    } else if (key == MK_SW3) {//collision
        pos = 7;
    }
    clcd_print(events[pos], LINE2(9));
}