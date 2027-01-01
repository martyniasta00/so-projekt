#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include <ctime>
#include "wspolne.h"

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        std::cerr<<"Uzycie: ./generator <liczba_kandydatow>"<<std::endl;
        exit(1);
    }

    int liczba = atoi(argv[1]);

    srand(time(NULL) ^ getpid());

    std::cout << "Generator kandydatow, PID: " << getpid() << std::endl;


    int i;
    for (i=0; i<liczba; i++)
    {
        usleep((PRZERWA_MIN_MS + rand() % (PRZERWA_MAX_MS - PRZERWA_MIN_MS + 1)) * 1000); 
        switch (fork())
        {
            case -1:
            blad("fork kandydat"); // konczy proces
            case 0: // proces potomny 
            execl("./kandydat", "kandydat", NULL);
            blad("execl kandydat"); // konczy proces
            default: // proces macierzysty
            break;
        }
    }

    for (i=0; i<liczba; i++)
    {
        wait(NULL);
    }

    std::cout << "Generator: wszyscy kandydaci zakonczyli" << std::endl;
    return 0;
}