#include <iostream>
#include <unistd.h>

int main()
{
    std::cout << "Current Porcess Details...\n";

    pid_t PID = getpid();
    pid_t PPID = getppid();

    std::cout << "PID : " << PID << std::endl;
    std::cout << "PPID : " << PPID << std::endl;

    return 0;
}