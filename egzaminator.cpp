#include <iostream>
#include <unistd.h>
#include "wspolne.h"

int main(int argc, char *argv[]) 
{
    if (argc != 2) 
    {
        std::cerr << "Uzycie: egzaminator <numer>" << std::endl;
        exit(1);
    }

    std::cout << "Egzaminator nr " << argv[1] << " PID: " << getpid() << std::endl;
    
    // kolejka komunikatow
    key_t klucz_kolejki = ftok(SCIEZKA_KLUCZA, ID_KOLEJKA);
    if (klucz_kolejki == -1) blad("ftok kolejka");

    int kolejka = msgget(klucz_kolejki, 0);
    if (kolejka == -1) blad("msgget kolejka");

    // komunikat
    Komunikat kom;
    kom.mtype = MSG_GOTOWY;
    kom.pid = getpid();
    kom.dane = atoi(argv[1]); // numer egzaminatora zamieniony na liczbe
    kom.wiek = 0;
    kom.teoria_zdana = 0;

    if(msgsnd(kolejka, &kom, ROZMIAR_KOM, 0) == -1) blad("msgsnd gotowosc");

    sleep(2);
    std::cout << "Egzaminator nr " << argv[1] << " konczy prace" << std::endl;
    
    return 0;
}