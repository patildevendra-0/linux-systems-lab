#pragma once

#include<string>

namespace process
{
    struct ProcessResult
    {
        int exitcode = -1;
        std::string standardOutput;
        std::string standardError;

        bool succeeded() const
        {
            return exitcode == 0;
        }
    };
};