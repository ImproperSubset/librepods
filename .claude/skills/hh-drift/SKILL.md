---
name: hh-drift
description: >-
  Check every diary decision still in force against the project's docs, and the
  docs' citations against the diary, and report where they disagree. Changes
  nothing.
disable-model-invocation: true
---
# Check decisions against the docs

Works on the project in the current working directory, which keeps a diary in
`diary/` (format in the `diary` rule). This skill reports and changes nothing:
each finding is for the operator, and fixing one is a task settled with them.
`/hh-wrap` makes the same checks on one session's changes; this one covers the
whole project.

## 1. The mechanical checks

Run `.hh/shared/hh-drift` in a project, or `bin/hh-drift` in hh-rules itself,
then again with `--carried`; its header lists the checks and its exit statuses.
A run that exits 2, unable to run, is reported as a check not made, never read
as clean. If it is missing, say so and carry on with section 2.

## 2. The decisions in force

- List the decisions, oldest first:
  `command grep -n "^## .*CC_DIARY_DECISION" diary/*.md`. Which are in force is
  as the `diary` rule says.
- Treat the `Replaces` links as evidence, not fact. Read the decisions in force
  by subject, and report any two on the same subject where the later one changes
  the earlier with no `Replaces` line: a silent override.

## 3. Each decision against the docs

The docs are `CLAUDE.md` files, the project's own path-scoped rules in
`.claude/rules/`, the `.hh/docs/` files a `CLAUDE.md` names, and the rule files
and skills of hh-rules itself when run there. The rule files and skills rulesync
generates are not the project's docs.

For each decision in force that a doc line cites, check that the line says what
was decided and any reason a later session would need to avoid undoing it, and
that nothing in the docs says otherwise. For each one `--carried` lists, say
whether a doc should carry it, and where, or why it needs none, so the operator
can settle it: a doc line that cites it, or a `Correction to <topic>` entry with
a `CC_NO_DOC` line.

## 4. Report

Lead with whether anything was found. Then the findings, grouped as mechanical
(section 1), silent overrides, decisions the docs do not carry, and docs that
contradict a decision, each with its file and line and the decision it concerns.
End with hh-drift's counts: the decisions in force, how many are cited, marked
docless and neither, and the findings.
