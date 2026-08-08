#pragma once

#include<string>
#include<domain/repository_status.h>

namespace git
{
    class OutputParser
    {
        public:
            static domain::RepositoryStatus parseStatus(const std::string& porcelainOutput);
    };
};