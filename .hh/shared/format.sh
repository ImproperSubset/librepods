#!/usr/bin/env bash
# PostToolUse hook for Edit and Write: runs the project's formatters (mdformat,
# shfmt, Prettier for JSON, Prettier for TypeScript and JavaScript where the
# project installs the TypeScript pack, Prettier for Svelte where it installs
# the Svelte pack, and ruff format where it installs the Python pack) on the
# file Claude just wrote, through the hooks in its prek.toml, so the file
# matches what the commit checks expect and each formatter has one pinned
# version. prek picks the formatters that apply to the file's type, and only
# warns about a formatter the project's prek.toml lacks.
# Claude Code itself tells Claude when a hook changed the file.
#
# prek runs in the working tree the file belongs to: the project's checkout, or
# a worktree of it, such as a background session's under .claude/worktrees/,
# which the checkout ignores: Prettier, run from the checkout, reads the
# checkout's .gitignore and leaves such a file as it is.
# Claude Code keeps CLAUDE_PROJECT_DIR at the checkout after a session enters a
# worktree. A tree is the project's when git gives it the same common directory
# as CLAUDE_PROJECT_DIR; a file in no repository, or in another one, is left
# alone.
set -uo pipefail

root="${CLAUDE_PROJECT_DIR:-${PWD}}"
file="$(jq -r '.tool_input.file_path // empty')" || exit 0
[[ -f "${file}" ]] || exit 0
dir="$(dirname "${file}")"

# The common directory of the repository holding $1, with links resolved, or
# nothing where $1 is in no repository.
common_dir() {
    local found
    found="$(git -C "$1" rev-parse --path-format=absolute --git-common-dir 2>/dev/null)" ||
        return 1
    (cd "${found}" && pwd -P)
}

project_common="$(common_dir "${root}")" || exit 0
file_common="$(common_dir "${dir}")" || exit 0
[[ "${file_common}" == "${project_common}" ]] || exit 0
tree="$(git -C "${dir}" rev-parse --show-toplevel)" || exit 0
prefix="$(git -C "${dir}" rev-parse --show-prefix)" || exit 0
relative="${prefix}$(basename "${file}")"

before="$(sha256sum <"${file}")"
# prek also exits non-zero when it reformats a tracked file, so the checksum
# tells a reformat from a failure.
out="$(cd "${tree}" && prek run mdformat shfmt prettier-json prettier-typescript prettier-svelte ruff-format --files "${relative}" 2>&1)"
rc=$?
after="$(sha256sum <"${file}")"

if [[ "${before}" == "${after}" ]] && ((rc != 0)); then
    # Exit 2 shows stderr to Claude: a formatter refused the file, or prek
    # could not run it.
    printf 'format: the formatters failed on %s:\n%s\n' "${file}" "${out}" >&2
    exit 2
fi
exit 0
