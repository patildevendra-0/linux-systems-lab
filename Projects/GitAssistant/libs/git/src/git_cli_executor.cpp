#include <git/git_cli_executor.h>

namespace git
{
    GitCLIExecutor::GitCLIExecutor(std::shared_ptr<process::ProcessManager> processManager, std::filesystem::path repositoryPath)
        : processManager_(std::move(processManager)), repositoryPath_(std::move(repositoryPath))
    {
    }

    process::ProcessResult GitCLIExecutor::run(const std::vector<std::string> &args)
    {
        process::ProcessCommand cmd;
        cmd.program = "git";
        cmd.arguments = args;
        cmd.workingDirectory = repositoryPath_;

        return processManager_->execute(cmd);
    }

    process::ProcessResult GitCLIExecutor::status()
    {
        return run({"status", "--porcelain"});
    }

    process::ProcessResult GitCLIExecutor::commit(const std::string &message)
    {
        return run({"commit", "-m", message});
    }

    process::ProcessResult GitCLIExecutor::push()
    {
        return run({"push"});
    }

    process::ProcessResult GitCLIExecutor::pull()
    {
        return run({"pull"});
    }

    process::ProcessResult GitCLIExecutor::fetch()
    {
        return run({"fetch"});
    }

    process::ProcessResult GitCLIExecutor::branch()
    {
        return run({"branch"});
    }

    process::ProcessResult GitCLIExecutor::add(const std::vector<std::string> &paths)
    {
        std::vector<std::string> args = {"add"};

        if (paths.empty())
        {
            args.push_back(".");
        }
        else
        {
            for (const auto &path : paths)
            {
                args.push_back(path);
            }
        }

        return run(args);
    }

    process::ProcessResult GitCLIExecutor::reset(const std::vector<std::string> &paths)
    {
        std::vector<std::string> args = {"reset"};
        for (const auto &path : paths)
        {
            args.push_back(path);
        }

        return run(args);
    }

    process::ProcessResult GitCLIExecutor::diff(const std::string &path)
    {
        std::vector<std::string> args = {"diff"};
        if (!path.empty())
        {
            args.push_back(path);
        }

        return run(args);
    }

    process::ProcessResult GitCLIExecutor::log(int maxCount)
    {
        std::vector<std::string> args = {"log", "-n", std::to_string(maxCount), "--pretty=format:%H|%an|%ad|%s", "--date=iso-strict"};
        return run(args);
    }

    process::ProcessResult GitCLIExecutor::checkout(const std::string &branchName, bool createNew)
    {
        std::vector<std::string> args = {"checkout"};
        if(createNew)
        {
            args.push_back("-b");
        }
        args.push_back(branchName);
        return run(args);
    }

};