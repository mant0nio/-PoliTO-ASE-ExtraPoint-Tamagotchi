//enum GameStatus{ Started, Lost};
#include "LPC17xx.h"
#include "../GLCD/sprites.h"
void startGame(void);
void printImage(uint16_t startX, uint16_t startY, tImage image, int orientation,int scale,int transparent);
void deleteImage(uint16_t startX, uint16_t startY, tImage image,int scale);
void printBackground(void);
void animation(uint8_t frame,char type);
int decreaseSatiety(void);
void increaseSatiety(void);
int decreaseHappiness(void);
void increaseHappiness(void);
void print_volume(uint8_t new_level);
