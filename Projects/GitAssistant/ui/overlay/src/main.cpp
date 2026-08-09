#include <filesystem>
#include <memory>
#include <string>

#include <gtk/gtk.h>
#include <nlohmann/json.hpp>
#include <webview.h>

#include <domain/repository_status.h>
#include <git/git_cli_executor.h>
#include <git/git_service.h>
#include <platform/linux/linux_process_launcher.h>
#include <process/process_manager.h>

namespace
{

// ============================================================
// Build Git status JSON
// ============================================================

std::string buildStatusJson(
    const domain::RepositoryStatus& status)
{
    nlohmann::json j;

    for (const auto& file : status.modified)
        j["modified"].push_back(file.path);

    for (const auto& file : status.untracked)
        j["untracked"].push_back(file.path);

    for (const auto& file : status.added)
        j["added"].push_back(file.path);

    for (const auto& file : status.deleted)
        j["deleted"].push_back(file.path);

    for (const auto& file : status.renamed)
        j["renamed"].push_back(file.path);

    // Always create the arrays.
    for (const char* key :
         {
             "modified",
             "untracked",
             "added",
             "deleted",
             "renamed"
         })
    {
        if (!j.contains(key))
            j[key] = nlohmann::json::array();
    }

    return j.dump();
}


// ============================================================
// Get GTK native window
// ============================================================

GtkWindow* getGtkWindow(
    webview::webview& webView)
{
    auto result = webView.window();

    return static_cast<GtkWindow*>(
        result.value());
}


// ============================================================
// Configure native GTK window
// ============================================================

void configureWindow(
    GtkWindow* window)
{
    if (window == nullptr)
        return;

    // Remove title bar and borders.
    gtk_window_set_decorated(
        window,
        FALSE);

    // Keep GitAssistant above normal windows.
    gtk_window_set_keep_above(
        window,
        TRUE);
}

} // namespace


// ============================================================
// MAIN
// ============================================================

int main()
{
    // ========================================================
    // Backend
    // ========================================================

    auto launcher =
        std::make_shared<
            platform::LinuxProcessLauncher>();

    auto processManager =
        std::make_shared<
            process::ProcessManager>(
                launcher);

    auto executor =
        std::make_shared<
            git::GitCLIExecutor>(
                processManager,
                std::filesystem::current_path());

    auto gitService =
        std::make_shared<
            git::GitService>(
                executor);


    // ========================================================
    // Create WebView
    // ========================================================

    webview::webview w(
        true,
        nullptr);


    // ========================================================
    // Window title
    // ========================================================

    w.set_title(
        "GitAssistant");


    // ========================================================
    // Start as small badge
    // ========================================================

    w.set_size(
        72,
        100,
        WEBVIEW_HINT_NONE);


    // ========================================================
    // Get native GTK window
    // ========================================================

    GtkWindow* window =
        getGtkWindow(w);

    configureWindow(window);


    // ========================================================
    // Git status binding
    // ========================================================

    w.bind(
        "getStatus",
        [gitService](
            const std::string&)
        {
            const auto status =
                gitService->status();

            return buildStatusJson(
                status);
        });

// ========================================================
// Expand window
// ========================================================

w.bind(
    "expandWindow",
    [&w](
        const std::string&)
    {
        w.set_size(
            480,       // Updated to match max-w-md drawer layout
            800,       // Expanded height
            WEBVIEW_HINT_NONE);

        GtkWindow* window =
            getGtkWindow(w);

        configureWindow(window);

        return std::string("{}");
    });


// ========================================================
// Collapse window
// ========================================================

w.bind(
    "collapseWindow",
    [&w](
        const std::string&)
    {
        w.set_size(
            72,        // Sleek badge width
            100,       // Sleek badge height
            WEBVIEW_HINT_NONE);

        GtkWindow* window =
            getGtkWindow(w);

        configureWindow(window);

        return std::string("{}");
    });


    // ========================================================
    // Web UI
    // ========================================================

    const std::filesystem::path indexPath =
        std::filesystem::absolute(
            "../ui/overlay/web/index.html");


    // Make sure index.html exists.
    if (!std::filesystem::exists(indexPath))
    {
        return 1;
    }


    // ========================================================
    // Navigate
    // ========================================================

    w.navigate(
        "file://" +
        indexPath.string());


    // ========================================================
    // Run WebView
    // ========================================================

    w.run();

    return 0;
}