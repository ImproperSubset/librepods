---
name: hh-wrap
description: >-
  Before a session ends, flush the session's progress and decisions to the
  project diary, strip history, dates and counts from the docs changed this
  session, fix the diary where procedure was not followed, and settle what needs
  a choice with hh-advise where it answers for the operator, or put it in the
  plan.
disable-model-invocation: true
---
# Wrap up the session

Works in the current project, which keeps a diary in `diary/` (format in the
`diary` rule). Nothing here waits for the operator's review.

The diary, the plan, the docs and every other tracked file the wrap writes or
changes are written with the Write and Edit tools, never with a shell command
such as `cat >>`, `sed -i` or `echo >`, so the format hook runs on them. Each
command a step acts on, the scripts of sections 1 and 8 among them, gets a Bash
call to itself, except the two pairs `checks.md` runs in one call, each command
followed by `echo "rc=$?"`, which gives its exit status. Its output is read
whole, never cut by `| tail` or `| head`, whose status would stand in for the
command's; the next step's command waits for a later response, once that result
has been read. In a project the scripts are in `.hh/shared/`, and in hh-rules
itself in `bin/`.

## 1. Find this session's changes

- The current diary file is today's, `diary/<today's date>.md`, created if it
  does not exist (format in the `diary` rule).

- A session working on a branch of its own, as a background session does in its
  worktree, runs `hh-wrap-start <working branch>`. It fetches `origin` and, with
  exit 0, prints `base:`, the commit where the branch last met the project's
  working branch, which is the base, and `start:`, the current commit, where the
  wrap starts. On any other answer it names the command that failed, with git's
  message: report that, and wrap no further, since the changes cannot be found
  without a base.

- Any other session, on the project's checkout, takes as the base the commit of
  the last wrap made on the checkout's branch itself:
  `git log --first-parent --no-merges -G '^Wrapped at ' -1 --format=%h -- diary/`,
  which names the last commit of the branch's own that added a `Wrapped at` line
  to the diary. The last `Wrapped at` line in the diary is not its base: where
  sessions' pull requests are merged into the branch, that line can be a
  session's from its own branch, which `--first-parent` and `--no-merges` leave
  out, and the checkout's own changes since its last wrap fall before it. With
  none, use the parent of the first commit made in this session, judged from the
  conversation. When that commit is the repository's first, the base is the
  whole history: `git hash-object -t tree /dev/null` gives the empty tree to
  diff against. With no commit in this session, use `HEAD`.

- Note where the wrap starts: `start:`, for a session on a branch of its own,
  and for any other the current commit, `git rev-parse --short HEAD`.

- This session's changes are `git diff <base>` (committed and uncommitted) plus
  any new untracked files outside the sandbox placeholder paths. In an advisor's
  own wrap they are only its own commits since the base: of those
  `git log --first-parent --no-merges -p <base>..HEAD` gives, the commits pushed
  straight to `main`, without the merged pull requests, which its clients' wraps
  read, the ones this session made, as its conversation shows, since other
  advisors push there too.

## 2. Flush to the diary

- From this conversation and the changes, list the progress and decisions not
  already in the diary since the base commit.
- Append a session summary entry, as the `diary` rule gives it. History and
  statistics that would tempt a doc edit go here. It names nothing owed and no
  change proposed, which sections 4 and 5 settle, putting in the plan only what
  they leave for the operator.
- Append one `CC_DIARY_DECISION` entry per decision about work done or a rule
  now in force, with the options considered and why each rejected one was
  rejected.
- An agreed design for work not yet done that its plan task does not hold yet is
  a loose end for section 5.

## 3. Clean the docs

- In the lines this session added to docs and comments (Markdown files outside
  `diary/`, less the rule files and the pinned skills rulesync generates, which
  `rulesync.lock` lists as `resolvedRuleNames` and under `skills`, and comments
  in changed code), find history: dates, counts that will go stale,
  "previously", "used to", "was changed", and accounts of how something came to
  be. A reference file under `.hh/docs/` on outside work, such as a study of
  another project or a survey of tools, keeps the dates, counts and versions it
  read, each pinned to the version or commit it was read at, since a figure
  about one version does not go stale and the file's findings rest on it: such a
  figure is not history and stays.
- Rewrite each so it states what is. Move any history worth keeping into the
  diary entry.
- In the same lines, find what is not yet true: a TODO or an intended behaviour
  in a comment, a doc line describing what is not built. Each is a finding left
  for the operator in section 4, proposing that it move to the plan.

## 4. Check decisions against the docs

A finding is fixed here only when procedure was not followed and the answer is
already settled, by a decision in force or by the operator's words in this
conversation; anything that needs a choice is for the operator, or, where the
hh-advise session answers for the operator, for hh-advise, as the end of this
section says.

- Every wrap but an advisor's own, as `/hh-wrap-supervised` defines that case,
  reads `.claude/skills/hh-wrap/checks.md` by its path, in full, and makes its
  section 4's **Mechanical checks** here; nothing of that file is done without
  that read, and where it is missing the wrap stops and reports it. An advisor's
  own wrap leaves out what that file holds, and says so in its report:
  `hh-drift`, which the commit checks run on its commits; the list of uncited
  exceptions, since an advisor adds none; and the metrics, which its clients'
  wraps recorded for the work its round merged.

- For each diary decision this session added (in `git diff <base> -- diary/`),
  check that the line citing it says what was decided and any reason a later
  session would need to avoid undoing it. Rule files and skills count as docs
  here.

- For each doc line this session changed, check that it contradicts no diary
  decision still in force: list them with
  `command grep -n "^## .*CC_DIARY_DECISION" diary/*.md` and read those on the
  same subject. A later decision on the same subject with no `Replaces` line is
  a silent override, and is reported too.

- Ask of this session's work, its changes and what was done in the conversation:
  does it reverse any part of a diary decision still in force, such as doing
  what a decision rejected, without a later decision that replaces it? Read the
  decisions on the subjects the work touched. Report each such reversal as a
  finding.

- Read each item of the plan against this session's work and conversation, and
  report as a finding each item that is finished but still there, overtaken or
  dropped in conversation, stating something the session's changes made untrue,
  or pointing to a part of the plan that changed. Name the item and the change
  proposed: removed, reworded, or merged with another. An item finished in every
  part, by commits this check names, is removed below; any other is left for the
  operator, since whether work done in part finishes an item, and how to reword
  or merge one, are judgements.

- Read the whole plan against the form the principles give it. Report as a
  finding each passage that is not a task, such as a decision or its reason,
  reference, history, a record of what was done, or a rule already in force,
  naming where it belongs (the docs and the diary, a `.hh/docs/` file, or the
  diary), and each task outside the list, `## Waiting` or `## Later`. A task
  under `## Waiting` whose text does not open with `Trigger:`, or whose trigger
  names no event that the operator or an hh-advise session could tell has
  happened, is a finding too. A choice in a task's design not written as a
  provisional decision is a finding too. A provisional decision whose work is
  done, by commits this check names, belongs in the diary, and is moved below.
  Nothing else is moved here.

- Every wrap but an advisor's own makes `checks.md`'s section 4 **Uncited
  exceptions** here.

- Fix these, with any diary entry in today's file:

  - a missing `Replaces` line, where the conversation shows the override was
    meant: a `Correction to <topic>` entry;
  - a citation of a replaced decision: moved to the decision that replaced it,
    the only change to the doc line;
  - a decision whose intent a doc line already states without citing it: the
    citation added, the only change to the doc line;
  - a topic in force with parentheses: renamed by a new entry, as the `diary`
    rule says;
  - a plan item finished in every part, by commits named: removed from the plan;
  - a provisional decision whose work is done, by commits named: moved into the
    diary as the `diary` rule says, those commits as its `Commits`; whether a
    doc then carries it is checked with the rest by `--carried`.

- Leave these for the operator, changing nothing: a doc that contradicts a
  decision in force; a reversal the conversation does not show the operator
  choosing; a decision replaced by two; a decision `--carried` lists, since a
  new doc line is the operator's intent and so is a judgement that none is
  needed. For each, say whether a doc should carry it, and where, or why it
  needs none. Every plan finding not fixed above, every line found in section 3
  not yet true, every uncited exception, and every test set aside that section 6
  finds, is left too.

- Every wrap but an advisor's own makes `checks.md`'s section 4 **The checks
  again** here.

- Where the hh-advise session answers for the operator, each finding left for
  the operator is decided by hh-advise instead, and is not put in the plan for
  the operator: in a wrap run through `/hh-wrap-supervised`, of a client
  hh-advise supervises, and in hh-advise's own wrap while it supervises. Once
  section 6 has run, a client's wrap sends hh-advise every finding left from
  this section, every loose end from section 5, and every test set aside and new
  duplication set section 6 raises, in one message, each with where it is and
  the change proposed, and waits for its answers; hh-advise's own wrap decides
  its own as `/hh-supervise` has it decide anything else. For each, the wrap
  then does what the answer says before it commits: makes the fix, writes the
  plan task the answer calls for, as the answer words it, or leaves it as it is
  where the answer is to keep it, such as a test set aside or a copy hh-advise
  agrees to keep, recorded where the rule on it says. Only a finding whose
  answer stays the operator's under `/hh-supervise`, such as a change to a
  project's rules packs, goes into the plan as below. Once the answers are done,
  every wrap but an advisor's own runs `checks.md`'s **Mechanical checks**
  again, since a fix they call for can change docs and the diary after that run.

- Put every finding in the session summary entry, each with where it is and
  whether it was fixed, or, where hh-advise answered it, what it decided and
  what the wrap did; with none, the entry says the check found nothing, and an
  advisor's own wrap's names the checks it left out, as above. The change
  proposed for a finding left in the plan goes in its plan line alone.

- Each finding left for the operator, and not decided by hh-advise as above,
  goes into the plan, with no agreement asked: one that belongs to a task
  already there is added to that task, and any other is a line of its own at the
  top of the plan's list of work, above every other item. The line says what was
  found, where, and the change proposed, so it can be settled without the diary.
  An earlier wrap's lines stay, above an update's migration item too. The commit
  that settles a finding removes its line.

  ```markdown
  - **Wrap finding**: <what was found and where>. Proposed: <the change>.
  ```

- A client, a session in a worktree of its own that works with an advisor
  through `/hh-connect`, adds its own `Wrap finding` lines and `## Later` tasks
  as this skill asks, and changes no other session's task, since another session
  may be changing it: a finding that belongs to another task goes in its report
  to the advisor, not into that task, and the summary entry says so, as does an
  answer of hh-advise's that changes another task. A session on the project's
  checkout adds it to the task as above.

## 5. Decide the session's loose ends

- Go back over the whole session, this conversation and the messages from other
  sessions, for what it leaves undone:

  - something this session promised or owes, to the operator or another session;
  - a question the operator asked that has no answer, or a question put to the
    operator that has none;
  - a finding from the operator, an advisor or the advisor's review agent that
    is not settled;
  - anything put off to a later commit, such as what the commit that builds a
    task must also write;
  - a general lesson learned in the session that belongs in a rules pack's skill
    and has not been sent.

- Where hh-advise answers for the operator, each goes to it with section 4's
  findings and is done as it answers, as section 4 says, and what its answer
  leaves for the operator goes under `## Later` as below. Otherwise decide each,
  with no agreement asked, wherever a reasonable decision can be made, and do
  what the decision calls for in the wrap: finish it where it is small, add what
  is to be done to the task it belongs to, or say in the report why nothing is
  owed. One that, after careful thought, cannot be settled without the
  operator's answer goes under `## Later` as a task of its own, led by a short
  name in bold, holding what is undone, who it is owed to or waits on, and the
  question that settles it. No line for it goes at the top of the plan, since
  the top of the plan is the next task. A client's loose end that belongs to
  another task goes in its report to the advisor instead, as section 4 says of a
  finding.

- Say in the report each loose end, what was decided and done, and each put
  under `## Later`.

## 6. Record the metrics

Every wrap but an advisor's own makes `checks.md`'s section 6, read as section 4
says of that file. An advisor's own wrap records no figures, since its clients'
wraps recorded them for the work its round merged: its summary entry carries no
`Metrics:` paragraph and no `Tests set aside:` line, and its report has no
`Change:` lines and says the metrics were left to its clients' wraps.

## 7. Review the whole plan

- Read every task in the plan, `## Waiting` and `## Later` included, against the
  project as it now stands, not only this session's work: the code, the docs,
  the diary's decisions, and what other sessions and hh-rules have changed. Find
  each task that may be moot: done elsewhere, overtaken by a decision, its
  reason gone, or waiting on something that no longer applies. Leave out the
  tasks section 4 already reported.
- Decide each, with no agreement asked: a task that is moot is removed from the
  plan, and the report names it and why; one that, after careful thought, the
  wrap cannot decide is moved under `## Later`, with the question that settles
  it, unless it is there already. Where hh-advise answers for the operator, a
  client's wrap sends each with section 4's findings in its one message and does
  as the answer says, and what the answer leaves for the operator goes under
  `## Later`. The wrap lists no task a short discussion could settle: such a
  task is raised in a planning session, an hh-advise session's focus picked for
  the plan.

## 8. Commit

- Append `Wrapped at <commit noted in step 1>` to the session summary entry.

- Commit and push with `hh-wrap-commit <path>...`, naming the diary files, the
  cleaned docs, the docs whose citations step 4 fixed and the plan, each path
  written out. It commits, then runs `hh-push-check`, as its header says. Act on
  its last line and exit:

  - `pushed: origin <branch>`, with exit 0: the repository `origin` names is
    private or internal, and the branch is pushed.
  - `stopped: stage`, `stopped: checks` or `stopped: commit`, with exit 1:
    nothing was committed. Fix what the output above it reports and run the
    script again, or, where the fix is not the wrap's to make, report it and
    push nothing.
  - `not pushed: read first`, with exit 3: the commit is made, and the push
    check's output above it opens with `read first:`: the repository is public,
    or its visibility could not be read. Read everything the push would make
    public, as the principles say: the commits the remote lacks with their
    changes, for secrets and infrastructure details the hooks do not know, such
    as a secret in a format gitleaks lacks or a server not in the operator's
    patterns. Run the first three commands it prints, each in a call of its own:
    a fetch, a `git log` that writes the commits to a file, and a `wc -l` that
    counts the file's lines. Then read the file with the Read tool, in parts
    with `offset` and `limit` where it is long, until the line `wc` counts has
    been read, since the Bash tool gives a long output only as a short preview,
    the rest in a file it names, and the preview can be taken for the read. Run
    the push it prints only where the three commands exit 0, every line of the
    file was read, and the read shows no secret and no infrastructure detail;
    otherwise do not push. A Read that refuses or fails is a read not done. Once
    the read is done, pushed or not, run the `rm -f <file>` it prints last, by
    the literal path, since the file holds every change the push would publish,
    a secret the read found among them.
  - `not pushed`, with exit 2: the push check refused, its `no push:` line above
    naming why, or the push failed, its message above. Push nothing, and report
    it.

  Any other last line or exit, or a missing script, is no answer: do not push.
  The script is not run again once it has printed `committed:`.

- Report: the metrics from step 6 and the tests set aside it found, or that it
  could not count them, or, in an advisor's own wrap, that they were left to its
  clients' wraps, then entries written, docs cleaned, the commit hash, step 4's
  findings, in an advisor's own wrap with the checks of `checks.md` it left out,
  each with where it is and whether it was fixed or added to the plan, or, where
  hh-advise answered it, what it decided and what the wrap did, step 5's loose
  ends, each with what was decided and done, or that it went under `## Later`,
  or what hh-advise decided and what was done, and step 7's tasks that may be
  moot, each removed with why or moved under `## Later` with its question; or,
  for each, that it found none; and what was pushed, or why nothing was, with
  what the read found where it stopped the push.
