/**
 * @file kontakt.h
 * @brief Definicje struktur i prototypy funkcji dla ksiazki telefonicznej.
 * @details Plik naglowkowy zawierajacy definicje typow danych oraz deklaracje
 * funkcji operujacych na dynamicznej liscie dwukierunkowej.
 */

#ifndef KONTAKT_H
#define KONTAKT_H

/**
 * @struct Adres
 * @brief Struktura przechowujaca dane adresowe pojedynczego kontaktu.
 */
typedef struct {
    char ulica[50];         /**< Nazwa ulicy */
    char numer_domu[20];    /**< Numer domu i mieszkania */
    char kod_pocztowy[7];   /**< Kod pocztowy w formacie XX-XXX (wymaga 7 znakow ze wzgledu na zamek '\0') */
    char miasto[50];        /**< Nazwa miasta */
} Adres;

/**
 * @struct Kontakt
 * @brief Struktura grupujaca glowne dane osoby.
 */
typedef struct {
    int id;                 /**< Unikalny identyfikator wpisu */
    char nazwisko[50];      /**< Nazwisko osoby */
    char imie[50];          /**< Imie osoby */
    char telefon[15];       /**< Numer telefonu */
    Adres adres;            /**< Zagniezdżona struktura z danymi adresowymi */
} Kontakt;

/**
 * @struct Wezel
 * @brief Element dynamicznej listy dwukierunkowej.
 * @details Przechowuje dane kontaktu oraz wskazniki pozwalajace na nawigacje w obu kierunkach.
 */
typedef struct Wezel {
    Kontakt dane;              /**< Rzeczywiste dane przypisane do wezla */
    struct Wezel* nastepny;    /**< Wskaznik na nastepny element w liscie */
    struct Wezel* poprzedni;   /**< Wskaznik na poprzedni element w liscie */
} Wezel;

/**
 * @struct Lista
 * @brief Glowna struktura zarzadzajaca lista wiazana.
 */
typedef struct {
    Wezel* poczatek; /**< Wskaznik na pierwszy wezel (Glowa) */
    Wezel* koniec;   /**< Wskaznik na ostatni wezel (Ogon) */
    int rozmiar;     /**< Aktualna liczba wezlow w liscie */
} Lista;

// Deklaracje funkcji z pliku lista.c
Lista utworzListe();
void dodajKontakt(Lista* lista, Kontakt nowy_kontakt);
void wyswietlListe(const Lista* lista);
void wyczyscListe(Lista* lista);

// Deklaracja funkcji pomocniczej z pliku main.c
void wczytajTekst(char* bufor, int rozmiar);

#endif // KONTAKT_H