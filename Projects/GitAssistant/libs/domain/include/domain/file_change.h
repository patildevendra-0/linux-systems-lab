#pragma once

#include<string>

namespace domain
{
    enum class ChangeType
    {
        Modified,
        Added,
        Deleted,
        Renamed,
        Untracked,
        Unknown
    };

    struct FileChange
    {
        std::string path;
        ChangeType type;
    };

};