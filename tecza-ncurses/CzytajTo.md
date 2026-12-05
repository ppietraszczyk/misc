Mikro projekt na podstawie 'Cpp55' użytkownika Githuba Grzkas 
pochodzącego z https://github.com/grzkas/Misc. Przeportowane na NCurses.
W podsystemie MSYS 2.0 należy podmienić dołączanie pliku nagłówkoewgo 
na '#include <ncurses/ncurses.h>'

# tecza-sqrt.c
* Oryginalny plik nawiązywał do funkcji 'sqrt'

# tecza-sin.c
* Rozwinięcie to zamiana 'sqrt' na funkcję 'sin', do obliczania 
wysokości tęczy.

# tecza-sin-ppm.c
* Wersja bez ncurses, z eksportem wyniku do pliku ppm.

# tecza-sin-ppm-hue.c
* Program iteruje po wszystkich pikselach obrazu, dodatkowo konwertuje 
odcienie z modelu HSV na RGB. Wynik eksportowany jest do pliku ppm.
