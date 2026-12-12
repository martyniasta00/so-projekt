#include <iostream>
#include <unistd.h>

int main() 
{
    std::cout << "Kandydat PID: " << getpid() << " rodzic (Dyrektor): " << getppid() << std::endl;
    sleep(1);
    std::cout << "Kandydat " << getpid() << " konczy" << std::endl;
    return 0;
}
