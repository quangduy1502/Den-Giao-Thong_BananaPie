#ifndef INC_GLOBAL_H_
#define INC_GLOBAL_H_

#include <stdint.h>

// chế độ hiện tại của hệ thống
typedef enum {
    MODE_AUTO = 0,
    MODE_MANUAL,
    MODE_TUNING
} system_mode_t;

// các trạng thái của hệ thống (dùng chung cho cả 3 FSM)
typedef enum {
    // chế độ tự động
    AUTO_INIT = 0,
    AUTO_RED1_GREEN2,
	AUTO_RED1_AMBER2,
    AUTO_GREEN1_RED2,
    AUTO_AMBER1_RED2,

    // chế độ bằng tay
    MAN_INIT,
    MAN_GREEN1_RED2,
    MAN_RED1_GREEN2,
    MAN_BLINK_AMBER,

    // chế độ chỉnh thời gian
    TUNE_INIT,
    TUNE_RED,
    TUNE_GREEN,
    TUNE_AMBER,

    // chuyển chế độ
    SWITCH_ALL_RED
} system_status_t;

#define DEFAULT_TIME_RED    5000
#define DEFAULT_TIME_GREEN  3000
#define DEFAULT_TIME_AMBER  2000

#define TIME_MIN            1000
#define TIME_MAX            99000

#define TIME_ALL_RED        1000

#define TIME_BLINK_AMBER    500

// index software timer
#define TIMER_AUTO          0
#define TIMER_MANUAL        1
#define TIMER_TUNING        2

extern system_mode_t mode;
extern system_status_t status;
extern system_status_t next_status;
extern uint32_t time_red;
extern uint32_t time_green;
extern uint32_t time_amber;
extern uint32_t tuning_value;

#endif /* INC_GLOBAL_H_ */
