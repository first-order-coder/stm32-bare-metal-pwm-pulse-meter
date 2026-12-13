#include "stm32f030x8.h"
#include "time.h"
#include "uart.h"
#include "stdio.h"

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

	uart2_tx_init();

	while(1){
		/*PRIMASK lets the STM32 finish a few lines of code before it handles an interrupt*/
		/*PRIMASK is a 1 bit register in Cortex-M0 processor*/
		uint32_t saved_primask = __get_PRIMASK(); //Remember the current setting
		__disable_irq(); //Set PRIMASK to 1: the button interrupt handler now has to wait

		uint16_t period_snapshot = period;
		uint16_t high_snapshot = high_time_us;

		__set_PRIMASK(saved_primask); //put the original setting back: so the button handler can run again

		/*PRIMASK temporarily blocks normal interrupts so the CPU can finish a short operation without being interrupted*/

		unsigned frequency_x10 = 10000000U / period_snapshot;
		unsigned duty_x10 = (1000U * high_snapshot) / period_snapshot;

		if (period_snapshot != 0U)
		{
			char line[96];

			snprintf(line, sizeof line, "Period=%u us | HIGH=%u us | Freq=%u.%u Hz | Duty=%u.%u%%\r\n", (unsigned)period_snapshot, (unsigned)high_snapshot,
					frequency_x10 / 10U, frequency_x10 % 10U,
					         duty_x10 / 10U, duty_x10 % 10U);

			uart2_write_string(line);

			break;
			}
		}

	while(1)
	{

	}
}
