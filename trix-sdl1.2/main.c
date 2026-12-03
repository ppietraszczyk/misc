#include "trix.h"
#include <sys/stat.h> // mkdir

#include "./img/banner.xpm"

SDL_Surface * block[8];
SDL_Surface * explode;
SDL_Surface * bomb;
SDL_Surface * wall;
SDL_Surface * smoke;

SDL_Surface * net;
SDL_Surface * banner;
SDL_Surface * bg;
SDL_Surface * screen;
TTF_Font* font;

int use_net;        // zmienna wyswietlania siatki
int start_level;    // start gry od poziomu ...
int score;
int bonus;

int menu();
void options (void);
void about (void);
void hiscores(void);

struct tab tab_hiscores[5];
struct FIELD field[23][26];
char catalogue[N_PIC][40]; // tla

// game.c
extern void start_game(void);

SDL_Rect set_rect(int x, int y, int w, int h)
{
	SDL_Rect rect;
	rect.x = x;
	rect.y = y;
	rect.w = w;
	rect.h = h;
	return rect;
}

Uint32 getpixel(SDL_Surface *surface, int x, int y) 
{
	int bpp = surface->format->BytesPerPixel;
	/* Here p is the address to the pixel we want to retrieve */
	Uint8 *p = (Uint8 *)surface->pixels + y * surface->pitch + x * bpp;
            
	switch(bpp) {
		case 1:
			return *p;
		case 2:
			return *(Uint16 *)p;
		case 3:
			if(SDL_BYTEORDER == SDL_BIG_ENDIAN)
				return p[0] << 16 | p[1] << 8 | p[2];
			else
				return p[0] | p[1] << 8 | p[2] << 16;
		case 4:
			return *(Uint32 *)p;
		default:
			return 0;
	}
}

void putpixel(SDL_Surface *surface, int x, int y, Uint8 R, Uint8 G, Uint8 B)
{ 
    Uint8 *p = (Uint8 *)surface->pixels + y * surface->pitch + x * 
               surface->format->BytesPerPixel;
    if(SDL_BYTEORDER == SDL_BIG_ENDIAN) 
    {
       p[0] = R; 
       p[1] = G; 
       p[2] = B; 
    } 
    else 
    {
       p[0] = B; 
       p[1] = G; 
       p[2] = R; 
    }
}

void create_net (void) {
   
   SDL_Rect destrect;
   int i, j;
   
   net = SDL_CreateRGBSurface(SDL_SWSURFACE,screen->w,screen->h,16,0,0,0,0);   

   destrect = set_rect(0, 0, net->w, net->h);
   SDL_FillRect(net,&destrect, SDL_MapRGB(net->format,255,255,255));
   
   SDL_SetColorKey(net,SDL_SRCCOLORKEY,getpixel(net,0,0));

   /* tworzy kolumny */
   for (i=20; i<460; i+=20) 
      for (j=40; j<560; j += 3) 
         putpixel(net, i, j, 175, 175, 175);
 
   /* tworzy wiersze */
   for (j=40; j<560; j+=20)
      for (i=0; i<460; i += 3)
         putpixel(net, i, j, 175, 175, 175);
      
}

/* drukuje informacje */
void print_inscription(char * buffor, int desx, int desy) {

   SDL_Rect srcrect, destrect;
   SDL_Color bgcolor;
   SDL_Color fgcolor;
   SDL_Surface * image;

   fgcolor.r = 255;
   fgcolor.b = 255;
   fgcolor.g = 255;
   bgcolor.r = 0;
   bgcolor.g = 0;
   bgcolor.b = 0;  
   
   image = TTF_RenderUTF8_Shaded(font,buffor,fgcolor, bgcolor);  

   SDL_SetColorKey(image,SDL_SRCCOLORKEY,getpixel(image,0,0));

   destrect = set_rect(desx, desy, image->w, image->h);
   srcrect = set_rect(0,0,image->w, image->h);
   SDL_BlitSurface(image,&srcrect,screen,&destrect);
   SDL_FreeSurface(image);
}

void draw_text (int x, int y, SDL_Surface * image) {

   SDL_Rect srcrect, destrect;
  
   SDL_SetColorKey(image,SDL_SRCCOLORKEY,getpixel(image,0,0));
   
   destrect = set_rect(x, y, image->w, image->h);
   srcrect = set_rect(0,0,image->w, image->h);
   SDL_BlitSurface(image,&srcrect,screen,&destrect);	
}

SDL_Surface * prepare_text(int r, int b, int g, char *buffer) {
   
   SDL_Surface* image;
   SDL_Color bgcolor;
   SDL_Color fgcolor;

   fgcolor.r = r;
   fgcolor.b = b;
   fgcolor.g = g;
   bgcolor.r = 0;
   bgcolor.g = 0;
   bgcolor.b = 0;
   
   return TTF_RenderUTF8_Shaded(font,buffer,fgcolor, bgcolor);
}

void load_banner() {
 
   banner=IMG_ReadXPMFromArray(banner_xpm);
   if(!banner) {
      printf("IMG_ReadXPMFromArray: %s\n", IMG_GetError());
      exit(1);
   }
}

/* odczytuje plik z wynikami i umieszcza dane w strukturze */
void load_hiscores_from_file(void) {
   
   FILE *fp;
   int j;
  
 	if((fp = fopen(HISCORES_FILE,"r")) == NULL) {
		printf("\nCannot read from file %s\n", HISCORES_FILE);
      exit (1);
	}   
   for (j = 0; j < 5; ++j)
      fscanf(fp,"%s %d", &tab_hiscores[j].name, &tab_hiscores[j].score);
   fclose(fp);  
}
   
void save_hiscores_to_file (void) {
     
   FILE *fp;
   int j; 
    
  	if((fp = fopen(HISCORES_FILE,"w")) == NULL) {
		printf("\nCannot write to file %s\n", HISCORES_FILE);
      exit (1);
	}  
   for (j = 0; j < 5; ++j)
      fprintf(fp,"%s %d\n", tab_hiscores[j].name, tab_hiscores[j].score);
   fclose(fp); 
}  

void load_catalogue(void) {
   
   FILE *fp;
   int j;
  
 	if((fp = fopen(CATALOGUE,"r")) == NULL) {
		printf("\nCannot read from file %s\n", CATALOGUE);
      exit (1);
	}   
   for (j = 0; j < N_PIC; ++j)
      fscanf(fp,"%s", &catalogue[j]);
   fclose(fp);  

}   

void load_background(int n) {
   
   char buffor[256];
   
   sprintf(buffor, "%s%s", BG_DIR, catalogue[n]);
   
   SDL_FreeSurface(bg);
   
   if ((bg = IMG_Load(buffor)) == NULL) {
		fprintf(stdout,"Cannot load icon bitmap: %s\n", IMG_GetError ());
		exit(1);
   }
}

void load_settings(void) {

   FILE *fp;
   char line[256];
   char * p;
   
   if ((fp = fopen("settings","r"))==NULL) {
      printf ("Nie mozna otworzyc pliku: settings\n");

      start_level = 1;
      net = 0;
   } 
   if (fp) {
      while((fgets(line, 256 , fp)) != NULL) {
         if (!strncmp(line, "start", 5)) {
            p = strrchr(line, ' ');
            printf (" start: %d\n", atoi(p));
            start_level = atoi(p);
         }
         else if (!strncmp(line, "net", 3)) {
            p = strrchr(line, ' ');
            printf (" net: %d\n", atoi(p));
            use_net = atoi(p);
         }
      }
     fclose(fp); 
   }
}

void save_settings(void) {
   
  FILE *fp;
    
  	if((fp = fopen("settings","w")) == NULL) {
		printf("\nNie moge zapisac pliku: settings");
      exit (1);
	}  

   fprintf(fp, "start %d\n", start_level);
   fprintf(fp, "net %d\n", use_net);
   
   fclose(fp);    
}

void load_bitmaps(void) {
   
	int i;
	SDL_Rect srcrect, destrect;
	SDL_Color bgcolor;
    SDL_Color fgcolor;
    SDL_Surface* icons;

	fgcolor.r = 255;
	fgcolor.g = 255;
	fgcolor.b = 255;
	bgcolor.r = 0;
	bgcolor.g = 0;
	bgcolor.b = 0;  

  
    

                                
	destrect = set_rect(0,0,FIELD_SIZE,FIELD_SIZE);
	
	if((icons = SDL_LoadBMP("./img/icons.bmp")) == NULL) {
		fprintf(stdout,"Cannot load icon bitmap: %s\n", SDL_GetError ());
		exit(1);
	}

   /* przestrzen dla klockow */
   for (i=0; i < 8;++i) {
	  block[i] = SDL_CreateRGBSurface(SDL_SWSURFACE,FIELD_SIZE,FIELD_SIZE,16,0,0,0,0);
	  srcrect = set_rect(i*20,0,FIELD_SIZE,FIELD_SIZE);
	  SDL_BlitSurface(icons,&srcrect, block[i],&destrect);
   }
   
   
   /* przestrzen dla bomby */ 
	bomb = SDL_CreateRGBSurface(SDL_SWSURFACE,FIELD_SIZE,FIELD_SIZE,16,0,0,0,0);
	srcrect = set_rect(160,0,FIELD_SIZE,FIELD_SIZE);
	SDL_BlitSurface(icons,&srcrect, bomb,&destrect);
	/* ustawiamy kolor przezroczystosci */
	SDL_SetColorKey(bomb,SDL_SRCCOLORKEY,getpixel(bomb,0,0));

   /* przestrzen dla eksplozji */
	explode = SDL_CreateRGBSurface(SDL_SWSURFACE,FIELD_SIZE,FIELD_SIZE,16,0,0,0,0);
	srcrect = set_rect(180,0,FIELD_SIZE,FIELD_SIZE);
	SDL_BlitSurface(icons, &srcrect, explode, &destrect);
	/* ustawiamy kolor przezroczystosci */
	SDL_SetColorKey(explode,SDL_SRCCOLORKEY,getpixel(explode,0,0));


	wall = SDL_CreateRGBSurface(SDL_SWSURFACE,FIELD_SIZE,FIELD_SIZE,16,0,0,0,0);
	srcrect = set_rect(200,0,FIELD_SIZE,FIELD_SIZE);
	SDL_BlitSurface(icons, &srcrect, wall, &destrect);	
	
	/* przestrzen dla dymku */
	smoke = SDL_CreateRGBSurface(SDL_SWSURFACE,FIELD_SIZE,FIELD_SIZE,16,0,0,0,0);
	srcrect = set_rect(220,0,FIELD_SIZE,FIELD_SIZE);
	SDL_BlitSurface(icons, &srcrect, smoke, &destrect);
	/* ustawiamy kolor przezroczystosci */
	SDL_SetColorKey(smoke,SDL_SRCCOLORKEY,getpixel(smoke,0,0));

   SDL_FreeSurface(icons);
}

int main (int argc, char ** argv)
{
   int done = 0;
   
   if (SDL_Init (SDL_INIT_VIDEO | SDL_INIT_TIMER) < 0)
   {
      printf ("Nie mozna zainicjowac SDL: %s\n", SDL_GetError ());
      exit (1);
   }
   atexit (SDL_Quit); 
    
   screen = SDL_SetVideoMode (460, 560, 16, SDL_SWSURFACE | SDL_DOUBLEBUF);
   if (screen == NULL)
   {
      printf ("Nie mozna ustawic trybu 460x560x16: %s\n", SDL_GetError ());
      exit (2);
   }
   SDL_WM_SetCaption ("Trix", NULL);

   /* inicjalizacja fontow */
   if(TTF_Init()==-1) {
      printf("TTF_Init: %s\n", TTF_GetError());
   exit(2);
   }
   atexit (TTF_Quit);
   if((font = TTF_OpenFont(NAMEFONT,FONTSIZE)) == NULL) {
       printf("TTF_OpenFont: %s\n", TTF_GetError());
       exit(1);
	} 
     
   load_settings();
	
   load_hiscores_from_file();

   load_bitmaps();
   
   load_banner();
   
   load_catalogue();
   
   create_net();
   
   while(!done) {
      switch (menu()) {
         case START_GAME:
            start_game();
            printf ("start game\n");
            break;      
         case HISCORES:
            hiscores();
            printf ("hiscores\n");
            break;
         case OPTIONS:
            options();
            printf ("options\n");
            break;
         case ABOUT:
            about();
            printf ("about");
            break;
         case QUIT_GAME:
            done = 1;
            break;
      }  
   }   
}
