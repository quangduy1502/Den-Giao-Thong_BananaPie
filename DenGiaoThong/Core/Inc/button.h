#ifndef INC_BUTTON_H_
#define INC_BUTTON_H_

#include <stdint.h>
#include <stdbool.h>

#ifndef NUM_BUTTONS
#define NUM_BUTTONS 4
#endif

// nhấn = 0
#define BUTTON_ACTIVE_LEVEL 0

#define BUTTON_SCAN_MS       10
#define BUTTON_LONG_PRESS_MS 1000

void button_init(void);
void button_read(void);
bool isButtonPressed(uint8_t i);
bool isButtonLongPressed(uint8_t i);

#endif /* INC_BUTTON_H_ */
