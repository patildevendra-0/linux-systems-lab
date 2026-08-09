#pragma once

#include<string>
#include<domain/repository_status.h>
#include<domain/commit.h>

#include<vector>

namespace git
{
    class OutputParser
    {
        public:
            static domain::RepositoryStatus parseStatus(const std::string& porcelainOutput);
            static std::vector<domain::commit> parseLog(const std::string& logOutput);
    };
};