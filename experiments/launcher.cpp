#include <iostream>
#include <vector>
#include <string>
#include <unistd.h>     // fork(), execvp()
#include <sys/wait.h>   // waitpid()
#include <cstdlib>

int main()
{
    while (true)
    {
        std::cout << "\n========== Mini Launcher ==========\n";
        std::cout << "1. ls\n";
        std::cout << "2. pwd\n";
        std::cout << "3. date\n";
        std::cout << "4. whoami\n";
        std::cout << "5. Exit\n";
        std::cout << "Choose: ";

        int choice;
        std::cin >> choice;

        std::string command;

        if (choice == 5)
            break;

        switch (choice)
        {
        case 1:
            command = "ls";
            break;

        case 2:
            command = "pwd";
            break;

        case 3:
            command = "date";
            break;

        case 4:
            command = "whoami";
            break;

        default:
            break;
        }

        pid_t PID = fork();

        if (PID < 0)
        {
            std::cerr << "fork() failed\n";
            continue;
        }

        if(PID == 0) // child
        {
            char* argv[] = {const_cast<char*>(command.c_str()),nullptr};
            execvp(command.c_str(),argv);
        }
        else   // parent
        {
            int status;
            waitpid(PID,&status,0);
        }
    }
    return 0;
}