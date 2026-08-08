#pragma once

#include<process/process_command.h>
#include<process/process_result.h>

namespace process
{
    class IProcessLauncher
    {
        public:
            virtual process::ProcessResult launch(const process::ProcessCommand& command) = 0;
    };

};