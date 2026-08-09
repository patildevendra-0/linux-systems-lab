cmake_minimum_required(VERSION 3.20)

project(GitAssistant VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)


# ============================================================
# Dependencies
# ============================================================

include(FetchContent)


# ---- WebView ----

FetchContent_Declare(
    webview
    GIT_REPOSITORY https://github.com/webview/webview.git
    GIT_TAG 0.11.0
)

FetchContent_MakeAvailable(webview)


# ---- JSON ----

FetchContent_Declare(
    json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.11.3
)

FetchContent_MakeAvailable(json)


# ---- Linux GUI dependencies ----

find_package(PkgConfig REQUIRED)

pkg_check_modules(GTK3 REQUIRED IMPORTED_TARGET gtk+-3.0)
pkg_check_modules(WEBKIT2 REQUIRED IMPORTED_TARGET webkit2gtk-4.1)


# ============================================================
# Library: domain
# ============================================================

add_library(domain INTERFACE)

target_include_directories(domain INTERFACE
    ${CMAKE_SOURCE_DIR}/libs/domain/include
)


# ============================================================
# Library: process
# ============================================================

add_library(process
    libs/process/src/process_manager.cpp
)

target_include_directories(process PUBLIC
    ${CMAKE_SOURCE_DIR}/libs/process/include
)


# ============================================================
# Library: platform
# ============================================================

add_library(platform
    libs/platform/linux/linux_process_launcher.cpp
)

target_link_libraries(platform PUBLIC
    process
)


# ============================================================
# Library: git
# ============================================================

add_library(git
    libs/git/src/git_cli_executor.cpp
    libs/git/src/output_parser.cpp
    libs/git/src/git_service.cpp
)

target_include_directories(git PUBLIC
    ${CMAKE_SOURCE_DIR}/libs/git/include
)

target_link_libraries(git PUBLIC
    process
    domain
)


# ============================================================
# App: CLI
# ============================================================

add_executable(gitassistant
    app/main.cpp
)

target_include_directories(gitassistant PRIVATE
    ${CMAKE_SOURCE_DIR}/libs
)

target_link_libraries(gitassistant PRIVATE
    git
    platform
)


# ============================================================
# App: GUI - WebView
# ============================================================

add_executable(gitassistant-gui
    ui/overlay/src/main.cpp
)

target_include_directories(gitassistant-gui PRIVATE
    ${CMAKE_SOURCE_DIR}/libs
    ${webview_SOURCE_DIR}/core/include
)

target_compile_definitions(gitassistant-gui PRIVATE
    GITASSISTANT_SOURCE_DIR="${CMAKE_SOURCE_DIR}"
)

target_link_libraries(gitassistant-gui PRIVATE
    git
    platform
    nlohmann_json::nlohmann_json
    PkgConfig::GTK3
    PkgConfig::WEBKIT2
)