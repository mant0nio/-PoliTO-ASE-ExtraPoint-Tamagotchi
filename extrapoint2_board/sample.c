/****************************************Copyright (c)****************************************************
 **                                      
 **                                 http://www.powermcu.com
 **
 **--------------File Info---------------------------------------------------------------------------------
 ** File name:               main.c
 ** Descriptions:            The GLCD application function
 **
 **--------------------------------------------------------------------------------------------------------
 ** Created by:              AVRman
 ** Created date:            2010-11-7
 ** Version:                 v1.0
 ** Descriptions:            The original version
 **
 **--------------------------------------------------------------------------------------------------------
 ** Modified by:             Paolo Bernardi
 ** Modified date:           03/01/2020
 ** Version:                 v2.0
 ** Descriptions:            basic program for LCD and Touch Panel teaching
 **
 *********************************************************************************************************/

/* Includes ------------------------------------------------------------------*/
#include "LPC17xx.h"
#include "timer/timer.h"
#include "RIT/RIT.h"
#include "joystick/joystick.h"
#include "Tamagotchi/tamagotchi.h"
#include "GLCD/GLCD.h"
#include "TouchPanel/TouchPanel.h"
#include "adc/adc.h"
#include "sound/sound.h"

#define SIMULATOR 1

#ifdef SIMULATOR
extern uint8_t ScaleFlag; // <- ScaleFlag needs to visible in order for the emulator to find the symbol (can be placed also inside system_LPC17xx.h but since it is RO, it needs more work)
#endif

int main(void) {
  SystemInit();											  /* System Initialization (i.e., PLL)  */
  joystick_init(); 				 						/* Joystick Initialization            */
  init_RIT(0x4C4B40);								  /* RIT Initialization 50 msec       	*/
  init_timer(0, 0x5F5E10); 						// 250ms, 25MHz, handles animations
  init_timer(1, 0x5F5E10);					  // 250ms, 25MHz, handles animations
	NVIC_SetPriority(RIT_IRQn, 2); 			// handles life, priority 2
  NVIC_SetPriority(TIMER0_IRQn, 2); 	// handles animations, priority 2
  NVIC_SetPriority(TIMER1_IRQn, 0); 	// handles ADC conversion, priority 0
  NVIC_SetPriority(TIMER2_IRQn, 1);		// handles speaker, priority 1
  NVIC_SetPriority(TIMER3_IRQn, 1);		// handles speaker, priority 1
  NVIC_SetPriority(ADC_IRQn, 0); 			// handles volume, priority 0
  LCD_Initialization();
  TP_Init();
  TouchPanel_Calibrate();
  ADC_init();
  enable_timer(1);
  startGame();

  LPC_SC->PCON |= 0x1;									/* power-down	mode										*/
  LPC_SC -> PCON &= ~(0x2);

  LPC_PINCON -> PINSEL1 |= (1 << 21);
  LPC_PINCON -> PINSEL1 &= ~(1 << 20);
  LPC_GPIO0 -> FIODIR |= (1 << 26);

  while (1) {
    __ASM("wfi");
  }
}

/*********************************************************************************************************
      END FILE
*********************************************************************************************************/
