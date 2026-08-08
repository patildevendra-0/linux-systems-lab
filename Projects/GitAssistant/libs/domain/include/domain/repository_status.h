#pragma once

#include <vector>
#include <string>

#include <domain/file_change.h>

namespace domain
{
    struct RepositoryStatus
    {
        std::string currentBranch;
        std::vector<FileChange> modified;
        std::vector<FileChange> added;
        std::vector<FileChange> deleted;
        std::vector<FileChange> renamed;
        std::vector<FileChange> untracked;
    };

};