#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 640
#define HEIGHT 480

// Konwersja odcienia (H: 0.0 - 360.0) na czyste, nasycone RGB
void hue_to_rgb(double h, unsigned char *r, unsigned char *g, unsigned char *b) {
    double c = 1.0;
    double x = c * (1.0 - fabs(fmod(h / 60.0, 2.0) - 1.0));
    double r1 = 0, g1 = 0, b1 = 0;

    if (h >= 0 && h < 60) {
        r1 = c; g1 = x; b1 = 0;
    } else if (h >= 60 && h < 120) {
        r1 = x; g1 = c; b1 = 0;
    } else if (h >= 120 && h < 180) {
        r1 = 0; g1 = c; b1 = x;
    } else if (h >= 180 && h < 240) {
        r1 = 0; g1 = x; b1 = c;
    } else if (h >= 240 && h < 300) {
        r1 = x; g1 = 0; b1 = c;
    } else {
        r1 = c; g1 = 0; b1 = x;
    }

    *r = (unsigned char)(r1 * 255.0);
    *g = (unsigned char)(g1 * 255.0);
    *b = (unsigned char)(b1 * 255.0);
}

int main() {
    unsigned char *image = (unsigned char *)calloc(WIDTH * HEIGHT * 3, sizeof(unsigned char));
    if (image == NULL) {
        perror("Błąd alokacji pamięci");
        return 1;
    }

    // Parametry łuku opartego na okręgu
    double centerX = WIDTH / 2.0;   // Środek łuku w poziomie (320 px)
    double baseY = 420.0;           // Linia podstawy tęczy
    double outerRadius = 280.0;     // Promień zewnętrznej krawędzi (czerwień)
    double thickness = 70.0;        // Stała grubość całej tęczy
    double innerRadius = outerRadius - thickness; // Promień wewnętrznej krawędzi (fiolet)

    // Iterujemy po każdym pikselu obrazu
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            // Rysujemy tylko powyżej linii podstawy
            if (y <= baseY) {
                double dx = x - centerX;
                double dy = y - baseY;

                // Odległość piksela od środka okręgu
                double dist = sqrt(dx * dx + dy * dy);

                // Sprawdzamy, czy piksel leży wewnątrz pierścienia tęczy
                if (dist >= innerRadius && dist <= outerRadius) {
                    // Normalizacja pozycji w poprzek tęczy:
                    // t = 0.0 na zewnętrznej krawędzi (czerwień)
                    // t = 1.0 na wewnętrznej krawędzi (fiolet)
                    double t = (outerRadius - dist) / thickness;

                    // Rozciągnięcie dla wyraźniejszej czerwieni/pomarańczu i zatrzymanie na fiolecie
                    double hue = pow(t, 1.15) * 285.0;

                    unsigned char r, g, b;
                    hue_to_rgb(hue, &r, &g, &b);

                    int index = (y * WIDTH + x) * 3;
                    image[index]     = r;
                    image[index + 1] = g;
                    image[index + 2] = b;
                }
            }
        }
    }

    FILE *fp = fopen("tecza-stala-grubosc.ppm", "wb");
    if (fp == NULL) {
        perror("Nie można otworzyć pliku do zapisu");
        free(image);
        return 1;
    }

    fprintf(fp, "P6\n%d %d\n255\n", WIDTH, HEIGHT);
    fwrite(image, 1, WIDTH * HEIGHT * 3, fp);

    fclose(fp);
    free(image);

    printf("Wygenerowano plik tecza-stala-grubosc.ppm!\n");
    return 0;
}
