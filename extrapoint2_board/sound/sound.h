#ifndef MUSIC_H
#define MUSIC_H
#include <stdint.h>

//Default: 1.65
#define SPEEDUP 1.3
#define TIMERSCALER 1
#define SECOND 0x17D7840 * TIMERSCALER
#define UPTICKS 1
#define TRUE 1
#define FALSE 0

typedef char BOOL;


static uint16_t SinTable[45] = {
    410, 467, 523, 576, 627, 673, 714, 749, 778,
    799, 813, 819, 817, 807, 789, 764, 732, 694, 
    650, 602, 550, 495, 438, 381, 324, 270, 217,
    169, 125, 87 , 55 , 30 , 12 , 2  , 0  , 6  ,   
    20 , 41 , 70 , 105, 146, 193, 243, 297, 353
};


typedef enum note_durations
{
	time_semibiscroma = (unsigned int)(SECOND * SPEEDUP / 64.0f + 0.5), // 1/128
	time_biscroma = (unsigned int)(SECOND * SPEEDUP / 32.0f + 0.5), // 1/64
	time_semicroma = (unsigned int)(SECOND * SPEEDUP / 16.0f + 0.5), // 1/32
	time_croma = (unsigned int)(SECOND * SPEEDUP / 8.0f + 0.5), // 1/16
	time_semiminima = (unsigned int)(SECOND * SPEEDUP / 4.0f + 0.5), // 1/4
	time_minima = (unsigned int)(SECOND * SPEEDUP / 2.0f + 0.5), // 1/2
	time_semibreve = (unsigned int)(SECOND * SPEEDUP + 0.5), // 1
} NOTE_DURATION;

typedef enum frequencies
{
	a2b = 5351,	// 103Hz	k=5351 a2b
	b2 = 4500,	// 123Hz	k=4500 b2
	c3b = 4370,	// 127Hz	k)4370 c3b
	c3 = 4240,	// 131Hz	k=4240 c3
	d3 = 3779,	// 147Hz	k=3779 d3
	e3 = 3367,	// 165Hz	k=3367 e3
	f3 = 3175,	// 175Hz	k=3175 f3
	fd3 = 3000,	// 185Hz	k=3000 fd3																	
	g3 = 2834,	// 196Hz	k=2834 g3
	a3b = 2670, // 208Hz  k=2670 a4b
	a3 = 2525,	// 220Hz	k=2525 a3
	b3 = 2249,	// 247Hz	k=2249 b3
	c4 = 2120,	// 262Hz	k=2120 c4
	d4 = 1890,	// 294Hz	k=1890 d4
	e4 = 1684,	// 330Hz	k=1684 e4
	f4 = 1592,	// 349Hz	k=1592 f4
	g4 = 1417,	// 392Hz	k=1417 g4
	fd4 = 1500,	// 370Hz	k=1500 fd3															
	g4b = 1321, // 415Hz  k=1321 g4b 
	a4 = 1263,	// 440Hz	k=1263 a4
	b4 = 1125,	// 494Hz	k=1125 b4
	c5 = 1062, 	// 523Hz	k=1062 c5
	d5 = 964, 	// 576Hz	k=964 d5
	e5 = 843, 	// 659Hz	k=843 e5
	g5 = 709, 	// 784Hz	k=709 g5
	b5 = 562, 	// 987Hz	k=709 b5
	f5 = 795, 	// 698Hz	k=795 f5
	db5 = 1021, // 544Hz  k=1021 db5
	bb4 = 1215,	// 457Hz	k=1215 bb4
	gb5 = 750,	// 740Hz	k=750 gb5
	eb5 = 893,	// 622Hz	k=893 eb5
	ab4 = 1338,	// 415Hz	k=1338 ab4
	ab5 = 669,	// 830Hz	k=669 ab5
	c6 = 531,		// 1046Hz	k=531 c6
	b6 = 285,		// 1975Hz	k=285 b6
	d6 = 473,		// 1174Hz	k=473 d6
	db6= 501,		// 1108Hz	k=501 d6
	bb5= 596,		// 932Hz	k=596 d6
	pause = 0		// DO NOT SOUND
} FREQUENCY;

typedef struct{
	FREQUENCY freq;
	NOTE_DURATION duration;
} NOTE;

typedef struct song{
	 NOTE *notes;
	int n_notes;
}SONG;


void playNote(NOTE note);
BOOL isNotePlaying(void);
void play_song(SONG song);

static NOTE zelda_notes[] = 
{
{g5, time_croma},
{gb5, time_croma},
{eb5, time_croma},
{a4, time_croma},
{ab4, time_croma},
{e5, time_croma},
{ab5, time_croma},
{c6, time_croma},
};

static NOTE lvlup_notes[] = {
{f5, time_croma},
{e5, time_croma},
{g5, time_croma},
{b5, time_croma},
};

static NOTE click_notes[] = {
{f5, time_croma}
};

static NOTE death_notes[] = {
{d6, time_croma},
{db6, time_croma},
{c6, time_croma},
{bb5, time_semiminima},
{b5, time_croma},
{b4, time_croma}
};

static SONG lvlup={lvlup_notes,4};
static SONG zelda={zelda_notes,8};
static SONG death={death_notes,6};
static SONG click={click_notes,1};

#endif
/* EOF */
