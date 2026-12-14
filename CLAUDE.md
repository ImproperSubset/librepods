# librepods (personal fork)

The work here is the Qt Linux app in `linux/`, run daily on this machine. The
Android app and the rest of the tree are upstream's and stay untouched, except
for the files hh-rules and this project's records add, and the two lines at the
end of the root `.gitignore`.

## Branches and remotes

- `upstream` is kavishdevar/librepods; `origin` is ours
  (ImproperSubset/librepods). Push only to `origin`. Fixes are cherry-picked
  from `upstream`; its releases are not merged. The remote keeps that name
  because it puts the project on hh-rules' fork route.

<!--
(diary decision 2026-12-14: the fork route for a project that cherry-picks)
-->

- `local/integration` is the branch that gets built and run. Work reaches it by
  a pull request on `origin`, one commit per fix, with `linux:` subjects.
- Upstream no longer maintains the Qt app (it points to the Rust rewrite on
  `linux/rust`) and closes Qt PRs, so fixes are not sent upstream. Open upstream
  PRs against `linux/` are still worth reading as a source of fixes.

## Build, run, logs

- Build: `cmake --build linux/build -j"$(nproc)"` (configured Release).
- The running app is the systemd user unit `librepods.service`, which executes
  `linux/build/librepods --hide`. Rebuilding does not reload it:
  `systemctl --user restart librepods`.
- Logs: `journalctl --user -u librepods`. The audio side is in the `wireplumber`
  and `pipewire` user units.
- There is no test suite; a change is checked by building, restarting the unit
  and reading the journal for the behaviour it should produce.

## Code

- The app talks to PipeWire through libpulse (`linux/media/`), never through
  `pactl` or `wpctl`.
- `linux/playerstatuswatcher.cpp` is a stale copy that is not compiled; the
  built one is `linux/media/playerstatuswatcher.cpp`.
- Key material from the AirPods (Magic Cloud Keys: IRK, encryption key) must
  never be logged, at any level — the journal is readable beyond this app.
- The app takes the AirPods from the phone only when a player starts here. It
  does not let them go when the phone starts, because nothing it can hear shows
  that: while they are connected here, neither their advertisement nor the
  phone's tells that the phone plays. It does not bring them over when the phone
  pauses, because the operator prefers the manual switch. Apple's vendor ID in
  BlueZ is not set to get either, because with it the AirPods dropped this
  machine.

<!--
(diary decision 2026-12-14: the AirPods move only when a player starts here)
-->

## Glossary

Terms used only in this project; shared terms are in the `glossary` rule.
