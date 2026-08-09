#pragma once

#include<string>

namespace domain
{
    struct commit
    {
        std::string hash;
        std::string date;
        std::string author;
        std::string message;
    };
};