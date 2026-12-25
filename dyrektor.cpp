#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include "wspolne.h"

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
    
    for (i=0; i<liczba; i++)
    {
        switch (fork())
        {
            case -1:
            blad("fork error"); // konczy proces
            case 0: // proces potomny 
            execl("./kandydat", "kandydat", NULL);
            blad("execl error"); // konczy proces
            default: // proces macierzysty
            break;
        }
    }

    for (i=0; i<liczba; i++)
    {
        wait(NULL);
    }

    std::cout << "Wszyscy kandydaci zakończyli" << std::endl;
    return 0;
}
