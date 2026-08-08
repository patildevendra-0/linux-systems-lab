#pragma once

#include<string>
#include<memory>

#include<domain/repository_status.h>
#include<git/i_git_executor.h>

namespace git
{

    class GitService
    {
        public:
            explicit GitService(std::shared_ptr<IGitExecutor> executor);

            domain::RepositoryStatus status();
            bool commit(std::string& message);
            bool push();
            bool pull();
            bool fetch();
        
        private:
            std::shared_ptr<IGitExecutor>executor_;    
    };

};