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
