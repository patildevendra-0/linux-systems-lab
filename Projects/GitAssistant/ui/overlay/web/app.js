const openButton = document.getElementById("open-btn");
const closeButton = document.getElementById("close-btn");
const refreshButton = document.getElementById("refresh-btn");

const panel = document.getElementById("app-panel");


// ============================================================
// Open GitAssistant
// ============================================================

openButton.addEventListener("click", async () => {

    // Resize native WebView window
    await window.expandWindow();

    // Hide badge
    openButton.classList.add("hidden");

    // Show application panel
    panel.classList.remove("hidden");

    // Load Git status
    await refreshStatus();
});


// ============================================================
// Close GitAssistant
// ============================================================

closeButton.addEventListener("click", async () => {

    // Hide application panel
    panel.classList.add("hidden");

    // Show badge
    openButton.classList.remove("hidden");

    // Resize native WebView window
    await window.collapseWindow();
});


// ============================================================
// Refresh button
// ============================================================

refreshButton.addEventListener(
    "click",
    refreshStatus
);


// ============================================================
// Get Git status from C++
// ============================================================

async function refreshStatus()
{
    try
    {
        const status =
            await window.getStatus();

        renderList(
            "modified-list",
            status.modified
        );

        renderList(
            "untracked-list",
            status.untracked
        );

        document.getElementById(
            "modified-count"
        ).textContent =
            status.modified.length;

        document.getElementById(
            "untracked-count"
        ).textContent =
            status.untracked.length;
    }
    catch (error)
    {
        console.error(
            "Failed to get Git status:",
            error
        );
    }
}


// ============================================================
// Render file list
// ============================================================

function renderList(
    elementId,
    files
)
{
    const list =
        document.getElementById(elementId);

    list.innerHTML = "";


    // --------------------------------------------------------
    // No files
    // --------------------------------------------------------

    if (files.length === 0)
    {
        const item =
            document.createElement("li");

        item.className =
            "px-4 py-3 text-sm text-slate-500";

        item.textContent =
            "No files";

        list.appendChild(item);

        return;
    }


    // --------------------------------------------------------
    // Files
    // --------------------------------------------------------

    for (const file of files)
    {
        const item =
            document.createElement("li");

        item.className = `
            px-4
            py-3
            text-sm
            text-slate-300
            hover:bg-slate-800
            transition
        `;

        item.textContent = file;

        list.appendChild(item);
    }
}