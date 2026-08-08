#include<process/process_manager.h>
#include<process/i_process_launcher.h>

namespace process
{

    ProcessManager::ProcessManager(std::shared_ptr<process::IProcessLauncher> launcher):_launcher(std::move(launcher))
    {}

    ProcessResult ProcessManager::execute(const ProcessCommand& command)
    {
        return _launcher->launch(command);
    }
};