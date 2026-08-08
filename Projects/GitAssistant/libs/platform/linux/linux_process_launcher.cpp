#include "linux_process_launcher.h"

#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <cstring>
#include <vector>

namespace platform
{
    namespace
    {
        std::vector<char *> buildArgv(const process::ProcessCommand &command)
        {
            std::vector<char *> argv;
            argv.push_back(const_cast<char *>(command.program.c_str()));

            for (const auto &arg : command.arguments)
            {
                argv.push_back(const_cast<char *>(arg.c_str()));
            }

            argv.push_back(nullptr);

            return argv;
        }

        std::string readAll(int fd)
        {
            std::string result;
            char Buffer[4096];
            ssize_t bytes;

            while ((bytes = read(fd, Buffer, sizeof(Buffer) - 1)) > 0)
            {
                result.append(Buffer, bytes);
            }

            return result;
        }
    }

    process::ProcessResult LinuxProcessLauncher::launch(const process::ProcessCommand &command)
    {
        process::ProcessResult result;

        int stdoutPipe[2];
        int stderrPipe[2];

        if (pipe(stdoutPipe) == -1 || pipe(stderrPipe) == -1)
        {
            result.exitcode = -1;
            result.standardError = "Failed to create Pipes";
            return result;
        }

        pid_t pid = fork();

        if (pid < 0)
        {
            result.exitcode = -1;
            result.standardError = "fork() failed";
            return result;
        }

        if(pid == 0)
        {
            close(stdoutPipe[0]);
            close(stderrPipe[0]);

            dup2(stdoutPipe[1],STDOUT_FILENO);
            dup2(stderrPipe[1],STDERR_FILENO);

            close(stdoutPipe[1]);
            close(stderrPipe[1]);

            if(!command.workingDirectory.empty())
            {
                chdir(command.workingDirectory.c_str());
            }

            auto argv = buildArgv(command);
            execvp(command.program.c_str(),argv.data());

            _exit(127);                                 // command not found (127 status code)
        }
        else
        {
            close(stdoutPipe[1]);
            close(stderrPipe[1]);

            result.standardOutput = readAll(stdoutPipe[0]);
            result.standardError = readAll(stderrPipe[0]);

            close(stdoutPipe[0]);
            close(stderrPipe[0]);

            int status = 0;
            waitpid(pid,&status,0);  

            if(WIFEXITED(status))
            {
                result.exitcode = WEXITSTATUS(status);
            }
            else
            {
                result.exitcode = -1;
            }

            return result;
        }
    }

};