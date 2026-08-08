# GitAssistant

GitAssistant is a lightweight, native C++ tool that wraps Git and gives you a cleaner, more assistive way to work with repositories — without replacing Git itself.

## What it does

Instead of typing raw Git commands into a terminal, GitAssistant runs Git for you under the hood and turns its output into structured, usable information. It's not a reimplementation of Git (it doesn't touch `.git` internals directly) — it drives the real `git` CLI as a subprocess, captures what it prints, and interprets it.

Concretely, GitAssistant is meant to:

- Check repository status (modified, staged, untracked, deleted files) without parsing `git status --porcelain` output by eye
- Run everyday Git operations — status, commit, push, pull, fetch, branch — through a single consistent interface
- Turn raw Git text output into real data your tools/UI can use directly, rather than scraping text
- Act as a foundation for a future overlay/UI layer that shows repo state at a glance, and eventually GitHub integration (pull requests, issues) alongside plain Git operations

## Why it exists

Git's CLI is powerful but its output is plain text meant for humans reading a terminal, not for programs. GitAssistant sits between you (or a UI) and Git, so that:

- Git stays the single source of truth — GitAssistant never reimplements Git logic, it only talks to the real `git` binary
- Output becomes structured data (which files changed, what branch you're on, ahead/behind counts) instead of text you have to re-parse every time
- The same underlying engine can later power a visual overlay, automation, or scripting — without every consumer needing to know how to run and parse Git itself

## Current status

Early stage. The foundational process-execution layer is working: GitAssistant can launch any external program (starting with `git`) as a subprocess on Linux, capture its stdout/stderr, and retrieve its exit code — confirmed by successfully running `git --version` through the full pipeline. Git-specific commands (status, commit, push, etc.) and output parsing are being built next.

## Platform

Linux first. Architected so that platform-specific process launching is isolated to its own layer, making Windows/macOS support a future addition rather than a rewrite.