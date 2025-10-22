#ifndef LIB_ADC_H
#define LIB_ADC_H

#include <string.h>
#include <stdint.h>

/* lib_adc.c */
void ADC_init (void);
void ADC_start_conversion (void);
float get_volume(void);

/* IRQ_adc.c */
void ADC_IRQHandler(void);

#endif

