/*********************************************************************************************************
 **--------------File
 *Info---------------------------------------------------------------------------------
 **File name:           IRQ_timer.c
 **Last modified Date:  2014-09-25
 **Last Version:        V1.00
 **Descriptions:        functions to manage T0 and T1 interrupts
 **Correlated files:    timer.h
 **--------------------------------------------------------------------------------------------------------
 *********************************************************************************************************/
#include <string.h>
#include "lpc17xx.h"
#include "timer.h"
#include "../GLCD/GLCD.h"
#include "../RIT/RIT.h"
#include "../Tamagotchi/tamagotchi.h"
#include "../adc/adc.h"
#include "../sound/sound.h"


extern const int BillY;
extern const int BillX;
extern uint8_t frame;
extern int position;
extern int idle;
extern int cuddling;
extern int lost;
extern int happiness_counter;
extern int satiety_counter;
/******************************************************************************
 **Function name:		Timer0_IRQHandler
 **
 **Descriptions:		Eat Animation
 **
 **parameters:			None
 **Returned value:		None
 **
 ******************************************************************************/

void TIMER0_IRQHandler(void) {
	
	if (lost) {
    animation(frame, 'D');
		frame++;
		if (frame == 5) {
			disable_timer(0);
			frame = 0;
			deleteImage(BillY, BillX - 60, dead, 2);
			GUI_Text(80, 150, (uint8_t *)"GAME OVER", Red, White);
			printBackground();
			LCD_DrawLine(120, 253, 120, 305, White);
			GUI_Text(48, 272, (uint8_t *)"Meal", White, White);
			GUI_Text(153, 272, (uint8_t *)"Snack", White, White);
			GUI_Text(95, 272, (uint8_t *)"RESET", Black, White);
			LCD_DrawLine(9, 306, 228, 306, Red);
			LCD_DrawLine(9, 252, 228, 252, Red);
			LCD_DrawLine(9, 252, 9, 306, Red);
			LCD_DrawLine(228, 252, 228, 306, Red);
			enable_RIT();
		}
  }
  else if (cuddling) {
    animation(frame, 'C');
    frame++;

    if (frame == 8) {
      disable_timer(0);
      frame = 0;
			play_song(zelda);
      deleteImage(BillY, BillX, cuddle1, 2);
      increaseHappiness();
			happiness_counter=5;
      if (idle) {
        printImage(BillY, BillX, Bill_idle1, 1, 2, 1);
        idle = 0;
      } else {
        printImage(BillY, BillX, Bill_idle2, 1, 2, 1);
        idle = 1;
      }
			cuddling=0;
      enable_RIT();
    }
  }
	else{
		switch (position) {
			case 0:
				break;
			case -1:  // meal
				animation(frame, 'M');
				frame++;

				if (frame == 4) {
					disable_timer(0);
					frame = 0;

					deleteImage(BillY, BillX - 60, Bill_run2, 2);
					satiety_counter=5;
					increaseSatiety();
					if (idle) {
						printImage(BillY, BillX, Bill_idle1, 1, 2, 1);
						idle = 0;
					} else {
						printImage(BillY, BillX, Bill_idle2, 1, 2, 1);
						idle = 1;
					}
					play_song(lvlup);
					enable_RIT();
				}

				break;
			case 1:  // snack
				animation(frame, 'S');
				frame++;

				if (frame == 4) {
					disable_timer(0);
					frame = 0;
					
					deleteImage(BillY, BillX + 60, Bill_run2, 2);
					happiness_counter=5;
					increaseHappiness();
					if (idle) {
						printImage(BillY, BillX, Bill_idle1, 1, 2, 1);
						idle = 0;
					} else {
						printImage(BillY, BillX, Bill_idle2, 1, 2, 1);
						idle = 1;
					}
					play_song(lvlup);
					enable_RIT();
				}

				break;
		}
	}

  LPC_TIM0->IR |= 1; /*clear interrupt flag */
}

/******************************************************************************
 **Function name:		Timer1_IRQHandler
 **
 **Descriptions:		ADC Animation
 **
 **parameters:			None
 **Returned value:		None
 **
 ******************************************************************************/
void TIMER1_IRQHandler(void) {
  
	ADC_start_conversion();

  LPC_TIM1->IR = 1; /*clear interrupt flag */
  return;
}
/******************************************************************************
 **Function name:		Timer2_IRQHandler
 **
 **Descriptions:		Speaker Handler
 **
 **parameters:			None
 **Returned value:		None
 **
 ******************************************************************************/
void TIMER2_IRQHandler(void) {
	
  static int ticks=0;
	static int currentSin; 
	

	currentSin = (uint16_t)((float)SinTable[ticks]*get_volume());
	LPC_DAC->DACR = ((currentSin) << 6);
	ticks++;
	if(ticks == 45) ticks=0;

  LPC_TIM2->IR = 1; /*clear interrupt flag */
  return;
}
/******************************************************************************
 **Function name:		Timer3_IRQHandler
 **
 **Descriptions:		Speaker(note duration) Handler
 **
 **parameters:			None
 **Returned value:		None
 **
 ******************************************************************************/
void TIMER3_IRQHandler (void){
	disable_timer(2);
  LPC_TIM3->IR = 1;			/* clear interrupt flag */
  return;
}


/******************************************************************************
 **                           End Of File
 ******************************************************************************/
