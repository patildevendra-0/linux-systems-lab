#pragma once
#include <memory>
#include<process/process_command.h>
#include<process/process_result.h>
#include<process/i_process_launcher.h>

namespace process
{

    class ProcessManager
    {
        public:

            explicit ProcessManager(std::shared_ptr<process::IProcessLauncher> launcher);

            ProcessResult execute(const ProcessCommand& command);

        private:
            std::shared_ptr<process::IProcessLauncher> _launcher;    
    };

};

