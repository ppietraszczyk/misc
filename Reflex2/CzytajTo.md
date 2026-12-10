Reflex2 to druga wersja aplikacji do badań zdolności motorycznych.
Jest zbudowana w oparciu o bibliotekę widżetów Qt5 a sam projekt buduje
 się za pomocą cmake/ninja. W przypadku MSYS2, najlepiej zainstalować
  Qt5 w postaci pakietu static.
* Bodźcem do napisania aplikacji, była sugestia nieżyjącego 
już dr. Leszka Pępkowiaka, na temat ewentualnych potrzeb aplikacji 
do badań wśród pacjentów.

Obecny kod, bazuje na wersji  z 31 lipca 2022 r. plus poprawki w postaci:
* Zakomentowania ‘#include <bits/stdc++.h>’ w pliku nagłówkowym 
patient.h – gdyż powodowało to konflikty
* Nowe  wersje metod: ‘void HTML::row_sum(int row, bool google)’ 
oraz ‘void HTML::row_average(int row, bool google)’ – ponieważ 
znajdowały się tam błędy które źle wyświetlały wyniki dla sum oraz średnich.
* Rozbudowa pliku CmakeLists.txt o wersję dla Windows
* Zmiana z własnego przeliczania liczb po przecinku, na Locales z systemu,
za pośrednictwem biblioteki Qt5
