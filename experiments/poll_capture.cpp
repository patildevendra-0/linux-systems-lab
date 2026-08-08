#include<iostream>
#include<unistd.h>
#include<poll.h>
#include<sys/wait.h>

int main()
{
    int STD_OUT_FD[2];
    int STD_ERR_FD[2];

    if(pipe(STD_OUT_FD) == -1)
    {
        perror("PIPE OUT");
        return -1;
    }

    if(pipe(STD_ERR_FD) == -1)
    {
        perror("PIPE ERROR");
        return -1;
    }

    pid_t PID = fork();

    if(PID == 0)
    {
        close(STD_OUT_FD[0]);
        close(STD_ERR_FD[0]);

        dup2(STD_OUT_FD[1], STDOUT_FILENO);
        dup2(STD_ERR_FD[1], STDERR_FILENO);

        close(STD_OUT_FD[1]);
        close(STD_ERR_FD[1]);

        char *argv[] = {(char *)"git", (char *)"status", nullptr};
        execvp(argv[0], argv);
    }
    else
    {
        char Buffer[4096];
        pollfd fd[2];

        close(STD_OUT_FD[1]);
        close(STD_ERR_FD[1]);

        fd[0].fd = STD_OUT_FD[0];
        fd[0].events = POLLIN;

        fd[1].fd = STD_ERR_FD[0];
        fd[1].events = POLLIN;

        bool bSTD_OUT = true;
        bool bSTD_ERR = true;

        while(bSTD_OUT || bSTD_ERR)
        {
            int Result = poll(fd,2,-1);

            if(bSTD_OUT && (fd[0].revents & POLLIN))
            {
                size_t bytes_out = read(STD_OUT_FD[0],Buffer,sizeof(Buffer)-1);

                if(bytes_out > 0)
                {
                    std::cout.write(Buffer,bytes_out);
                    std::cout.flush();
                }
                else if(bytes_out == 0)
                {
                    bSTD_OUT = false;
                    close(STD_OUT_FD[0]);
                }
            }

            if(bSTD_ERR && (fd[1].revents & POLLIN))
            {
                size_t bytes_err = read(STD_ERR_FD[0],Buffer,sizeof(Buffer)-1);

                if(bytes_err > 0)
                {
                    std::cout.write(Buffer,bytes_err);
                    std::cout.flush();
                }
                else if(bytes_err == 0)
                {
                    bSTD_ERR = false;
                    close(STD_ERR_FD[0]);
                }
            }
        }

        waitpid(PID,nullptr,0);
    }
    return 0;
}