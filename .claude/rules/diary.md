---
paths:
  - diary/**
---

# Diary format

- There is one file per day, named for it: `diary/YYYY-MM-DD.md`. An entry goes
  in the file for the day it is written, created if it does not exist. A new
  file opens with the line `# Diary`, because markdownlint wants a top-level
  heading on a file's first line. Older files that span several days stay as
  they are.

<!--
(diary decision 2026-11-01: one diary file per day)
(diary decision 2026-11-01: title line in diary files)
-->

- The diary is append-only. Earlier entries are never edited; a correction is a
  new entry. The one exception is an entry not yet pushed that would publish a
  secret or the operator's infrastructure: it is edited before the push, since a
  correction would only publish what it corrects.

<!--
(diary decision 2026-11-16: unpushed diary entries cleaned before publishing)
-->

- Every session gets a summary entry:

  ```markdown
  ## YYYY-MM-DD: Session summary: <short title>

  <what was worked on and what came of it: what was built or changed, what was
  tried and failed, problems found, test results and numbers worth keeping>
  ```

- An entry names no next task: what is not implemented goes in the plan, as the
  principles say.

<!--
(diary decision 2026-11-12: what is true and what is planned)
-->

- Any other notable event can have its own entry, with a dated heading and plain
  prose.

- A mistake gets an entry only where the entry does a job: it corrects something
  an earlier entry states wrongly, records a decision made in the operator's
  stead, or gives a result. A slip that left nothing wrong in the records gets
  none, and neither does who found it. A lesson worth keeping goes where it
  acts: a rule, a skill or a check.

<!--
(diary decision 2026-11-21: which mistakes the diary records)
-->

- A decision is a choice that was made: a reason given, an alternative tried or
  rejected, or a later reversal. A line that states intended behaviour with none
  of those is intent, and needs no diary entry or citation.

<!--
(diary decision 2026-11-01: what counts as a decision)
-->

- A decision is its own entry, a diary decision, marked so it can be found by
  grep:

  ```markdown
  ## YYYY-MM-DD: CC_DIARY_DECISION: <topic>

  - Options considered: <each option>
  - Chosen: <option>, because <reason>
  - Rejected: <option>, because <reason>
  - Commits: <short hashes of the commits that carried it out or tried the
    rejected options>
  - Replaces: <diary file>, <topic>
  - CC_NO_DOC: <why no doc carries it>
  ```

  A decision recorded in the commit that carries it out cannot give that
  commit's hash, and writes `Commits: the commit that adds this entry`.

  `Replaces` appears whenever the decision overrides an earlier one whole,
  whatever its topic, with one line for each decision it overrides. A decision
  that changes only part of an earlier one, such as an exception to it, states
  only the change, with a `- Changes: <diary file>, <topic>` line in place of
  `Replaces`; the earlier one stays in force for the rest and keeps its
  citations, and a doc line on the changed part cites the new one. A decision
  that moves a set of files states the move once, naming the old place and
  listing the decisions in force that name it; those decisions stay in force,
  read with the new place, and are not restated. A topic contains no
  parentheses, because docs cite a decision as
  `(diary decision YYYY-MM-DD: <topic>)`. A topic is renamed by a new decision
  entry that restates the decision under the new topic, with a `Replaces` line
  naming the old one. The marker appears only in decision headings, so
  `command grep -n "^## .*CC_DIARY_DECISION" diary/*.md` is the index of
  decisions, oldest first, since the shell sorts the file names and they are
  dates, and GNU grep keeps that order; `grep -r` and the Bash tool's own `grep`
  function do not. Mention the marker nowhere else in the diary.

<!--
(diary decision 2026-10-31: recording history and decisions)
(diary decision 2026-11-11: a decision's own commit)
(diary decision 2026-11-01: decision chains in the diary)
(diary decision 2026-11-24: partial overrides state only the change)
(diary decision 2026-11-14: a move of files stated once)
(diary decision 2026-11-01: renaming a decision topic)
-->

- A provisional decision is a choice in the design of a task not yet done: an
  item `- CC_PLAN_DECISION: <topic>` nested under its task in `PLAN.md`, holding
  the operator's words and a diary decision's lines but `Commits`, its topic
  under the same rules as a diary decision's. While in the plan it is edited in
  place when the operator changes it, and keeps no history: its `Replaces` lines
  name only the diary decisions in force it will override once built, and its
  rejected options only those turned down in settling it. The commit that does
  the work moves each into the diary as a decision entry, its heading in place
  of the marker, and removes it from the plan. The plan's marker never appears
  in the diary, and `hh-drift` reports one left behind.

<!--
(diary decision 2026-11-13: provisional decisions in the plan, and what the wrap
fixes there)
-->

- The commit that does planned work removes its plan item and splits each
  decision: the docs get what was decided and any reason a later session would
  need to avoid undoing it; the diary gets the options considered and why the
  others were rejected. An option rejected for good that is likely to be
  proposed again goes in the docs as not done, with its reason. A doc line that
  carries a decision cites the newest diary decision on it by date and topic, as
  the principles say.

<!--
(diary decision 2026-11-01: where a decision's reason lives)
(diary decision 2026-12-03: a decision's mechanics said once, in the diary rule)
(diary decision 2026-11-01: docs cite the decisions they carry)
(diary decision 2026-12-03: citations in a CLAUDE.md or rule held in a comment
after the passage)
-->

- Every decision in force is carried: a doc line, or a code comment, cites it,
  or its entry ends with a `CC_NO_DOC` line giving the reason none does, such as
  a decision about how one piece of work was done. The plan is never that
  reason: it holds only what is not yet true, and a decision in force is true
  now. A decision later found to need no doc gets the line in a
  `Correction to <topic>` entry; one later found to need a doc gets the doc
  line, which carries it whatever the mark says. `hh-drift --carried` checks
  this. `CC_NO_DOC` appears only as the lead of that line.

<!--
(diary decision 2026-11-12: what is true and what is planned)
(diary decision 2026-11-03: every decision cited or marked docless)
-->

- Citations in the shared rules and skills that hh-rules provides name decisions
  in hh-rules' diary, not the project's.

<!--
(diary decision 2026-11-03: citations in shared files, none in copied files)
-->

- A decision recorded after the fact says when and where it was made, and gives
  only what is known: options and rejections that were not recorded are written
  as `not recorded`.

- A missing or wrong `Replaces` line is fixed by a later entry, since earlier
  entries are never edited:

  ```markdown
  ## YYYY-MM-DD: Correction to <topic>

  - Replaces: <diary file>, <topic>
  ```

  `<topic>` in the heading is the decision being corrected. No heading repeats
  within a file, which markdownlint's MD024 refuses, so a further correction to
  the same topic on the same day is headed
  `## YYYY-MM-DD: Further correction to <topic>`, and is read as a correction
  like the first. MD024 stays on for the diary, since it catches real repeats,
  such as an entry pasted twice. Where several decisions share the topic, a
  correction speaks for the latest written before it that no earlier correction
  withdrew, so after a restatement is withdrawn, a later correction reaches the
  decision its withdrawal restored. Anything that follows the chain of decisions
  reads these entries too.

<!--
(diary decision 2026-11-27: a further same-day correction given its own heading)
(diary decision 2026-11-13: a correction after a withdrawal reaches what it
restored)
-->

- A decision that should not have been recorded, such as one on work not yet
  done, is withdrawn by a correction carrying a `- Withdrawn: <reason>` line. It
  is then no longer in force, as a replaced decision is: nothing carries it, and
  no doc cites it. Its `Replaces` lines lapse with it, so each decision it
  replaced is in force again and is carried as any other is; a provisional
  decision that takes the withdrawn one's place in the plan names them in its
  own `Replaces` lines. One that a new choice overrides is replaced instead.

<!--
(diary decision 2026-11-13: withdrawing a decision that replaced others)
-->

- A decision in force that is only partly built is replaced by a new entry
  recorded after the fact that restates only what is built, so every decision in
  force is true of the project. Each unbuilt choice it held goes into its plan
  task as a provisional decision, with the operator's words and the reasons and
  rejections that bear on it, since the plan is then the only place it survives.

<!--
(diary decision 2026-11-13: a partly built decision restated to its built part)
-->

- An entry written by `/hh-wrap` ends with `Wrapped at <commit>`, the commit the
  wrap started from, and carries the `Metrics:` paragraph that `hh-metrics`
  prints, word for word, so the next wrap can compare against it; only an
  advisor's own wrap's entry leaves the `Metrics:` paragraph out, since its
  clients' wraps recorded the metrics. What comes after the wrap, such as a
  go-ahead given once its entry is written, is a dated entry of its own, never a
  line added below `Wrapped at`.

<!--
(diary decision 2026-11-20: what follows a wrap is its own diary entry)
(diary decision 2026-12-11: the wrap's commit-checked steps and metrics skipped
by an advisor's own wrap)
-->
