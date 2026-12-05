#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define WIDTH 640
#define HEIGHT 480

int main() {
    // 1. Alokacja pamięci na obraz (WIDTH x HEIGHT, po 3 bajty RGB na piksel)
    // calloc zeruje pamięć, dzięki czemu tło będzie idealnie czarne (0, 0, 0)
    unsigned char *image = (unsigned char *)calloc(WIDTH * HEIGHT * 3, sizeof(unsigned char));
    if (image == NULL) {
        perror("Błąd alokacji pamięci");
        return 1;
    }

    // Parametry tęczy dopasowane do rozdzielczości 640x480
    int marginX = 40;               // margines od lewej i prawej
    int arcWidth = WIDTH - 2 * marginX; // szerokość łuku (560 px)
    int baseY = 400;                // podstawa tęczy (od góry ekranu)
    double amplituda = 280.0;       // wysokość łuku w pikselach
    int thickness = 60;             // grubość całej tęczy w pikselach

    // 2. Rysowanie tęczy do bufora w pamięci
    for (int i = 0; i <= arcWidth; i++) {
        // Kąt od 0 do PI dla wygięcia w łuk
        double angle = ((double)i / arcWidth) * PI;
        double yOffset = amplituda * sin(angle);

        int drawX = marginX + i;
        int topY = baseY - (int)yOffset;

        // Rysujemy grubość tęczy w dół dla każdego punktu łuku
        for (int layer = 0; layer < thickness; layer++) {
            int drawY = topY + layer;

            // Sprawdzenie, czy nie wychodzimy poza granice obrazu
            if (drawX >= 0 && drawX < WIDTH && drawY >= 0 && drawY < HEIGHT) {
                // Obliczanie koloru na podstawie warstwy (przejście przez spektrum)
                // Mnożnik ~4.5 daje pełne spektrum od czerwieni do fioletu
                double phase = ((double)layer / thickness) * 5.6; // 4.5

                unsigned char r = (unsigned char)((sin(phase + 1.5) + 1.0) * 127.5);
                unsigned char g = (unsigned char)((sin(phase - 0.5) + 1.0) * 127.5);
                unsigned char b = (unsigned char)((sin(phase - 2.5) + 1.0) * 127.5);

                // Obliczenie indeksu w jednowymiarowej tablicy pikseli
                int index = (drawY * WIDTH + drawX) * 3;
                image[index]     = r;
                image[index + 1] = g;
                image[index + 2] = b;
            }
        }
    }

    // 3. Zapis gotowego bufora do pliku PPM (format binarny P6)
    FILE *fp = fopen("tecza-sin-ppm.ppm", "wb");
    if (fp == NULL) {
        perror("Nie można otworzyć pliku do zapisu");
        free(image);
        return 1;
    }

    fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
    fwrite(image, 1, WIDTH * HEIGHT * 3, fp);

    // 4. Sprzątanie
    fclose(fp);
    free(image);

    printf("Wygenerowano plik tecza.ppm!\n");
    return 0;
}
