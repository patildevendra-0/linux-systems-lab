// SHREE GANESH...
#include <iostream>
#include <unistd.h>

int main()
{
    int PipeFd[2];

    if (pipe(PipeFd) == -1)
    {
        perror("PIPE");
        return 1;
    }

    pid_t PID = fork();
    if (PID < 0)
    {
        perror("FAILED TO FORK...");
        return 1;
    }

    if (PID == 0)
    {
        close(PipeFd[0]);               // close read end;
        dup2(PipeFd[1], STDOUT_FILENO); // here we chnage the mapping table entry now stdout comes in pipe not on terminal...
        close(PipeFd[1]);               // close write end

        char *argv[] = {(char *)"ls", nullptr};
        execvp(argv[0], argv);
    }
    else
    {
        close(PipeFd[1]);
        char buffer[1024];

        ssize_t bytes;
        while ((bytes = read(PipeFd[0], buffer, sizeof(buffer) - 1)) > 0)
        {
            buffer[bytes] = '\0';
            std::cout << buffer;
        }

        close(PipeFd[0]);
    }

    return 0;
}