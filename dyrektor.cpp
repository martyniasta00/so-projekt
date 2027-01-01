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
    if(msgsnd(kolejka, &odp, ROZMIAR_KOM, 0) == -1) blad("msgsnd decyzja");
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

// Usypia proces do chwili (start + sekundy)
void czekaj_do(time_t start, int sekundy)
{
    int zostalo = (start + sekundy) - time(NULL);
    if(zostalo > 0) sleep(zostalo);
}

// Obsluguje jedna ture: wpuszcza wszystkich czekajacych kandydatow i sprawdza ich pelnoletniosc
int obsluz_ture(int kolejka, std::vector<int> &dopuszczeni, std::vector<int> &niedopuszczeni)
{
    int obsluzeni = 0;
    while (true)
    {
        Komunikat kom;
        if(msgrcv(kolejka, &kom, ROZMIAR_KOM, MSG_ZGLOSZENIE, IPC_NOWAIT) == -1) // IPC_NOWAIT: jak kolejka pusta - nie czeka na kolejnych
        {
            if(errno == ENOMSG) break; // nikt wiecej nie czeka
            blad("msgrcv tura"); // prawdziwy blad
        }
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
        obsluzeni++;
    }
    return obsluzeni;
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
    if (kolejka == -1) blad("msgget kolejka");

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
            blad("fork komisja"); // konczy proces
            case 0: // proces potomny 
            execl("./komisja", "komisja", nr.c_str(), NULL);
            blad("execl komisja"); // konczy proces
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
            blad("fork egzaminator"); // konczy proces
            case 0: // proces potomny 
            execl("./egzaminator", "egzaminator", nr.c_str(), NULL);
            blad("execl egzaminator"); // konczy proces
            default: // proces macierzysty
            break;
        }
    }

    for (i=0; i<K; i++)
    {
        Komunikat kom;
        if (msgrcv(kolejka, &kom, ROZMIAR_KOM, MSG_GOTOWY, 0) == -1) blad("msgrcv gotowosc");
        std::cout << "Dyrektor: egzaminator nr " << kom.dane << " (PID " << kom.pid << ") gotowy" << std::endl; 
    }

    time_t start = time(NULL); // moment otwarcia osrodka

    // generator kandydatow
    std::string ile = std::to_string(liczba);
    switch (fork())
    {
        case -1:
        blad("fork generator"); // konczy proces
        case 0: // proces potomny 
        execl("./generator", "generator", ile.c_str(), NULL);
        blad("execl generator"); // konczy proces
        default: // proces macierzysty
        break;
    }

    // Tura 1
    std::vector<int> dopuszczeni1, niedopuszczeni1;
    czekaj_do(start, T1);
    std::cout << "Dyrektor: godzina T1 - wpuszczam kandydatow" << std::endl;
    int obsluzeni = obsluz_ture(kolejka, dopuszczeni1, niedopuszczeni1);
    std::cout << "Dyrektor: TURA 1 - wpuszczono " << dopuszczeni1.size() << ", niedopuszczono " << niedopuszczeni1.size() << std::endl;

    // Tura 2
    std::vector<int> dopuszczeni2, niedopuszczeni2;
    czekaj_do(start, T2);
    std::cout << "Dyrektor: godzina T2 - wpuszczam kandydatow" << std::endl;
    obsluzeni += obsluz_ture(kolejka, dopuszczeni2, niedopuszczeni2);
    std::cout << "Dyrektor: TURA 2 - wpuszczono " << dopuszczeni2.size() << ", niedopuszczono " << niedopuszczeni2.size() << std::endl;

    // Spoznieni (po T2)
    // Wie ilu kandydatow ma przyjsc, wiec czeka blokujaco (flaga 0) i kazdemu odmawia wejscia
    std::vector<int> spoznieni;
    while (obsluzeni < liczba)
    {
        Komunikat kom;
        if(msgrcv(kolejka, &kom, ROZMIAR_KOM, MSG_ZGLOSZENIE, 0) == -1) blad("msgrcv spoznieni");
        spoznieni.push_back(kom.pid);
        wyslij_decyzje(kolejka, kom.pid, DECYZJA_SPOZNIONY);
        obsluzeni++;
    }

    // listy
    wypisz_liste("TURA 1 - lista dopuszczonych", dopuszczeni1);
    wypisz_liste("TURA 1 - lista niedopuszczonych", niedopuszczeni1);
    wypisz_liste("TURA 2 - lista dopuszczonych", dopuszczeni2);
    wypisz_liste("TURA 2 - lista niedopuszczonych", niedopuszczeni2);
    wypisz_liste("Spoznieni (po T2)", spoznieni);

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
