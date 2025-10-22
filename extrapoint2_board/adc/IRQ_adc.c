/*********************************************************************************************************
**--------------File Info---------------------------------------------------------------------------------
** File name:           IRQ_adc.c
** Last modified Date:  20184-12-30
** Last Version:        V1.00
** Descriptions:        functions to manage A/D interrupts
** Correlated files:    adc.h
**--------------------------------------------------------------------------------------------------------       
*********************************************************************************************************/

#include "lpc17xx.h"
#include "adc.h"
#include "../timer/timer.h"
#include "../Tamagotchi/tamagotchi.h"
#include <math.h>
/*----------------------------------------------------------------------------
  A/D IRQ: Executed when A/D Conversion is ready (signal from ADC peripheral)
 *----------------------------------------------------------------------------*/
unsigned short AD_current;   
unsigned short AD_last = 0xFF;     /* Last converted value               */
volatile uint8_t volume_displayed=0;



void ADC_IRQHandler(void) {
  	
  AD_current = ((LPC_ADC->ADGDR>>4) & 0xFFF);/* Read Conversion Result             */
  if(AD_current != AD_last){
		volume_displayed = AD_current*4/0xFFF;
		if(AD_current!=0xFFF&&AD_current>50)
			volume_displayed+=1;
		print_volume(volume_displayed);
		AD_last = AD_current;
  }
}

float get_volume(void){
	float v;
	v=(float)AD_current;
	return v/4095 ;
}


