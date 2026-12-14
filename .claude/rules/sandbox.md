# Sandbox placeholder files

On Linux, the Bash sandbox keeps commands from writing to certain paths in the
project, and some of them in the folders above it, by mounting each one
read-only while a command runs. A mount needs something to mount onto, so where
a protected path does not exist, the sandbox creates an empty read-only file
there when the command starts, which a command inside the sandbox may see as a
character device, and removes it when the command ends. One stays only where a
session is killed, or exits, while a sandboxed command runs, and `claude doctor`
lists those left. Inside the sandbox they look like project files, which is a
known Claude Code bug (anthropics/claude-code#78419).

<!--
(diary decision 2026-11-30: sandbox placeholders made for a command's length)
(diary decision 2026-11-20: sandbox placeholder files explained)
-->

- The paths are `.bashrc`, `.bash_profile`, `.profile`, `.zshrc`, `.zprofile`,
  `.gitconfig`, `.gitmodules`, `.ripgreprc`, `.mcp.json`, `.idea`, `.vscode`,
  and under `.claude/`: `hooks`, `skills`, `commands`, `agents`, `workflows`,
  `routines`, `output-styles`, `settings.json`, `settings.local.json`,
  `launch.json`, `loop.md`, `scheduled_tasks.json`, `.cc-writes`; and
  `.git/config.lock`, below. An empty file or character device at one of them is
  a placeholder, not a project file. Every sandboxed command has them, and they
  are placeholders even at names that are normally folders, such as `.vscode`.
- The sandbox protects `.mcp.json` and the paths under `.claude/` in the folders
  above the project too, so a folder above it that sandboxed commands may write
  to gets placeholders for them as well: a folder the user settings'
  `sandbox.filesystem.allowWrite` names that holds the project, such as `~/git`
  holding `~/git/<project>`, and, for a session in a worktree under the main
  checkout's `.claude/worktrees/`, that `worktrees` folder and the checkout's
  `.claude` folder, as `.claude/.claude/settings.json` and
  `.claude/worktrees/.mcp.json`. The shell start files, `.gitconfig`,
  `.gitmodules`, `.ripgreprc`, `.idea` and `.vscode` are made in the project's
  own folder only, and a folder sandboxed commands may write to that is not
  above the project gets no placeholder. `claude doctor` lists those left in the
  folders above the project too, and its warning says how to remove them.

<!--
(diary decision 2026-12-02: sandbox placeholders in the folders above the
project)
-->

- In the project's `.git`, and in a linked worktree in the main checkout's
  `.git`, the sandbox denies writes to `config` and `hooks`. Both normally
  exist, but git writes the config through `config.lock` beside it, which does
  not, so while any sandboxed command runs an empty read-only `.git/config.lock`
  stands in the checkout. A `git config` write from outside the sandbox at that
  moment, such as a launch script's, fails with
  `could not lock config file .git/config: File exists`, as does any git command
  that writes the config, such as `git worktree add -b` from a remote branch,
  which records the branch's upstream. A script that sets the config reads it
  first and writes only where it differs, and never removes the lock, which a
  git process may hold.

<!--
(diary decision 2026-11-30: the diary driver written only where it differs)
-->

- Git does not show them where the operator's global git ignore file lists these
  paths. They still appear in a directory listing, a file search and
  `git status --ignored`.
- Stage files by explicit path. Where no ignore file covers the placeholders,
  `git status` lists them as untracked, which does not make the working tree
  dirty, and `git add .` and `git add -A` stage them or fail on them.
- A real file the project needs at one of these paths cannot be written from a
  sandboxed command; write it with the Write or Edit tool.
