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
    sleep(2);
    std::cout << "Egzaminator nr " << argv[1] << " konczy prace" << std::endl;
    return 0;
}