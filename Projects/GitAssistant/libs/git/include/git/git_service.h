#pragma once

#include <string>
#include <memory>

#include <domain/repository_status.h>
#include <git/i_git_executor.h>

namespace git
{

    class GitService
    {
    public:
        explicit GitService(std::shared_ptr<IGitExecutor> executor);

        domain::RepositoryStatus status();
        bool commit(std::string &message);
        bool push();
        bool pull();
        bool fetch();

        bool stage(const std::vector<std::string> &paths);
        bool unstage(const std::vector<std::string> &paths);
        std::string diff(const std::string &path = "");
        std::vector<domain::commit> log(int maxCount = 20);
        bool switchBranch(const std::string &branchName, bool createNew = false);

    private:
        std::shared_ptr<IGitExecutor> executor_;
    };

};