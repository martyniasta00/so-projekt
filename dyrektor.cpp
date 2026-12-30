#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include "wspolne.h"
#include <string>
#include <vector>
#include <ctime>
#include <cerrno>

// Wysyla kandydatowi decyzje Dyrektora (typ komunikatu = PID kandydata, wiec tylko on go odbierze)
void wyslij_decyzje(int kolejka, int pid_kandydata, int decyzja)
{
    Komunikat odp;
    odp.mtype = pid_kandydata;
    odp.pid = getpid();
    odp.dane = decyzja;
    odp.wiek = 0;
    odp.teoria_zdana = 0;
    if(msgsnd(kolejka, &odp, ROZMIAR_KOM, 0) == -1) blad("msgsnd");
}

// Wypisuje liste PID-ow z naglowkiem i liczba osob
void wypisz_liste(const char *nazwa, const std::vector<int> &lista)
{
    std::cout << nazwa << " (" << lista.size() << "):" << std::endl;
    for (int pid : lista)
    {
        std::cout << " " << pid << std::endl;
    }
}

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        std::cerr<<"Uzycie: ./dyrektor <liczba_kandydatow>"<<std::endl;
        exit(1);
    }

    char *koniec;
    long liczba = strtol(argv[1], &koniec, 10);

    if (*koniec != '\0')
    {
        std::cerr << "Blad: '" << argv[1] << "' nie jest poprawna liczba" << std::endl;
        exit(1);
    }

    if (liczba < 1 || liczba > 1000)
    {
        std::cerr << "Blad: liczba kandydatow musi byc z zakresu 1-1000" << std::endl;
        exit(1);
    }

    int i;

    std::cout << "Dyrektor WORD, PID: " << getpid() << std::endl;

    // kolejka komunikatow
    key_t klucz_kolejki = ftok(SCIEZKA_KLUCZA, ID_KOLEJKA);
    if (klucz_kolejki == -1) blad("ftok kolejka");

    int kolejka = msgget(klucz_kolejki, IPC_CREAT | IPC_EXCL | 0600);
    if (kolejka == -1) blad("msgget");

    // semafory 
    key_t klucz_semafory = ftok(SCIEZKA_KLUCZA, ID_SEMAFORY);
    if (klucz_semafory == -1) blad("ftok semafory");

    int semafory = semget(klucz_semafory, 2, IPC_CREAT | IPC_EXCL | 0600);
    if (semafory == -1) blad("semget");

    // pamiec dzielona
    key_t klucz_pamiec = ftok(SCIEZKA_KLUCZA, ID_PAMIEC);
    if (klucz_pamiec == -1) blad("ftok pamiec");

    int pamiec = shmget(klucz_pamiec, sizeof(StanOsrodka), IPC_CREAT | IPC_EXCL | 0600);
    if (pamiec == -1) blad("shmget");

    // komisje
    for (i=0; i<2; i++)
    {
        std::string nr = std::to_string(i+1);
        switch (fork())
        {
            case -1:
            blad("fork error"); // konczy proces
            case 0: // proces potomny 
            execl("./komisja", "komisja", nr.c_str(), NULL);
            blad("execl error"); // konczy proces
            default: // proces macierzysty
            break;
        }
    }

    const int K = 3;

    // egzaminatorzy
    for (i=0; i<K; i++)
    {
        std::string nr = std::to_string(i+1);
        switch (fork())
        {
            case -1:
            blad("fork error"); // konczy proces
            case 0: // proces potomny 
            execl("./egzaminator", "egzaminator", nr.c_str(), NULL);
            blad("execl error"); // konczy proces
            default: // proces macierzysty
            break;
        }
    }

    for (i=0; i<K; i++)
    {
        Komunikat kom;
        if (msgrcv(kolejka, &kom, ROZMIAR_KOM, MSG_GOTOWY, 0) == -1) blad("msgrcv");
        std::cout << "Dyrektor: egzaminator nr " << kom.dane << " (PID " << kom.pid << ") gotowy" << std::endl; 
    }

    time_t start = time(NULL); // moment otwarcia osrodka

    // generator kandydatow
    std::string ile = std::to_string(liczba);
    switch (fork())
    {
        case -1:
        blad("fork error"); // konczy proces
        case 0: // proces potomny 
        execl("./generator", "generator", ile.c_str(), NULL);
        blad("execl error"); // konczy proces
        default: // proces macierzysty
        break;
    }

    int zostalo = (start + T1) - time(NULL);
    if(zostalo > 0) sleep(zostalo);

    // listy
    std::vector<int> dopuszczeni;
    std::vector<int> niedopuszczeni;
    for (i=0; i<liczba; i++)
    {
        Komunikat kom;
        if(msgrcv(kolejka, &kom, ROZMIAR_KOM, MSG_ZGLOSZENIE, 0) == -1) blad("msgrcv");
        if(kom.wiek >= 18)
        {
            dopuszczeni.push_back(kom.pid);
            wyslij_decyzje(kolejka, kom.pid, DECYZJA_WPUSZCZONY);
        }
        else
        {
           niedopuszczeni.push_back(kom.pid);
           wyslij_decyzje(kolejka, kom.pid, DECYZJA_NIEPELNOLETNI); 
        }
    }

    wypisz_liste("Lista dopuszczonych", dopuszczeni);
    wypisz_liste("Lista niedopuszczonych", niedopuszczeni);

    for (i=0; i<1+2+K; i++)
    {
        wait(NULL);
    }

    // sprzatanie
    if (msgctl(kolejka, IPC_RMID, NULL) == -1) perror("msgctl");
    if (semctl(semafory, 0, IPC_RMID) == -1) perror("semctl");
    if (shmctl(pamiec, IPC_RMID, NULL) == -1) perror("shmctl");

    std::cout << "Wszystkie procesy zakonczyly prace" << std::endl;
    return 0;
}
