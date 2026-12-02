#include "stm32f030x8.h"
#include "time.h"

#define SR_CC2IF	(1U<<2)

uint16_t first_capture;
uint16_t second_capture;
uint16_t period;

int main(void)
{
	generate_pwm_tim1();
	tim3_input_capture_init();

	while(1){
		while(!(TIM3->SR & SR_CC2IF)) //checks wheter bit 2 Capture Compae 2 interrupt flag is set or not
			{

			}

			first_capture = (uint16_t)TIM3->CCR2; //CCR2 is the counter value transferred by the last input capture 2 event (IC2).

			while(!(TIM3->SR & SR_CC2IF)) //checks wheter bit 2 Capture Compae 2 interrupt flag is set or not
			{

			}

			second_capture = (uint16_t)TIM3->CCR2;

			//unsigned 16 bit value handles the counter roll over and provide the actual time between captures
			period = (uint16_t)(second_capture-first_capture);
	}
}
