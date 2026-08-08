#include <iostream>
#include <unistd.h>

int main()
{
    int STD_OUT[2];
    int STD_ERR[2];

    if (pipe(STD_OUT) == -1)
    {
        perror("PIPE");
        return -1;
    }

    if (pipe(STD_ERR) == -1)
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

    if (PID == 0) // child
    {
        close(STD_OUT[0]);
        close(STD_ERR[0]);

        dup2(STD_OUT[1], STDOUT_FILENO);
        dup2(STD_ERR[1], STDERR_FILENO);

        close(STD_OUT[1]);
        close(STD_ERR[1]);

        char *argv[] = {(char *)"git", (char *)"status", nullptr};
        execvp(argv[0], argv);
    }
    else // parent
    {
        close(STD_OUT[1]);
        close(STD_ERR[1]);

        char Buffer_out[1024];
        char Buffer_err[1024];

        ssize_t bytes;

        while ((bytes = read(STD_OUT[0], Buffer_out, sizeof(Buffer_out) - 1)) > 0)
        {
            std::cout << Buffer_out;
        }

        while ((bytes = read(STD_ERR[0], Buffer_err, sizeof(Buffer_err) - 1)) > 0)
        {
            std::cout << Buffer_err;
        }
    }

    return 0;
}