#include "stm32f030x8.h"
#include "uart.h"

/* We use TIM1_CH3 on PA10 to generate a pulse every 20 ms starting with a 1.5 ms High time*/

#define GPIOAEN		(1U<<17)
#define USART2EN	(1U<<17)
#define APB2_TIM1EN	(1U<<11)
#define CCMR2_CC3S	(3U<<0)

#define CCER_CC3E	(1U<<8)
#define EGR_UG		(1U<<0)
#define CR1_CEN		(1U<<0)

#define APB1_TIM3EN	(1U<<1)
#define CCMR1_CC2S	(3U<<8)

#define SR_CC2IF	(1U<<2)
#define SR_CC1IF	(1U<<1)

volatile uint32_t rising_edge_count = 0;
volatile uint16_t captured_timestamp;

volatile uint32_t falling_edge_count = 0;
volatile uint32_t falling_timestamp;

extern volatile uint16_t period = 0U;
extern volatile uint16_t high_time_us = 0U;

void generate_pwm_tim1(void)
{
	//Enable the clock for GPIOA
	RCC->AHBENR |= GPIOAEN;

	//Enable the clock for TIM1
	RCC->APB2ENR |= APB2_TIM1EN;

	//setting PA10 in alternte functon mode
	GPIOA->MODER = (GPIOA->MODER & ~(3U<<20)) | (1U<<21);

	//selecting AF2 for TIM1_CH3 on PA10
	GPIOA->AFR[1] = (GPIOA->AFR[1] & ~(0xFU<<8)) | (2U<<8);

	/*Setting up the timer*/
	//Setting prescaler value: Give TIM1 a 1us tick
	TIM1->PSC = 7U;

	//T_PWM --> 1 pulse wide modulation period = 20ms (50Hz)

	/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/
	/*T_PWM = (ARR+1) * T_tick (T_tick = TIM1->PSC value)*/
	/*~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~*/

	//ARR (Auto reload register) determines the period and frequency of PWM signal
	//The timer needs to know when to stop counting and restart from zero, that is the purpose of ARR
	/*Our goal is to generate a PWM signal with
	 *Period: 20ms
	 *Frequency: 50Hz
	 *HIGH time: 1.5 ms
	 *LOW time:  18.5 ms */
	/*PSC - Determines how fast the counter increments
	 *CNT - Holds the current counter values
	 *ARR - Determines the complete PWM period
	 *CCR3 - Determines the HIGH time in PWM mode 1 with active-high polarity
	 *ARR = (20,000 / 1us) - 1  = 19999 */
	TIM1->ARR = 19999U; //so it takes 20,000 ticks or 20 ms to finish each cycle.
	//CNT value will go upto ARR value and then reset back to 0: which the period of PWM

	/*Set up channel 3 for PWM mode 1*/
	/*A timer channel can perfom two fundamental functions
	 * Input Capture: Measures an incoming signal such as its pulse width or frequency
	 * Output Compare: Generates ans outgoing signal such as PWM*/
	//setting CC3S to 00: so the channel is configured as output
	TIM1->CCMR2 &= ~CCMR2_CC3S;

	/*Configure Channel 3 in PWM mode 1*/
	TIM1->CCMR2 = (TIM1->CCMR2 & ~(7U<<4)) | (6U<<4);

	//Then set the value of CCR3, which contains the value that the timer will continuosly compares against its current
	//counter value (CNT)
	TIM1->CCR3 = 2000U; //so the high time is 1.5 ms
	/*This is what happens inside
	 * if (TIM1->CNT < TIM1->CCR3)
	{
    	output = HIGH;
	}
	else
	{
    	output = LOW;
	}*/

	//Capture Comapre Enable for Channel 3
	//Channel 3 cannot deliver its PWM single until its output is enabled
	TIM1->CCER |= CCER_CC3E;

	//Enable the main output BDTR (Break and Dead Time register)
	/*TIM1 is different from general purpose timers because it is an advanced-control timer*/
	/*The MOE is the master mechanism that can disable all timer outputs*/
	TIM1->BDTR |= (1U<<15);

	//Generate an update event - EGR (Event Generation Register)
	//preload register stores the value we want to use
	//the active register contains the value the hardware is currently using
	//an update event transfers the buffered value in to the active register
	//So we have to explicitly set this update event
	TIM1->EGR = EGR_UG; //Update generation

	//Start the timer - CR1
	TIM1->CR1 |= CR1_CEN;
}

void tim3_input_capture_init(void)
{
	RCC->AHBENR |= GPIOAEN;
	//Activate the clock for TIM3_CH2
	RCC->APB1ENR |= APB1_TIM3EN;

	//Setting PA7 in alternate function mode
	GPIOA->MODER = (GPIOA->MODER & ~(3U<<14)) | (1U<<15);

	//Selecting AF1 mode, so the signal goes to TIM3_CH2
	GPIOA->AFR[0] = (GPIOA->AFR[0] & ~(0xFU<<28)) | (1U<<28);

	//Since we want 1us tick, we set the prescaler to 7 so we will get 1us tick
	/*
	 * PSC = (f_TIM/f_CNT) - 1; meaning f_TIM = Timer input clock frequency
	 * f_CNT = 1 / 1us = 1 / (1 x 10^-6) = 1 MHz ; since 1us is the tick we want
	 * */
	TIM3->PSC = 7U;

	//Setting Auto reload register
	TIM3->ARR = 65535;

	//Disable CH2 before configuring CC2S
	TIM3->CCER &= ~(1U << 4);

	//Configuring CH2 to capture risingedges //CC2S reigster
	//Now that CC2S has been configured as input so the TIM3_CH2 receives the PWM signal through PA7
	TIM3->CCMR1 = (TIM3->CCMR1 & ~(3U << 8)) | (1U << 8);

	//Next is to tell TIM3 which signal edges it should detect and capture
	//We use CC2P and CC2NP in CCER(Capture Compare Enable Register)
	//CC2P and CC2NP have to be set as 00 in order to caputre rising edge
	TIM3->CCER &= ~((1U<<7) | (1U<<5)); //rest of the bits first become 0 then using not(~) they become 1 then we do & ops

	//Load the prescaler and initialize the counter
	//Event generation Register
	TIM3->EGR = EGR_UG;

	//Clear the update flag from status register allows the CPU to deteremine whether an event has occured inside timer
	//this is: Update Interrupt Flag (UIF), this allows the CPU to raise a flag when an interrupt occurs
	//the update flag is set when counter overflows after reaching ARR
	//or when software manually generates an update event using EGR
	TIM3->SR = ~(1U<<0);

	//Enable channel 2 capture
	TIM3->CCER |= (1U<<4);

	//Start the TIM3 counter
	TIM3->CR1 |= (1U<<0);

	/*we use TIM3_CH2 for rising edge detection and we use TIM3_CH1 for falling edge detection*/
	/*We disable CH1 because STM32 timer hardware only allows the CC1S field to be modified hen the channel is diabled*/
	/*CC1E = 0 defensive programming to ensure CH1 is disabled before configuration*/

	/*Disable CH1: CC1E = 0*/
	//Stop channel 1 from capturing signals
	TIM3->CCER &= ~(1U<<0);

	/*Select the input Sources: CC1S = 10; Capture CH1 falling edge*/
	//Earlier we set CH2 to capture Rising edge via TI2
	//Now we set CH1 to capture Falling edges via TI2; but they both are from PA7;
	/*This is the internal Signal Routing inside TIM3*/
	TIM3->CCMR1 = (TIM3->CCMR1 & ~(3U<<0)) | (1U<<1); //careful when using 2U vs 3U for masking

	/*Configure edge polarity: CC1P = 1, CC1NP = 0*/
	TIM3->CCER = (TIM3->CCER & ~((1U<<3) | (1U<<1))) | (1U<<1);

	/*Enable CH1: CC1E = 1*/
	TIM3->CCER |= (1U<<0);

	/*Enable TIM3 interrupts*/
	/*Step 1: Configure DIER; DMA/Interrupt Enable Register*/
	//This register determines which timer eventss are allowed to generate interrupt or DMA requests
	TIM3->DIER |= (1U<<2);
	TIM3->DIER |= (1U<<1);

	/*Step 2: Enable TIM3 in NVIC: Netsted Vectored Interrupt Controller*/
	NVIC_EnableIRQ(TIM3_IRQn);
}

enum CaptureState
{
	WAIT_FIRST_RISING,
	WAIT_FALLING,
	WAIT_NEXT_RISING
};

static enum CaptureState capture_state = WAIT_FIRST_RISING;
static uint16_t first_rising;
static uint16_t falling;

//Stage 2: Creating the interrupt handler
void TIM3_IRQHandler(void)
{
	if(TIM3->SR & SR_CC2IF){ //check whether CH2 captured an edge
		captured_timestamp = TIM3->CCR2;

		if(capture_state == WAIT_FIRST_RISING)
		{
			first_rising = captured_timestamp;
			capture_state = WAIT_FALLING;
		}

		else if(capture_state == WAIT_NEXT_RISING)
		{
			period = (uint16_t)(captured_timestamp - first_rising);
			high_time_us = (uint16_t)(falling - first_rising);
			first_rising = captured_timestamp;
			capture_state = WAIT_FALLING;
		}
		rising_edge_count++;
	}

	if(TIM3->SR & SR_CC1IF){
		falling_timestamp = TIM3->CCR1;

		if(capture_state == WAIT_FALLING)
		{
			falling = falling_timestamp;
			capture_state = WAIT_NEXT_RISING;
		}
		falling_edge_count++;
	}
}



