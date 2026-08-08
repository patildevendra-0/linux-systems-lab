GitAssistant

GitAssistant is a lightweight desktop overlay tool for Linux (with cross-platform support planned) that gives developers a fast, visual way to interact with Git — without leaving their current window or opening a terminal.

What it does

Instead of switching to a terminal every time you want to check git status, stage files, write a commit message, or push changes, GitAssistant provides a small always-available overlay you can summon over any application. It shows your repository's current state at a glance and lets you perform common Git operations through simple UI actions instead of typed commands.

Why

Terminal-based Git is powerful but has friction for everyday operations:

Constantly switching context between your editor/IDE and a terminal
Remembering exact flags and syntax for less common commands
No quick visual summary of what's changed before committing

GitAssistant aims to remove that friction for the 80% of Git usage that's routine — status checks, staging, committing, pushing, pulling, branch switching — while staying out of the way for anything more advanced (you can always drop to the real CLI).

How it works

Under the hood, GitAssistant doesn't reimplement Git — it wraps the real git CLI, running it as a subprocess and parsing its output. This keeps behavior identical to what you'd get from the terminal, while GitAssistant handles the presentation layer on top.

Current status

Early development. The core process-execution layer (running external commands and capturing their output reliably) is working. Git-specific functionality (status, commit, push, pull, branch operations) is being built next, followed by the overlay UI.

Planned features
Repository status overview (modified, staged, untracked files)
One-click stage/unstage and commit
Push/pull/fetch from the overlay
Branch switching and creation
GitHub integration (pull requests, issues) in a later version
