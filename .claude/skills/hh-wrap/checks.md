# The wrap's checks

The steps of `/hh-wrap` that an advisor's own wrap leaves out, as section 4 of
`SKILL.md` says why: section 4's mechanical checks and its list of uncited
exceptions, and section 6. Every other wrap reads this file in full and makes
each part at the step of `SKILL.md` that names it. The rest of `SKILL.md`
applies as written; its section numbers are used here.

## 4. Check decisions against the docs

### Mechanical checks

- Run the mechanical checks, `hh-drift` and `hh-drift --carried`, in one Bash
  call:
  `.hh/shared/hh-drift; echo "rc=$?"; .hh/shared/hh-drift --carried; echo "rc=$?"`
  in a project, `bin/` in place of `.hh/shared/` in hh-rules. Its header gives
  its exit statuses; a run that exits 2, unable to run, goes in the report as a
  check not made, never read as clean. If the script is missing, say so in the
  report.

### Uncited exceptions

- List each exception to a check added since the base that cites no diary
  decision, since an exception needs the operator's agreement and the diary is
  where that shows. Read the lines `git diff -U0 <base>` adds to `prek.toml`,
  for its `exclude` values, and to the files where each rules pack the project
  installs puts its exceptions, as its rule says, read by its path,
  `.claude/rules/<pack>.md`. A line the diff adds is not always a new exception,
  since a line rewritten for another reason shows as added: compare each
  exception's value with the same hook's or setting's at the base
  (`git show <base>:<file>`), and leave out one whose value is unchanged. Leave
  out too an `exclude` equal to the same hook's in hh-rules' own file at the
  project's pinned tag, the tag in `rulesync.jsonc`:
  `git -C ~/git/hh-rules show <tag>:prek/base.toml`, or `prek/format.toml`,
  `prek/fork.toml` or `prek/<pack>.toml` for a hook of theirs. In a git
  worktree, as a background session's, write the `~` out as the home directory's
  full path and the tag out in full, with no shell variable, since Claude Code
  there refuses a git command aimed at a folder it must work out, or one in a
  Bash call holding a shell variable. Report each one left with no
  `(diary decision …)` beside it as a finding.

### The checks again

- After fixing, run the mechanical checks again.

## 6. Record the metrics

- Run `hh-metrics` and the duplication listing below, `hh-clones`, in one Bash
  call, each followed by `echo "rc=$?"`. For each metric `hh-metrics` prints a
  `Metrics:` line and a `Change:` line, and it lists what is excluded from
  duplication, and prints a `Not measured:` line for each test hook left out of
  the commit checks, which it passes over. If the script is missing, or it
  fails, say so in the report and record no figures.

- Add each `Metrics:` line to the session summary entry as a paragraph of its
  own, exactly as printed.

- Put the `Change:` lines first in the report, ahead of everything else, each
  with its `Metrics:` line beside it, and the exclusions and `Not measured:`
  lines after them.

- Find the tests set aside in the whole project, not only those this session
  touched. Each rules pack the project installs whose test runner is among the
  project's commit checks gives its `Metrics:` line the runner's count of them,
  which its rule names, with what the runner counts and does not, and the
  command that lists each such test. That count takes in every hook of the
  runner's prek group as well as the pack's own, so the rule also gives the
  command that lists the tests set aside in each hook `prek list --group` names
  in the root project, its full id opening `.:`, as `hh-metrics` counts them,
  and each of those commands is run too, its lines listed with the pack hook's.
  Read each such pack's rule by its path, `.claude/rules/<pack>.md`, for those
  commands, since it loads only once a file it covers is read. Wherever the
  tests set aside were counted, the session summary entry carries a
  `Tests set aside:` line, so the next wrap can compare: where a count is above
  0, run every such command, and list under it each line they give for a test
  set aside, as the status or mark and the name it prints, a subtest's name
  included, and nothing else: no reason, duration, line number or progress
  figure, so a test keeps its entry when its line moves or its reason is
  reworded. The list is a fenced code block marked `text`, one entry to a line,
  which the commit's Markdown formatter and linter leave as written, so the next
  wrap reads back the text the command printed, a name's underscores and a
  `<subtest>` included. A line given several times, as by several subtests with
  no name in one test, is listed as often as it is given. A command that fails
  lists nothing for its hook, and the report says so, with its error. Where
  every count is 0, the line is `Tests set aside: none`, so a test set aside
  again after a wrap with none is raised again. The list to compare with is the
  last such line in the diary as it stood at section 1's base, so the base and
  the list come from the same history, and an entry joined in from another
  branch is not taken for the last: the last line
  `git grep -n '^Tests set aside:' <base> -- diary/` prints gives its file and
  line, and the tests listed under it are read there with
  `git show <base>:<file>`. Where that `git grep` prints nothing and its result
  shows no `Exit code` line, the diary holds no earlier list, and every entry is
  compared with an empty one; where it shows an `Exit code` line, it failed, and
  the report says the list was not compared, with its error. Each entry on this
  wrap's list that it does not hold, or holds fewer times, is a finding, left
  for the operator as section 4 says and put in the plan the same way, or
  decided by hh-advise where it answers, unless a line in the plan already holds
  it; an entry the last list holds as often was raised before, and is listed
  again but not raised, so a test the operator agreed to keep is raised once. A
  test set aside is never changed here unless hh-advise's answer says so:
  whether it is fixed, deleted or kept as it is, is the operator's to decide, or
  hh-advise's where it answers. Where such a pack's line is missing, or
  `hh-metrics` failed, the report says the tests set aside were not counted, and
  the entry has no `Tests set aside:` line.

- List the duplication new since step 1's base: `hh-clones`, run with
  `hh-metrics` above, with `--since <base>` and the `--test` globs `/hh-dedupe`
  names in its step 1. When the base is the empty tree, leave out `--since`:
  every set is new. Exit 2 means it could not run: say so in the report and add
  nothing to the plan.

- Where hh-advise answers for the operator, each set it lists goes to it with
  section 4's findings, and the wrap does as it answers, as section 4 says: a
  plan task to remove the copies, or the copies kept in `.jscpd-judged.toml`
  with hh-advise's agreement standing for the operator's. Otherwise, for each
  set it lists, add a line at the top of the plan's list of work, below any
  `Wrap finding` lines and above every other item, with no agreement asked,
  since the commit check never fails on a copy and a new one otherwise goes
  unseen. An earlier wrap's lines stay. The commit that removes the copies, or
  that records the operator's agreement to keep them in `.jscpd-judged.toml`,
  removes the line.

  ```markdown
  - **New duplication**: <each place, file:start-end>, a <case> set new since
    <base>. Remove it with `/hh-dedupe`, or keep it with the operator's
    agreement.
  ```

- Put the new sets in the report after the exclusions, each with its places.
