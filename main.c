/**
 * @file main.c
 * @brief Punkt wejsciowy programu, interfejs uzytkownika i pobieranie danych.
 * @details Zawiera glowna petle programu sterujaca menu oraz funkcje sluzaca
 * do bezpiecznego pobierania tekstow z klawiatury.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "kontakt.h"

/**
 * @brief Pobiera wejscie uzytkownika i zabezpiecza przed przepelnieniem bufora wejscia.
 * @param bufor Tablica docelowa dla wczytanego tekstu.
 * @param rozmiar Maksymalny rozmiar tablicy docelowej.
 */
void wczytajTekst(char* bufor, int rozmiar) {
    // fgets czyta tekst do momentu napotkania nowej linii lub zapelnienia bufora
    if (fgets(bufor, rozmiar, stdin) != NULL) {
        size_t dlugosc = strlen(bufor);

        // Sprawdzamy, czy wczytano znak nowej linii (Enter)
        if (dlugosc > 0 && bufor[dlugosc - 1] == '\n') {
            // Zamieniamy Enter na znak konca tekstu, zeby nie psul formatowania w konsoli
            bufor[dlugosc - 1] = '\0';
        } else {
            // Jesli Entera nie bylo, uzytkownik wpisal za duzo znakow.
            // Ta petla wyciaga nadmiarowe znaki z bufora wejscia, czyszczac go.
            int znak;
            while ((znak = getchar()) != '\n' && znak != EOF);
        }
    }
}

/**
 * @brief Glowna funkcja programu.
 * @return 0 po poprawnym zakonczeniu dzialania.
 */
int main(void) {
    // Tworzymy nasza baze danych w pamieci
    Lista moja_baza = utworzListe();

    int opcja;
    char bufor[10];

    do {
        printf("\n*** KSIAZKA TELEFONICZNA ***\n");
        printf("1. Wyswietl kontakty\n");
        printf("2. Dodaj nowy kontakt\n");
        printf("0. Zakoncz program\n");
        printf("Wybierz opcje: ");

        // Wczytujemy numer opcji jako zwykly tekst
        wczytajTekst(bufor, sizeof(bufor));

        // Konwertujemy tekst na liczbe calkowita za pomoca strtol.
        // Dzieki temu wylapiemy błędy, gdy ktos wpisze litery zamiast cyfr.
        char *koniec_konwersji;
        opcja = (int)strtol(bufor, &koniec_konwersji, 10);

        // Jesli wpisano same litery lub np. "12a", uznajemy opcje za bledna (-1)
        if (koniec_konwersji == bufor || *koniec_konwersji != '\0') {
            opcja = -1;
        }

        switch (opcja) {
            case 1:
                wyswietlListe(&moja_baza);
                break;

            case 2: {
                Kontakt k;

                // Automatyczne ustalanie ID na podstawie ostatniego elementu na liscie
                k.id = (moja_baza.koniec == NULL) ? 1 : moja_baza.koniec->dane.id + 1;

                // Pobieramy poszczegolne pola od uzytkownika
                printf("Podaj imie: "); wczytajTekst(k.imie, sizeof(k.imie));
                printf("Podaj nazwisko: "); wczytajTekst(k.nazwisko, sizeof(k.nazwisko));
                printf("Podaj telefon: "); wczytajTekst(k.telefon, sizeof(k.telefon));
                printf("Podaj ulice: "); wczytajTekst(k.adres.ulica, sizeof(k.adres.ulica));
                printf("Podaj nr domu/mieszkania: "); wczytajTekst(k.adres.numer_domu, sizeof(k.adres.numer_domu));
                printf("Podaj kod pocztowy: "); wczytajTekst(k.adres.kod_pocztowy, sizeof(k.adres.kod_pocztowy));
                printf("Podaj miasto: "); wczytajTekst(k.adres.miasto, sizeof(k.adres.miasto));

                // Przekazujemy gotowa strukture do funkcji przypinajacej ja do listy
                dodajKontakt(&moja_baza, k);
                printf("Kontakt zostal dodany.\n");
                break;
            }

            case 0:
                printf("Zamykanie programu...\n");
                break;

            default:
                printf("Nieprawidlowa opcja. Sprobuj ponownie.\n");
        }
    } while (opcja != 0);

    // KRYTYCZNE: Zwalnianie pamieci RAM (uzycie funkcji free)
    // dla wszystkich wezlow listy przed wyjsciem z programu.
    wyczyscListe(&moja_baza);

    return 0;
}