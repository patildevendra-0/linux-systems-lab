#pragma once

#include<string>
#include<process/process_result.h>

namespace git
{
    class IGitExecutor
    {
        public:
            virtual process::ProcessResult status() = 0;
            virtual process::ProcessResult commit(const std::string& message) = 0;
            virtual process::ProcessResult push() = 0;
            virtual process::ProcessResult pull() = 0;
            virtual process::ProcessResult fetch() = 0;
            virtual process::ProcessResult branch() = 0;

            virtual process::ProcessResult add(const std::vector<std::string>& paths) = 0;
            virtual process::ProcessResult reset(const std::vector<std::string>& paths) = 0;
            virtual process::ProcessResult diff(const std::string& path) = 0;
            virtual process::ProcessResult log(int maxCount) = 0;
            virtual process::ProcessResult checkout(const std::string& branchName,bool createNew) = 0;
    };
};