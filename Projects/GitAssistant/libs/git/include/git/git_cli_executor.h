#pragma once

#include <filesystem>
#include <memory>

#include <git/i_git_executor.h>
#include <process/process_manager.h>

namespace git
{
    class GitCLIExecutor : public IGitExecutor
    {
    public:
        GitCLIExecutor(std::shared_ptr<process::ProcessManager> processManager, std::filesystem::path repositoryPath);

        process::ProcessResult status() override;
        process::ProcessResult commit(const std::string &message) override;
        process::ProcessResult push() override;
        process::ProcessResult pull() override;
        process::ProcessResult fetch() override;
        process::ProcessResult branch() override;

        process::ProcessResult add(const std::vector<std::string> &paths) override;
        process::ProcessResult reset(const std::vector<std::string> &paths) override;
        process::ProcessResult diff(const std::string &path) override;
        process::ProcessResult log(int maxCount) override;
        process::ProcessResult checkout(const std::string &branchName, bool createNew) override;

    private:
        process::ProcessResult run(const std::vector<std::string> &args);
        std::shared_ptr<process::ProcessManager> processManager_;
        std::filesystem::path repositoryPath_;
    };

};