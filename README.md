# Linux Systems Lab

A hands-on Linux systems programming laboratory focused on understanding how operating-system concepts are used to build real-world C++ applications.

The goal of this repository is not just to write working code, but to understand **what happens underneath the application** — processes, pipes, file descriptors, system calls, IPC, process synchronization, signals, concurrency, and Linux internals.

---

## 🎯 Objective

The purpose of this lab is to develop strong practical knowledge of:

* Linux system calls
* Process creation and management
* Inter-process communication (IPC)
* File descriptors
* Pipes
* `fork()`
* `exec()`
* `waitpid()`
* Signals
* Process synchronization
* `poll()` / `select()` / `epoll()`
* File I/O
* Threads
* Mutexes and synchronization
* C++ RAII for system resources
* CMake-based system projects
* Linux debugging
* System-level C++ design

The projects are developed incrementally, starting from basic Linux primitives and gradually moving toward production-style architecture.

---

# 🧪 Projects

## 1. GitAssistant

A Linux-based Git command execution layer written in modern C++.

The purpose of this project is to understand how applications such as developer tools can execute external processes and communicate with them.

### Current architecture

```text
                    GitAssistant
                         │
                         ▼
                    GitService
                         │
                         ▼
                  GitCliExecutor
                         │
                         ▼
                  ProcessManager
                         │
                         ▼
                IProcessLauncher
                         │
             ┌───────────┴───────────┐
             │                       │
             ▼                       ▼
 LinuxProcessLauncher      WindowsProcessLauncher
             │
             ▼
       Linux System Calls
```

The architecture separates the platform-independent process abstraction from the Linux-specific implementation.

---

# 🏗️ Project Structure

```text
Linux-Systems-Lab/
│
├── app/
│   └── main.cpp
│
├── libs/
│   │
│   ├── domain/
│   │   └── include/
│   │       └── domain/
│   │           ├── branch.h
│   │           ├── commit.h
│   │           ├── file_change.h
│   │           ├── repository.h
│   │           └── repository_status.h
│   │
│   ├── process/
│   │   ├── include/
│   │   │   └── process/
│   │   │       ├── i_process_launcher.h
│   │   │       ├── process_command.h
│   │   │       ├── process_manager.h
│   │   │       └── process_result.h
│   │   │
│   │   └── src/
│   │       └── process_manager.cpp
│   │
│   ├── platform/
│   │   ├── linux/
│   │   │   ├── linux_process_launcher.h
│   │   │   └── linux_process_launcher.cpp
│   │   │
│   │   └── windows/
│   │       └── windows_process_launcher.cpp
│   │
│   └── git/
│       ├── include/
│       │   └── git/
│       │       ├── git_cli_executor.h
│       │       ├── git_service.h
│       │       ├── i_git_executor.h
│       │       └── output_parser.h
│       │
│       └── src/
│           ├── git_cli_executor.cpp
│           ├── git_service.cpp
│           └── output_parser.cpp
│
├── tests/
├── docs/
├── third_party/
├── ui/
│   └── overlay/
│
├── CMakeLists.txt
└── README.md
```

---

# 🐧 Linux Process Execution

The Linux implementation uses native POSIX/Linux APIs.

The current process execution flow is:

```text
Parent
  │
  │ pipe()
  │
  ├────────────── stdout pipe
  │
  ├────────────── stderr pipe
  │
  │ fork()
  │
  ├─────────────────────────────┐
  │                             │
  │ Parent                      │ Child
  │                             │
  │                             ├── dup2()
  │                             │
  │                             ├── chdir()
  │                             │
  │                             └── execvp()
  │
  ├── read stdout
  │
  ├── read stderr
  │
  └── waitpid()
```

---

# 🔧 Linux System Calls Used

## `pipe()`

Creates a unidirectional communication channel.

```cpp
int pipefd[2];

pipe(pipefd);
```

Conceptually:

```text
pipefd[0] → read
pipefd[1] → write
```

---

## `fork()`

Creates a child process.

```cpp
pid_t pid = fork();
```

After `fork()`:

```text
             Parent
               │
             fork()
             /    \
            /      \
       Parent      Child
```

---

## `dup2()`

Redirects standard output/error into pipes.

```cpp
dup2(stdoutPipe[1], STDOUT_FILENO);
dup2(stderrPipe[1], STDERR_FILENO);
```

This allows the parent process to capture:

```text
stdout
stderr
```

from the child process.

---

## `execvp()`

Replaces the child process with the requested program.

```cpp
execvp(command.program.c_str(), argv.data());
```

For example:

```text
GitAssistant
      │
      ▼
    fork()
      │
      ▼
    child
      │
      ▼
   execvp()
      │
      ▼
     git
```

The child process becomes the `git` process.

---

## `waitpid()`

Allows the parent to wait for the child process.

```cpp
waitpid(pid, &status, 0);
```

The parent can then determine how the child terminated.

```cpp
if (WIFEXITED(status))
{
    result.exitcode = WEXITSTATUS(status);
}
```

---

# 📡 IPC: Pipes

GitAssistant uses two separate pipes:

```text
             Child Process
                  │
        ┌─────────┴─────────┐
        │                   │
      stdout              stderr
        │                   │
        ▼                   ▼
 stdoutPipe             stderrPipe
        │                   │
        └─────────┬─────────┘
                  ▼
             Parent Process
```

This allows the application to separately capture:

```text
standard output
standard error
```

---

# ⚠️ Current Limitation

The first implementation reads:

```cpp
readAll(stdoutPipe[0]);
readAll(stderrPipe[0]);
```

sequentially.

This can cause a deadlock.

For example:

```text
Child
 │
 ├── writes lots of stdout
 │
 ├── writes lots of stderr
 │
 ▼
Pipe buffer becomes full
```

If the parent is currently blocked reading only `stdout`, while the child is blocked because the `stderr` pipe is full:

```text
Parent waiting for stdout
        ↑
        │
       DEADLOCK
        │
        ↓
Child waiting for stderr buffer
```

This is one of the important Linux systems problems this project will solve.

---

# 🚀 Next Step: `poll()`

The next version will use `poll()` to monitor multiple file descriptors simultaneously.

Conceptually:

```text
                 Parent
                   │
                 poll()
                   │
          ┌────────┴────────┐
          │                 │
          ▼                 ▼
     stdout pipe       stderr pipe
          │                 │
          ▼                 ▼
      readable?          readable?
          │                 │
          └────────┬────────┘
                   ▼
              read data
```

This allows the parent to consume both streams without blocking on only one.

---

# 🧠 Systems Concepts Covered

The GitAssistant project is being developed as a learning exercise for understanding:

### Process Management

* `fork`
* `exec`
* `wait`
* `waitpid`
* Process IDs
* Parent/child relationships
* Process exit status

### IPC

* Pipes
* File descriptors
* stdin/stdout/stderr
* Pipe buffers
* Blocking I/O
* Non-blocking I/O

### I/O Multiplexing

* `select`
* `poll`
* `epoll`

### Linux

* POSIX APIs
* Linux system calls
* `/proc`
* Signals
* Process states
* File descriptor tables

### Modern C++

* RAII
* Interfaces
* Dependency inversion
* Dependency injection
* Smart pointers
* Move semantics
* Error handling
* C++20

### Build Systems

* CMake
* Static libraries
* Target dependencies
* Include directories
* Linking

---

# 🧩 Architecture Principles

The project intentionally separates responsibilities.

### Domain

Contains application concepts.

```text
domain/
    Repository
    Commit
    Branch
    FileChange
```

No Linux-specific implementation.

---

### Process

Contains platform-independent process abstractions.

```text
process/
    IProcessLauncher
    ProcessCommand
    ProcessResult
    ProcessManager
```

---

### Platform

Contains operating-system-specific implementations.

```text
platform/
    linux/
        LinuxProcessLauncher

    windows/
        WindowsProcessLauncher
```

The higher layers do not need to know how Linux creates a process.

---

### Git

Contains Git-specific application logic.

```text
git/
    GitService
    GitCliExecutor
    OutputParser
```

The Git layer can request:

```text
execute git command
```

without knowing about:

```text
fork()
pipe()
dup2()
execvp()
waitpid()
```

---

# 🔗 Dependency Direction

The intended dependency direction is:

```text
             Application
                  │
                  ▼
                 Git
                  │
                  ▼
               Process
                  │
                  ▼
              Platform
                  │
                  ▼
              Linux OS
```

The Linux implementation is kept at the bottom of the architecture.

This makes the system easier to test and makes future platform implementations possible.

---

# 🛠️ Build

Requirements:

* Linux
* GCC / Clang
* C++20
* CMake 3.20+

Build:

```bash
mkdir build
cd build

cmake ..
make -j$(nproc)
```

Run:

```bash
./gitassistant
```

---

# 🔍 Useful Linux Debugging Commands

Inspect processes:

```bash
ps aux
```

Inspect a process:

```bash
ps -ef
```

Inspect file descriptors:

```bash
ls -l /proc/<PID>/fd
```

Inspect process status:

```bash
cat /proc/<PID>/status
```

Trace system calls:

```bash
strace ./gitassistant
```

Trace process-related calls:

```bash
strace -f ./gitassistant
```

Trace only process creation/execution:

```bash
strace -f -e trace=process ./gitassistant
```

Trace file descriptor operations:

```bash
strace -f -e trace=read,write,close,pipe,dup2 ./gitassistant
```

---

# 📚 Learning Path

The laboratory will evolve in stages.

```text
Stage 1
│
├── Linux processes
├── fork()
├── exec()
└── waitpid()
        │
        ▼
Stage 2
│
├── File descriptors
├── pipe()
├── dup2()
└── stdout/stderr redirection
        │
        ▼
Stage 3
│
├── Blocking I/O
├── Pipe buffers
└── Deadlocks
        │
        ▼
Stage 4
│
├── poll()
├── Non-blocking I/O
└── Multiple file descriptors
        │
        ▼
Stage 5
│
├── Signals
├── Process termination
└── Timeout handling
        │
        ▼
Stage 6
│
├── Threads
├── Synchronization
├── Mutexes
└── Condition variables
        │
        ▼
Stage 7
│
├── epoll
├── Event-driven architecture
└── High-performance I/O
        │
        ▼
Stage 8
│
├── Production-grade process manager
├── Resource ownership
├── RAII
└── Robust error handling
```

---

# 🎯 Goal

The final goal is to build Linux software with an understanding that goes beyond the C++ abstraction layer.

Instead of only knowing:

```cpp
std::system(...)
```

the goal is to understand what actually happens:

```text
Application
    ↓
C++ abstraction
    ↓
fork()
    ↓
Process creation
    ↓
pipe()
    ↓
IPC
    ↓
dup2()
    ↓
File descriptor redirection
    ↓
exec()
    ↓
Program replacement
    ↓
poll()
    ↓
Event-driven I/O
    ↓
waitpid()
    ↓
Process lifecycle
    ↓
Linux Kernel
```

This repository is a practical journey from **C++ application development to Linux systems programming**.

---

## License

This project is currently intended as a personal learning and systems-programming laboratory.
