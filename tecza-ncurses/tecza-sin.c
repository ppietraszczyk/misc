#include <ncurses.h>
//#include <ncurses/ncurses.h>
//#include <ncursesw/ncurses.h>
#include <math.h>
#include <unistd.h>

#define PI 3.14159265358979323846

int main()
{
    initscr();
    curs_set(0); // ukryj migający kursor

    if (has_colors()) {
        start_color();
        // 7 osobnych par kolorów (ID od 1 do 7)
        init_pair(1, COLOR_RED,     COLOR_BLACK);
        init_pair(2, COLOR_YELLOW,  COLOR_BLACK);
        init_pair(3, COLOR_GREEN,   COLOR_BLACK);
        init_pair(4, COLOR_CYAN,    COLOR_BLACK);
        init_pair(5, COLOR_BLUE,    COLOR_BLACK);
        init_pair(6, COLOR_MAGENTA, COLOR_BLACK);
        init_pair(7, COLOR_WHITE,   COLOR_BLACK);
    }

    const int layers = 7;
    int centerX = 5;          // margines od lewej
    int centerY = 25;         // podstawa tęczy
    int step = 80;           // szerokość łuku
    double amplituda = 18.0;  // dodatnia wartość wygina łuk w górę

    for (int i = 0; i <= step; i++) {
        // 1. Obliczenie kąta w radianach od 0 do PI
        double angle = ((double)i / step) * PI;

        // 2. Obliczenie wysokości Y
        double y = amplituda * sin(angle);

        for (int layer = 0; layer < layers; layer++)
        {
            int drawX = centerX + i;
            // Przesunięcie o 'layer' w dół dla każdego kolejnego koloru
            int drawY = centerY - (int)y + layer;

            int pairId = layer + 1;

            attron(COLOR_PAIR(pairId) | A_BOLD);
            mvprintw(drawY, drawX, "#");
            attroff(COLOR_PAIR(pairId) | A_BOLD);
        }
        refresh();      // odśwież ekran po każdej kolumnie
        usleep(100000); // 0.1 sekundy
    }
    getch();   // czekaj
    endwin();  // przywróć normalny terminal

    return 0;
}
