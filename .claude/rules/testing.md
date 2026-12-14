---
paths:
  - '**/*.{py,ts,tsx,js,mjs,cjs,sh,bats}'
  - '**/bin/**'
  - hooks/**
  - scripts/**
  - tests/**
  - test/**
  - prek.toml
  - '**/pyproject.toml'
  - '**/package.json'
  - .jscpd*
  - eslint.config.js
  - vitest.config.*
  - .github/workflows/**
---

# Testing

How tests and quality checks are run, written and reported. This rule loads when
a session reads or edits code, a script, a test, or a file where a check is
configured; a session that reviews such work without opening those files, such
as from a diff, reads it by its path, `.claude/rules/testing.md`.

<!--
(diary decision 2026-12-04: the Testing rules loaded only with code, scripts
and check configs)
(diary decision 2026-12-04: the Testing rule's patterns widened by the client
survey)
(diary decision 2026-12-04: the Testing rule loaded on a package.json at any
depth)
-->

- When a test cannot be made to pass honestly, stop and report it: what fails,
  what was tried, and what is still unknown. That report is a successful
  outcome. Hiding a failure is the worst outcome there is, worse than any
  failure.

<!--
(diary decision 2026-10-31: enforcing test discipline)
-->

- A test is never skipped. A test that is wrong is fixed, or deleted with the
  operator's agreement. A skip in the code is raised by `/hh-wrap` for
  discussion, never refused at commit, since a refused skip leaves weakening the
  test as the cheapest way past.

<!--
(diary decision 2026-11-24: tests set aside counted by the test runner, each
listed by name)
-->

- A test or check is never weakened to make it pass without the operator's
  agreement: no loosened assertion, raised timeout, retry, `|| true`, ignored
  exit status or swallowed error.

- A test's expected value comes from outside the code under test: worked out by
  hand or in closed form, read from a source such as a specification or the
  document the code reads, or computed by another program. Where no such source
  exists and the value is taken from the code's own output, as for a golden
  file, the report says so and names what was checked of the value. A changed
  expected value comes with why the old one was wrong.

<!--
(diary decision 2026-11-24: a test's expected value from outside the code under
test)
-->

- Code is never removed, stubbed or disabled to make a test pass. When working
  code and a test disagree, that is a finding to report.
- A failing test is a real failure until shown otherwise. Calling it
  pre-existing is a claim that needs evidence: the same failure on the base
  commit.
- A test that fails intermittently is a defect, usually a race or shared state
  in the test or the code, and is fixed like any other failure. It is never
  retried until it passes.
- Before work is reported done, run the tests that cover it and name them in the
  report. Tests not run, or failing, are said first.
- A test added or changed for a change in behaviour is run against the code as
  it was before the change, and the report of the work, and the pull request's
  description where there is one, names each such test, the command that ran it,
  and that it failed. Two cases are said as what they are: a test that fails
  there only because it imports what the change added, and a refactoring's
  tests, which pass on the old code. Where the work is reviewed from the
  session's transcript, as a client's is by the hh-advise session, the run's
  real output there is what the review reads.

<!--
(diary decision 2026-11-22: a new test's failing run named in the report and
read in the transcript)
-->

- A change to a script whose failure would show at its first use, such as a new
  name for a command or a changed option, is checked by running it, with the run
  shown in the report. It gets no new test suite, test tool or commit hook. A
  script gets automated tests where a wrong answer would go unseen or cost more
  than a rerun, such as one whose output a review or another script relies on.

<!--
(diary decision 2026-11-24: script tests matched to the change)
-->

- Test code is held to the standard of the code it tests: the same type checks
  and lint rules, with exceptions only where a test truly differs, such as
  pytest's plain `assert`, and repeated setup factored into shared helpers
  rather than copied. Being test code excuses neither weak typing nor
  duplication.

<!--
(diary decision 2026-11-01: test code standard)
-->

- Quality tools such as duplication or dead-code checkers are tests of the work
  and get the same honesty: a finding is a success, because it caught something
  to look at. Findings are never suppressed, excluded, or worked around by
  reshaping code without the operator's agreement, and a report of a passing
  check names what it does not cover.

<!--
(diary decision 2026-10-31: quality metrics)
-->

- Metrics such as test coverage and code duplication are reported to the
  operator as numbers. They are never held to a threshold. Nothing is excluded
  from what they measure except with the operator's agreement, in the tool's
  config, with the reason beside it. What to do about a number is decided with
  the operator, or with the hh-advise session while it supervises, as for a
  wrap's findings.

<!--
(diary decision 2026-11-23: the wrap resolves its findings where hh-advise can
answer)
-->
