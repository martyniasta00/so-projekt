#pragma once
#include <cstdio>
#include <cstdlib>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/sem.h>
#include <sys/shm.h>

// Parametry do ftok()
const char SCIEZKA_KLUCZA[] = ".";
const char ID_KOLEJKA = 'Q';
const char ID_SEMAFORY = 'S';
const char ID_PAMIEC = 'M';

// Typy komunikatow w kolejce
const long MSG_GOTOWY = 1; // egzaminator zglasza gotowosc
const long MSG_ZGLOSZENIE = 2; // kandydat zglasza sie do dyrektora

// Tury
const int T1 = 5;
const int T2 = 15;

// Odstepy miedzy przybyciem kolejnych kandydatow (ms)
const int PRZERWA_MIN_MS = 500;
const int PRZERWA_MAX_MS = 2500;

// Decyzje Dyrektora (pola dane w odpowiedzi do kandydata)
const int DECYZJA_WPUSZCZONY = 1;
const int DECYZJA_NIEPELNOLETNI = 2;
const int DECYZJA_SPOZNIONY = 3;


// Wypisuje komunikat bledu systemowego (errno) i konczy proces
inline void blad(const char *msg) 
{
    perror(msg);
    exit(1);
}

struct Komunikat 
{
    long mtype; // typ komunikatu ( >0 )
    int pid; // kto wysyla
    int dane; // wynik
    int wiek; // wiek kandydata
    int teoria_zdana; // 1 = powtarza egzamin, ma juz zdana teorie
};

// Rozmiar danych komunikatu
const size_t ROZMIAR_KOM = sizeof(Komunikat) - sizeof(long);

// Pamiec dzielona
struct StanOsrodka 
{
    int ewakuacja; // 0 = normalnie, 1 = ewakuacja
    int tura; // ktora tura egzaminu trwa
};