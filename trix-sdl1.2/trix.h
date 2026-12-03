/* trix
 * 'gierka z wojska'
 * oryginał: 2005-12-27
 * poprawki: 2026-12-03
 * istnieje wersja preportowana na SDL2
 * © Przemysław R. Pietraszczyk
 * licencja: MIT
 */

#ifndef TRIX_H
#define TRIX_H

#include <errno.h>
#include <fcntl.h>
#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <limits.h>
#include <string.h>
#include <time.h>

#include <SDL/SDL.h>
#include <SDL/SDL_ttf.h>
#include <SDL/SDL_image.h>
//#include <windows.h>

#define NAMEFONT "ZapfHumanist.ttf"
#define FONTSIZE 25

#define FIELD_SIZE 20

#define HISCORES_FILE "hiscores"
#define CATALOGUE "./img/bg/catalogue.txt"
#define BG_DIR "./img/bg/"

#define N_PIC 6      // ilosc zdjec tla

#define START_GAME 1
#define HISCORES 2
#define QUIT_GAME 3
#define ABOUT 4
#define OPTIONS 5
// #define GAME_OVER 6


#define Y_START 200 // 100
#define Y_HISCORES 250 // 150
#define Y_OPTIONS 300
#define Y_ABOUT 350

#define X_CENTER(w)  (230-w/2)


extern SDL_Rect source, dest;

extern char * hifile;		// path do hiscore

struct tab {
   char name[20];
   int score;
};

struct FIELD{
   SDL_Surface * type;
   int status;          //  0:brak statusu 2:stoi -1:opada 1:znika lub wybucha
};

#define DROP -1      // opada
#define FADE 1       // element zanika
#define STAND 2      // stoi
#define WALL 3       // murek


/* struktura przechowuje pozycje kasowanych elementow */
struct ghost {
   int x, y;
};

/* struktura przechowujaca dane o danym poziomie */
struct data_levels {
   int max;          // zakres liczb losowych
   int drop;         // flaga zrzutu
   int wall;         // 1: ustawiony murek na dnie studni 0; brak murka
};


SDL_Rect set_rect(int x, int y, int w, int h);
Uint32 getpixel(SDL_Surface *surface, int x, int y);

#endif
