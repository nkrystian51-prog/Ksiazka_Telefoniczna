/**
 * @file lista.c
 * @brief Implementacja operacji na dynamicznej liscie wiazanej.
 * @details Plik zawiera funkcje odpowiedzialne za alokacje pamieci, dodawanie elementow
 * oraz zwalnianie zasobow na koncu dzialania programu.
 */

#include <stdio.h>
#include <stdlib.h>
#include "kontakt.h"

/**
 * @brief Inicjalizuje nowa, pusta liste.
 * @return Gotowa struktura Lista z wyzerowanymi wskaznikami.
 */
Lista utworzListe() {
    Lista nowa_lista;
    nowa_lista.poczatek = NULL; // Na starcie lista jest pusta, brak poczatku
    nowa_lista.koniec = NULL;   // Brak tez konca
    nowa_lista.rozmiar = 0;
    return nowa_lista;
}

/**
 * @brief Alokuje pamiec i dodaje nowy kontakt na koniec listy.
 * @param lista Wskaznik na glowna liste.
 * @param nowy_kontakt Struktura zawierajaca dane do dodania.
 */
void dodajKontakt(Lista* lista, Kontakt nowy_kontakt) {
    // Prosimy system operacyjny o przydzielenie pamieci dla jednego wezla
    Wezel* nowy = (Wezel*)malloc(sizeof(Wezel));

    // Zawsze nalezy sprawdzic, czy alokacja sie powiodla
    if (nowy == NULL) {
        printf("Blad alokacji pamieci.\n");
        exit(-1);
    }

    // Wypelniamy nowy wezel danymi przekazanymi do funkcji
    nowy->dane = nowy_kontakt;
    nowy->nastepny = NULL;
    nowy->poprzedni = NULL;

    // Podpinamy wezel do listy
    if (lista->koniec == NULL) {
        // Przypadek 1: Lista byla zupelnie pusta
        lista->poczatek = nowy;
        lista->koniec = nowy;
    } else {
        // Przypadek 2: Lista miala juz elementy. Doczepiamy na koncu.
        lista->koniec->nastepny = nowy;  // Stary ostatni element wskazuje na nowy
        nowy->poprzedni = lista->koniec; // Nowy wskazuje w tyl na stary ostatni
        lista->koniec = nowy;            // Nowy element staje sie oficjalnym koncem listy
    }

    lista->rozmiar++;
}

/**
 * @brief Wypisuje sformatowana zawartosc listy w konsoli.
 * @param lista Wskaznik na liste przeznaczona do odczytu (uzyto const dla bezpieczenstwa).
 */
void wyswietlListe(const Lista* lista) {
    if (lista->poczatek == NULL) {
        printf("Lista kontaktow jest pusta.\n");
        return;
    }

    // Rozpoczynamy wedrowke od pierwszego wezla
    Wezel* obecny = lista->poczatek;

    printf("\nID | Imie i Nazwisko      | Telefon         | Miasto\n");
    printf("------------------------------------------------------\n");

    // Petla przechodzi przez kolejne wezly, az natrafi na NULL (koniec listy)
    while (obecny != NULL) {
        printf("%-2d | %-9s %-10s | %-15s | %-15s\n",
            obecny->dane.id,
            obecny->dane.imie,
            obecny->dane.nazwisko,
            obecny->dane.telefon,
            obecny->dane.adres.miasto);

        // Przeskok do nastepnego elementu
        obecny = obecny->nastepny;
    }
}

/**
 * @brief Iteruje przez cala liste i zwalnia zaalokowana pamiec.
 * @param lista Wskaznik na liste do skasowania.
 */
void wyczyscListe(Lista* lista) {
    Wezel* obecny = lista->poczatek;

    while (obecny != NULL) {
        // Zapisujemy adres nastepnika przed skasowaniem biezacego wezla
        Wezel* nastepny_wezel = obecny->nastepny;

        // Zwalniamy pamiec zajmowana przez wezel
        free(obecny);

        // Przesuwamy sie dalej
        obecny = nastepny_wezel;
    }

    // Resetujemy glowna strukture po usunieciu wszystkich elementow
    lista->poczatek = NULL;
    lista->koniec = NULL;
    lista->rozmiar = 0;
}