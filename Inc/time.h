#ifndef TIME_H_
#define TIME_H_

#include <stdint.h>

void generate_pwm_tim1(void);
void tim3_input_capture_init(void);

extern volatile uint16_t period;
extern volatile uint16_t high_time_us;

#endif /* TIME_H_ */
