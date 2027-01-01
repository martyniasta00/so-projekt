#include <iostream>
#include <unistd.h>
#include <ctime>
#include "wspolne.h"

int main(int argc, char *argv[]) 
{
    srand(time(NULL) ^ getpid());

    std::cout << "Kandydat PID: " << getpid() << " rodzic (Generator): " << getppid() << std::endl;
    
    int wiek;
    if (rand() % 100 < 1) // 1% szans
        wiek = 16 + rand() % 2; // niepelnoletni: 16-17
    else
        wiek = 18 + rand() % 53; // pelnoletni: 18-70

    int powtarza = (rand() % 100 < 5); // 5% szans -> 1, inaczej 0

    // kolejka komunikatow
    key_t klucz_kolejki = ftok(SCIEZKA_KLUCZA, ID_KOLEJKA);
    if (klucz_kolejki == -1) blad("ftok kolejka");

    int kolejka = msgget(klucz_kolejki, 0);
    if (kolejka == -1) blad("msgget kolejka");

    // komunikat
    Komunikat kom;
    kom.mtype = MSG_ZGLOSZENIE;
    kom.pid = getpid();
    kom.dane = 0;
    kom.wiek = wiek;
    kom.teoria_zdana = powtarza;

    if(msgsnd(kolejka, &kom, ROZMIAR_KOM, 0) == -1) blad("msgsnd zgloszenie");
    std::cout << "Kandydat " << getpid() << ": wiek " << wiek << ", powtarza: " << (powtarza ? "tak" : "nie") << std::endl;

    // czekanie na decyzje Dyrektora
    Komunikat odp;
    if(msgrcv(kolejka, &odp, ROZMIAR_KOM, getpid(), 0) == -1) blad("msgrcv decyzja");
    switch (odp.dane)
    {
        case DECYZJA_WPUSZCZONY:
            std::cout << "Kandydat " << getpid() << ": wchodze na egzamin" << std::endl;
            break;
        case DECYZJA_NIEPELNOLETNI:
            std::cout << "Kandydat " << getpid() << ": niedopuszczony (niepelnoletni)" << std::endl;
            break;
        case DECYZJA_SPOZNIONY:
            std::cout << "Kandydat " << getpid() << ": spozniony, nie wchodze" << std::endl;
            break;
    }
    sleep(1);
    std::cout << "Kandydat " << getpid() << " konczy" << std::endl;

    return 0;
}
