#include "tamagotchi.h"
#include "LPC17xx.h"  
#include "../timer/timer.h"
#include "../GLCD/GLCD.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "../RIT/RIT.h"
#include "../GLCD/sprites.h"
#include "../sound/sound.h"

#define MAX_BATTERY 7

void change_satiety(uint8_t new_amount);
void change_happiness(uint8_t new_amount);
void GameOver(void);
volatile uint8_t happiness;
volatile uint8_t satiety;
volatile
const uint16_t BillX = 90;
volatile
const uint16_t BillY = 174;
static uint16_t happinessOriginX = 37;
static uint16_t happinessOriginY = 65;
static uint16_t satietyOriginX = 157;
static uint16_t satietyOriginY = 65;
static uint16_t volumeOriginX = 12;
static uint16_t volumeOriginY = 3;
volatile int lost;
extern uint8_t volume_displayed;
extern int happiness_counter;
extern int satiety_counter;

void startGame() {
  volatile int i;
	
  lost = 0;
  satiety = 7;
  happiness = 7;
	satiety_counter = 5;
  happiness_counter = 5;
  LCD_Clear(White);
  printBackground();
  print_volume(volume_displayed);
  change_satiety(satiety);
  change_happiness(happiness);
  printImage(BillY, BillX, Bill_idle1, 1, 2, 1);
  enable_RIT();
	
}
//stampa un'immagine date le coordinate, l'orientamento (1/-1), lo scalamento e l'opzione di trasparenza 
void printImage(uint16_t startX, uint16_t startY, tImage image, int orientation, int scale, int transparent) {

  volatile int i = 0, x, y, k, l;

  if (transparent == 0) {
    for (x = startX; x < image.height * scale + startX; x += scale) {
      for (y = startY; y < image.width * scale + startY; y += scale) {
        if (image.data[i] != 0xffff) {
          LCD_SetPoint(y, x, image.data[i]);
        }
        i++;
      }
    }
  } else {
    switch (orientation) {
    case 1:
      for (x = startX; x < image.height * scale + startX; x += scale) {
        for (y = startY; y < image.width * scale + startY; y += scale) {
          for (k = 0; k < scale; k++) {
            for (l = 0; l < scale; l++) {
              LCD_SetPoint(y + k, x + l, image.data[i]);
            }
          }
          i++;
        }
      }
      break;
    case -1:
      for (x = startX; x < image.height * scale + startX; x += scale) {
        for (y = image.width * scale + startY; y > startY; y -= scale) {
          for (k = 0; k < scale; k++) {
            for (l = 0; l < scale; l++) {
              LCD_SetPoint(y + k, x + l, image.data[i]);
            }
          }
          i++;
        }
      }
      break;
    }
  }
}

//stampa l'interfaccia di gioco
void printBackground() {
	
  volatile int i = 0, x, y;

  LCD_DrawLine(9, 13, 228, 13, Black); 			//grandesu
  LCD_DrawLine(9, 13, 9, 306, Black); 			//grandesx
  LCD_DrawLine(9, 252, 228, 252, Black);		//mezzoorizz
  LCD_DrawLine(120, 252, 120, 306, Black); 	//mezzovert
  LCD_DrawLine(9, 306, 228, 306, Black); 		//grandegiu
  LCD_DrawLine(228, 13, 228, 306, Black); 	//grandedx
  GUI_Text(48, 272, (uint8_t * )"Meal", Black, White);
  GUI_Text(153, 272, (uint8_t * )"Snack", Black, White);
  GUI_Text(24, 40, (uint8_t * )"Happiness:", Black, White);
  printImage(60, 30, battery_black, 1, 1, 0);
  GUI_Text(140, 40, (uint8_t * )"Satiety:", Black, White);
  printImage(60, 150, battery_black, 1, 1, 0);
  GUI_Text(65, 16, (uint8_t * )"Age:", Black, White);
}

//stampa un rettangolo bianco alle coordinate richieste
void deleteImage(uint16_t startX, uint16_t startY, tImage image, int scale) {

  volatile int i = 0, x, y, k, l;

  for (x = startX; x < image.height * scale + startX; x += scale) {
    for (y = startY; y < image.width * scale + startY; y += scale) {
      for (k = 0; k < scale; k++) {
        for (l = 0; l < scale; l++) {
          LCD_SetPoint(y + k, x + l, White);
        }
      }
      i++;
    }
  }
}


void animation(uint8_t frame, char type) {
  switch (type) {
		case 'S': //snack animation
			switch (frame) {
				case 0:
					printImage(BillY, BillX, Bill_run2, -1, 2, 1);
					break;
				case 1:
					deleteImage(BillY, BillX, Bill_run2, 2);
					printImage(BillY, BillX + 30, Bill_run2, -1, 2, 1);
					break;
				case 2:
					deleteImage(BillY, BillX + 30, Bill_run2, 2);
					printImage(BillY, BillX + 60, Bill_eat, -1, 2, 1);
					break;
				case 3:
					printImage(BillY, BillX + 60, Bill_eat, -1, 2, 1);
					break;
			}
			break;
		case 'M': { //meal animation
			switch (frame) {
				case 0:
					printImage(BillY, BillX, Bill_run2, 1, 2, 1);
					break;
				case 1:
					deleteImage(BillY, BillX, Bill_run2, 2);
					printImage(BillY, BillX - 30, Bill_run2, 1, 2, 1);
					break;
				case 2:
					deleteImage(BillY, BillX - 30, Bill_run2, 2);
					printImage(BillY, BillX - 60, Bill_eat, 1, 2, 1);
					break;
				case 3:
					printImage(BillY, BillX - 60, Bill_eat, 1, 2, 1);
					break;
			}
			break;
		}
		case 'D': //death animation
			switch (frame) {
				case 0:
					deleteImage(BillY, BillX, dead, 2);
					printImage(BillY, BillX - 30, dead, 1, 2, 1);
					break;
				case 1:
					deleteImage(BillY, BillX - 30, dead, 2);
					printImage(BillY, BillX - 60, dead, 1, 2, 1);
					break;
				case 2:
					deleteImage(BillY, BillX - 60, dead, 2);
					printImage(BillY, BillX - 90, dead, 1, 2, 1);
					break;
				case 3:
					deleteImage(BillY, BillX - 90, dead, 2);
					printImage(BillY, BillX - 120, dead, 1, 2, 1);
					break;
				case 4:
					deleteImage(BillY, BillX - 120, dead, 2);
					printImage(BillY, BillX - 150, dead, 1, 2, 1);
					deleteImage(BillY, BillX - 150, dead, 2);
					break;
			}
			break;
		case 'C': { //cuddle animation
			if (frame % 2 == 0)
				printImage(BillY, BillX, cuddle1, 1, 2, 1);
			else
				printImage(BillY, BillX, cuddle2, 1, 2, 1);
			break;
		}
  }

}

/////////////////////////AGGIORNAMENTO DELLE STATS E CONTROLLO SUL GAME OVER


int decreaseSatiety(void) {
  satiety--;
  change_satiety(satiety);

  if (satiety == 0 && !lost) {
    GameOver();
    return 1;
  }
  return 0;
}

void increaseSatiety(void) {
  if (satiety < 7) {
    satiety++;
    change_satiety(satiety);
  }
}

int decreaseHappiness(void) {
  happiness--;
  change_happiness(happiness);

  if (happiness == 0 && !lost) {
    GameOver();
    return 1;
  }
  return 0;
}

void increaseHappiness(void) {
  if (happiness < 7) {
    happiness++;
    change_happiness(happiness);
  }
}


//////////////////////////STAMPA DELLE STATS AGGIORNATE


void change_satiety(uint8_t new_amount) {

  int i;

  for (i = 0; i < new_amount; i++) {
    LCD_DrawLine(satietyOriginX + (5 * i), satietyOriginY, satietyOriginX + (5 * i), satietyOriginY + 15, Black);
    LCD_DrawLine(satietyOriginX + (5 * i) + 1, satietyOriginY, satietyOriginX + (5 * i) + 1, satietyOriginY + 15, Black);
    LCD_DrawLine(satietyOriginX + (5 * i) + 2, satietyOriginY, satietyOriginX + (5 * i) + 2, satietyOriginY + 15, Black);
    LCD_DrawLine(satietyOriginX + (5 * i) + 3, satietyOriginY, satietyOriginX + (5 * i) + 3, satietyOriginY + 15, Black);
  }
  for (; i < MAX_BATTERY; i++) {
    LCD_DrawLine(satietyOriginX + (5 * i), satietyOriginY, satietyOriginX + (5 * i), satietyOriginY + 15, White);
    LCD_DrawLine(satietyOriginX + (5 * i) + 1, satietyOriginY, satietyOriginX + (5 * i) + 1, satietyOriginY + 15, White);
    LCD_DrawLine(satietyOriginX + (5 * i) + 2, satietyOriginY, satietyOriginX + (5 * i) + 2, satietyOriginY + 15, White);
    LCD_DrawLine(satietyOriginX + (5 * i) + 3, satietyOriginY, satietyOriginX + (5 * i) + 3, satietyOriginY + 15, White);
  }

}

void change_happiness(uint8_t new_amount) {

  int i;

  for (i = 0; i < new_amount; i++) {
    LCD_DrawLine(happinessOriginX + (5 * i), happinessOriginY, happinessOriginX + (5 * i), happinessOriginY + 15, Black);
    LCD_DrawLine(happinessOriginX + (5 * i) + 1, happinessOriginY, happinessOriginX + (5 * i) + 1, happinessOriginY + 15, Black);
    LCD_DrawLine(happinessOriginX + (5 * i) + 2, happinessOriginY, happinessOriginX + (5 * i) + 2, happinessOriginY + 15, Black);
    LCD_DrawLine(happinessOriginX + (5 * i) + 3, happinessOriginY, happinessOriginX + (5 * i) + 3, happinessOriginY + 15, Black);
  }
  for (; i < MAX_BATTERY; i++) {
    LCD_DrawLine(happinessOriginX + (5 * i), happinessOriginY, happinessOriginX + (5 * i), happinessOriginY + 15, White);
    LCD_DrawLine(happinessOriginX + (5 * i) + 1, happinessOriginY, happinessOriginX + (5 * i) + 1, happinessOriginY + 15, White);
    LCD_DrawLine(happinessOriginX + (5 * i) + 2, happinessOriginY, happinessOriginX + (5 * i) + 2, happinessOriginY + 15, White);
    LCD_DrawLine(happinessOriginX + (5 * i) + 3, happinessOriginY, happinessOriginX + (5 * i) + 3, happinessOriginY + 15, White);
  }

}

//HANDLER GAME OVER
void GameOver() {
  lost = 1;
  deleteImage(BillY, BillX, Bill_idle1, 2);
  printImage(BillY, BillX, dead, 1, 2, 1);
  disable_RIT();
  play_song(death);
  enable_timer(0);

}


// STAMPA VOLUME SPEAKER AGGIORNATO
void print_volume(uint8_t new_level) {
	
  int i;
	
  printImage(2, 2, speaker, 1, 1, 1);
  for (i = 0; i < new_level && i < 4; i++) {
    LCD_DrawLine(volumeOriginX + (3 * i), volumeOriginY, volumeOriginX + (3 * i), volumeOriginY + 8, Black);
    LCD_DrawLine(volumeOriginX + (3 * i) + 1, volumeOriginY, volumeOriginX + (3 * i) + 1, volumeOriginY + 8, Black);
  }
  for (; i < 4; i++) {
    LCD_DrawLine(volumeOriginX + (3 * i), volumeOriginY, volumeOriginX + (3 * i), volumeOriginY + 8, White);
    LCD_DrawLine(volumeOriginX + (3 * i) + 1, volumeOriginY, volumeOriginX + (3 * i) + 1, volumeOriginY + 8, White);
  }
	
}
