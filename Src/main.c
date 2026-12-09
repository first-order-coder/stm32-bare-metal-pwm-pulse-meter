#include "stm32f030x8.h"
#include "time.h"

#define SR_CC2IF	(1U<<2)
#define SR_CC1IF	(1U<<1)

//uint16_t first_capture;
//uint16_t falling_capture;
//uint16_t second_capture;
//
//uint16_t period;
//uint16_t high_time_us;
//uint16_t low_time_us;

float frequency_hz;
float duty_cycle;

int main(void)
{
	generate_pwm_tim1();
	tim3_input_capture_init();

	while(1){
//		while(!(TIM3->SR & SR_CC2IF)) //checks wheter bit 2 Capture Compae 2 interrupt flag is set or not
//			{
//
//			}
//
//			first_capture = (uint16_t)TIM3->CCR2; //CCR2 is the counter value transferred by the last input capture 2 event (IC2).
//
//			if (TIM3->SR & SR_CC1IF)
//			{
//				(void)TIM3->CCR1;
//			}
//
//			while(!(TIM3->SR & SR_CC1IF)) //checks wheter bit 2 Capture Compae 2 interrupt flag is set or not
//			{
//
//			}
//
//			falling_capture = (uint16_t)TIM3->CCR1;
//
//			while(!(TIM3->SR & SR_CC2IF)) //checks wheter bit 2 Capture Compae 2 interrupt flag is set or not
//			{
//
//			}
//
//			second_capture = (uint16_t)TIM3->CCR2;
//
//			//unsigned 16 bit value handles the counter roll over and provide the actual time between captures
//			period = (uint16_t)(second_capture-first_capture);
//
//			frequency_hz = (float)(1000000.0f / period);
//
//			high_time_us = (uint16_t)(falling_capture - first_capture);
//			low_time_us = (uint16_t)(second_capture - falling_capture);
//
//			duty_cycle = ((float)high_time_us/period) * 100;
	}


}
