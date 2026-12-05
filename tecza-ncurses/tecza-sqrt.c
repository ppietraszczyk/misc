#include <ncurses.h>
//#include <ncurses/ncurses.h>
//#include <ncursesw/ncurses.h>
#include <math.h>
#include <unistd.h>

int main()
{
    initscr();
    curs_set(0); // anty migający kursor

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
    int centerX = 40;
    int centerY = 25;
    int radius = 20;

    for (int x = -radius; x <= radius; x++)
    {
        for (int layer = 0; layer < layers; layer++)
        {
            int r = radius - layer;
            if (r * r - x * x < 0) continue;

            int y = (int)sqrt((double)(r * r - x * x));

            int drawX = centerX + x;
            int drawY = centerY - y;

            int pairId = layer + 1; // pary od 1 do 7

            attron(COLOR_PAIR(pairId) | A_BOLD); // włącz kolor
            mvprintw(drawY, drawX, "#");        // narysuj
            attroff(COLOR_PAIR(pairId) | A_BOLD);// wyłącz kolor
        }

        refresh();      // odśwież ekran po każdej kolumnie
        usleep(100000); // 0.1 sekundy
    }

    getch();  // czekaj na klawisz
    endwin(); // przywróć normalny terminal przed wyjściem!

    return 0;
}
