#include <git/git_cli_executor.h>

namespace git
{
    GitCLIExecutor::GitCLIExecutor(std::shared_ptr<process::ProcessManager> processManager,std::filesystem::path repositoryPath)
    :processManager_(std::move(processManager)),repositoryPath_(std::move(repositoryPath))
    {}

    process::ProcessResult GitCLIExecutor::run(const std::vector<std::string>& args)
    {
        process::ProcessCommand cmd;
        cmd.program = "git";
        cmd.arguments = args;
        cmd.workingDirectory = repositoryPath_;

        return processManager_->execute(cmd);
    }

    process::ProcessResult GitCLIExecutor::status()
    {
        return run({"status","--porcelain"});
    }

    process::ProcessResult GitCLIExecutor::commit(const std::string& message)
    {
        return run({"commit","-m",message});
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

    
};