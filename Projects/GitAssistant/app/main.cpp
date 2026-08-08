#include <iostream>
#include <memory>

#include <domain/repository_status.h>
#include <git/git_cli_executor.h>
#include <git/git_service.h>
#include <platform/linux/linux_process_launcher.h>
#include <process/process_manager.h>

int main() {
    auto launcher = std::make_shared<platform::LinuxProcessLauncher>();
    auto processManager = std::make_shared<process::ProcessManager>(launcher);

    auto executor = std::make_shared<git::GitCLIExecutor>(
        processManager,
        std::filesystem::current_path()
    );

    git::GitService gitService(executor);

    auto status = gitService.status();

    std::cout << "Modified files:\n";
    for (const auto& f : status.modified) {
        std::cout << "  " << f.path << "\n";
    }

    std::cout << "Untracked files:\n";
    for (const auto& f : status.untracked) {
        std::cout << "  " << f.path << "\n";
    }

    return 0;
}