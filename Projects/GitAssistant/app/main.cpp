#include<iostream>
#include<memory>

#include<process/process_manager.h>
#include<platform/linux/linux_process_launcher.h>

int main()
{
    auto launcher = std::make_shared<platform::LinuxProcessLauncher>();

    process::ProcessManager manager(launcher);

    process::ProcessCommand cmd;
    cmd.program = "git";
    cmd.arguments = {"--version"};

    auto result = manager.execute(cmd);
    std::cout << "Exit code: " << result.exitcode << "\n";
    std::cout << "stdout: " << result.standardOutput;
    std::cout << "stderr: " << result.standardError;

    return 0;
}