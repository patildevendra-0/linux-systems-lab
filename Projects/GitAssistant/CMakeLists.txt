cmake_minimum_required(VERSION 3.20)
project(GitAssistant VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)   # for clangd / IDE tooling

# ---- Library: process ----
# Now owns IProcessLauncher (the interface) alongside ProcessCommand/ProcessResult/ProcessManager.
add_library(process
    libs/process/src/process_manager.cpp
)
target_include_directories(process PUBLIC
    libs/process/include
)

# ---- Library: platform ----
# Implements process::IProcessLauncher. No public headers of its own anymore —
# LinuxProcessLauncher's header lives in linux/ as an internal detail, not in include/.
add_library(platform
    libs/platform/linux/linux_process_launcher.cpp
    # libs/platform/windows/windows_process_launcher.cpp   # add when targeting Windows
)
target_link_libraries(platform PUBLIC process)

# ---- Library: git ----
add_library(git
    libs/git/src/git_cli_executor.cpp
    libs/git/src/output_parser.cpp
    libs/git/src/git_service.cpp
)
target_include_directories(git PUBLIC
    libs/git/include
)
target_link_libraries(git PUBLIC process domain)

# ---- Library: domain (header-only) ----
add_library(domain INTERFACE)
target_include_directories(domain INTERFACE
    libs/domain/include
)

# ---- App ----
add_executable(gitassistant
    app/main.cpp
)
target_include_directories(gitassistant PRIVATE
    ${CMAKE_SOURCE_DIR}/libs
)
target_link_libraries(gitassistant PRIVATE git platform)

# ---- Tests (added later) ----
# enable_testing()
# add_subdirectory(tests)