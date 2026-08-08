#pragma once

#include<vector>
#include<filesystem>
#include<vector>

namespace process
{
    struct ProcessCommand
    {
        std::string program;
        std::vector<std::string> arguments;
        std::filesystem::path workingDirectory;
    };
}