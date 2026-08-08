#include <iostream>
#include <unistd.h>

int main()
{
    int PIPE_FD[2];

    if (pipe(PIPE_FD) == -1)
    {
        perror("PIPE");
        return -1;
    }

    pid_t PID = fork();
    if (PID < 0)
    {
        perror("FORK");
        return -1;
    }

    if (PID == 0)
    {
        close(PIPE_FD[0]);
        dup2(PIPE_FD[1], STDOUT_FILENO);
        close(PIPE_FD[1]);

        char *argv[] = {(char*)"git",(char*)"status", nullptr};

        execvp(argv[0], argv);
    }
    else
    {
        close(PIPE_FD[1]);
        char Buffer[1024];

        ssize_t bytes;

        while ((bytes = read(PIPE_FD[0], Buffer, sizeof(Buffer) - 1)) > 0)
        {
            Buffer[bytes] = '\0';
            std::cout << Buffer;
        }

        close(PIPE_FD[0]);
    }

    return 0;
}