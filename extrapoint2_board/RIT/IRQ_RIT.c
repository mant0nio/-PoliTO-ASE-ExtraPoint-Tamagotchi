/*********************************************************************************************************
 **--------------File Info---------------------------------------------------------------------------------
 ** File name:           IRQ_RIT.c
 ** Last modified Date:  2014-09-25
 ** Last Version:        V1.00
 ** Descriptions:        functions to manage T0 and T1 interrupts
 ** Correlated files:    RIT.h
 **--------------------------------------------------------------------------------------------------------
 *********************************************************************************************************/
#include "lpc17xx.h"
#include "RIT.h"
#include "../GLCD/GLCD.h"
#include <stdio.h>
#include <stdlib.h>
#include "../timer/timer.h"
#include "../Tamagotchi/tamagotchi.h"
#include "../TouchPanel/TouchPanel.h"
#include "../adc/adc.h"
#include "../sound/sound.h"

/******************************************************************************
 ** Function name:		RIT_IRQHandler
 **
 ** Descriptions:		REPETITIVE INTERRUPT TIMER handler
 **
 ** parameters:			None
 ** Returned value:		None
 **
 ******************************************************************************/

volatile int down = 0;
volatile SONG currentSong;
extern int currentNote;
extern uint8_t happiness;
extern uint8_t satiety;
extern uint16_t BillY;
extern uint16_t BillX;
extern int lost;
volatile char age[25];
volatile uint8_t frame = 0;
volatile int position = 0;
volatile int idle = 0;
volatile int cuddling = 0;
volatile int happiness_counter = 5;
volatile int satiety_counter = 5;
//volatile int songPlaying=0;	

void RIT_IRQHandler(void) {

  static float hh = 0, mm = 0, ss = 0;
  static int select = 0;
  static int J_left = 0;
  static int J_right = 0;
  static int counter = 19;

  if (!lost) {

    //incrementa secondi minuti e ore
    counter++;
    if (counter == 20) {
      ss += 1; //upscalato a 1 invece che 0.05	
      if (ss >= 60) {
        mm++;
        ss = 0;
      }
      if (mm >= 60) {
        hh++;
        mm = 0;
      }
      counter = 0;

      //refresh age
      sprintf((char * ) age, "%02d:%02d:%02d", (int) hh, (int) mm, (int) ss);
      GUI_Text(100, 16, (uint8_t * ) age, Black, White);

      //refresh IDLE animation & happiness and satiety		
      if (idle) {
        printImage(BillY, BillX, Bill_idle1, 1, 2, 1);
        idle = 0;
      } else {
        printImage(BillY, BillX, Bill_idle2, 1, 2, 1);
        idle = 1;
      }
			
				happiness_counter-=1;
				satiety_counter-=1;
			if(happiness_counter==0){
				decreaseHappiness();
				happiness_counter=5;
			}
			if(satiety_counter==0){
				decreaseSatiety();
				satiety_counter=5;
			}
			
    }
  }

  //JOYSTICK HANDLE
  if ((LPC_GPIO1 -> FIOPIN & (1 << 25)) == 0) {
    /* Joytick select pressed p1.25*/
    select++;
    currentNote = 0;
    switch (select) {
    case 1:
      if (lost) {
        disable_RIT();
        play_song(click);
        position = 0;
        select = 0;
        hh = 0;
        ss = 0;
        mm = 0;
        startGame();
        break;
      }
      switch (position) {

      case 0:
        select = 0;
        break;
      case -1: //meal
        disable_RIT();
        play_song(click);
        printImage(210, 30, chicken, 1, 1, 0);
        enable_timer(0);

        break;
      case 1: //snack
        disable_RIT();
        play_song(click);
        printImage(210, 190, snack, 1, 1, 0);
        enable_timer(0);

        break;
      }

      break;
    default:
      break;
    }
  } else {
    select = 0;
  }

  /* Joytick left pressed p1.27*/
  if ((LPC_GPIO1 -> FIOPIN & (1 << 27)) == 0 && !lost) {

    J_left++;
    switch (J_left) {
    case 1:
      disable_RIT();
      position = -1;
      LCD_DrawLine(228, 252, 120, 252, Black);
      LCD_DrawLine(228, 252, 228, 306, Black);
      LCD_DrawLine(120, 252, 120, 306, Black);
      LCD_DrawLine(228, 306, 120, 306, Black);
      LCD_DrawLine(9, 252, 120, 252, Red);
      LCD_DrawLine(9, 252, 9, 306, Red);
      LCD_DrawLine(120, 252, 120, 306, Red);
      LCD_DrawLine(9, 306, 120, 306, Red);
      enable_RIT();

      break;
    default:
      break;
    }
  } else {
    J_left = 0;
  }

  /* Joytick right pressed p1.28*/
  if ((LPC_GPIO1 -> FIOPIN & (1 << 28)) == 0) {
    J_right++;
    switch (J_right) {
    case 1:
      disable_RIT();
      position = 1;
      LCD_DrawLine(9, 252, 120, 252, Black);
      LCD_DrawLine(9, 252, 9, 306, Black);
      LCD_DrawLine(120, 252, 120, 306, Black);
      LCD_DrawLine(9, 306, 120, 306, Black);
      LCD_DrawLine(228, 252, 120, 252, Red);
      LCD_DrawLine(228, 252, 228, 306, Red);
      LCD_DrawLine(120, 252, 120, 306, Red);
      LCD_DrawLine(228, 306, 120, 306, Red);
      enable_RIT();
      break;
    default:
      break;
    }
  } else {
    J_right = 0;
  }
	
				//TOUCHSCREEN POLL
	if (LPC_TIM0 -> TCR == 0&&!lost) {
		if (getDisplayPoint( & display, Read_Ads7846(), & matrix)) {
			if (display.y < 240 && display.y > 185) {
				if (display.x < 150 && display.x > 100) {
					disable_RIT();
					cuddling = 1;
					enable_timer(0);

				}
			}
		}
	}


  LPC_RIT -> RICTRL |= 0x1; /* clear interrupt flag */

  return;
}

/******************************************************************************
 **                            End Of File
 ******************************************************************************/
