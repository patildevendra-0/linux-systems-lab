#pragma once

#include<process/i_process_launcher.h>

namespace platform
{

    class LinuxProcessLauncher : public process::IProcessLauncher
    {
        public:
            process::ProcessResult launch(const process::ProcessCommand& command) override;

    };
};