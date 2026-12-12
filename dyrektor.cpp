#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
#include <cstdio>
#include <cstdlib>

int main()
{
    int i;

    std::cout << "Dyrektor WORD, PID: " << getpid() << std::endl;
    
    for (i=0; i<5; i++)
    {
        switch (fork())
        {
            case -1:
            perror("fork error");
            exit(1);
            case 0: /* proces potomny */
            execl("./kandydat", "kandydat", NULL);
            perror("execl error");
            exit(2);
            default: /* proces macierzysty*/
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
