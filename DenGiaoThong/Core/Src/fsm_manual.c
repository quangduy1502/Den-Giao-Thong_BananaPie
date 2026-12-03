#include "fsm_manual.h"
#include "global.h"
#include "software_timer.h"
#include "button.h"
#include "traffic_light.h"
#include <stdbool.h>

#define BUTTON_CHANGE_MODE  0
#define BUTTON_TOGGLE_LINE  1

static bool manual_check_change_mode(void) {
    if (isButtonPressed(BUTTON_CHANGE_MODE)) {
        next_status = TUNE_INIT;
        status = SWITCH_ALL_RED;
        return true;
    }
    return false;
}

static void manual_select_green(uint8_t active_line) {
    traffic_set(active_line == 1 ? 2 : 1, TL_RED);
    traffic_set(active_line, TL_GREEN);
    status = active_line == 1 ? MAN_GREEN1_RED2 : MAN_RED1_GREEN2;
}

static void manual_start_blink(void) {
    traffic_set(1, TL_AMBER);
    traffic_set(2, TL_AMBER);
    setTimer(TIMER_MANUAL, TIME_BLINK_AMBER);
    status = MAN_BLINK_AMBER;
}

void fsm_manual_run(void) {
    static bool all_red_started = false;
    static bool blink_on = true;

    switch (status) {

    case MAN_INIT:
        mode = MODE_MANUAL;
        (void)isButtonPressed(BUTTON_CHANGE_MODE); // xóa lần nhấn cũ
        (void)isButtonPressed(BUTTON_TOGGLE_LINE);
        manual_select_green(1);
        break;

    case MAN_GREEN1_RED2:
        if (!manual_check_change_mode() && isButtonPressed(BUTTON_TOGGLE_LINE)) {
            manual_select_green(2);
        }
        break;

    case MAN_RED1_GREEN2:
        if (!manual_check_change_mode() && isButtonPressed(BUTTON_TOGGLE_LINE)) {
            blink_on = true;
            manual_start_blink();
        }
        break;

    case MAN_BLINK_AMBER:
        if (manual_check_change_mode()) break;
        if (isButtonPressed(BUTTON_TOGGLE_LINE)) {
            manual_select_green(1);
            break;
        }
        if (timer_flag[TIMER_MANUAL]) {
            blink_on = !blink_on;
            traffic_set(1, blink_on ? TL_AMBER : TL_OFF);
            traffic_set(2, blink_on ? TL_AMBER : TL_OFF);
            setTimer(TIMER_MANUAL, TIME_BLINK_AMBER);
        }
        break;

    case SWITCH_ALL_RED:
        if (!all_red_started) {
            traffic_set(1, TL_RED);
            traffic_set(2, TL_RED);
            setTimer(TIMER_MANUAL, TIME_ALL_RED);
            all_red_started = true;
        }
        if (timer_flag[TIMER_MANUAL]) {
            all_red_started = false;
            status = next_status;
        }
        break;

    default:
        break;
    }
}
