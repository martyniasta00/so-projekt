#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include "wspolne.h"

int main()
{
    int i;

    std::cout << "Dyrektor WORD, PID: " << getpid() << std::endl;
    
    for (i=0; i<5; i++)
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

    for (i=0; i<5; i++)
    {
        wait(NULL);
    }

    std::cout << "Wszyscy kandydaci zakończyli" << std::endl;
    return 0;
}
