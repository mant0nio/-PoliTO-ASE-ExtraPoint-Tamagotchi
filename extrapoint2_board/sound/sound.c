#include "sound.h"
#include "../timer/timer.h"
#include "LPC17xx.h"
#include "../RIT/RIT.h"

volatile int currentNote = 0;
static int ticks = 0;

void playNote(NOTE note){
	
	if(note.freq != pause){
		reset_timer(2);
		init_timer(2, note.freq);
		enable_timer(2);
	}
	reset_timer(3);
	init_timer(3, note.duration);
	enable_timer(3);
}

BOOL isNotePlaying(void){
	return ((LPC_TIM2->TCR != 0) || (LPC_TIM3->TCR != 0));
}

void play_song(SONG song){
	
	while(currentNote < song.n_notes){
		if(!isNotePlaying()){
			++ticks;
			if(ticks == UPTICKS){
				ticks = 0;
				playNote(song.notes[currentNote++]);
			}
		}
}
	currentNote=0;
	return;
}


