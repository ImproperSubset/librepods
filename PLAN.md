# Plan

- **Review the existing docs**: read each of the project's existing docs against
  the principles, as a whole set. They are `CLAUDE.md` alone: the project has no
  rules of its own, and `CLAUDE.md` names no reference or record file. `docs/`
  and the READMEs are upstream's documentation for people and are not reviewed.
  Each passage is held to the principles' "Docs and the diary", and where the Qt
  app's code has shared helpers, a path-scoped rule of the project's own, named
  `librepods-<topic>.md`, says where they live, by job. Checked by each passage
  of `CLAUDE.md` being kept, moved or cut with a reason, and every path and
  command it names being true.

## Later

- **Scan left on after another program's scan**: where another program, such as
  a desktop Bluetooth panel, is scanning when one of the app's 4 s scan windows
  starts, Qt does not count the scan as its own. If that program stops while the
  window is still running, Qt starts discovery for the app and does not stop it
  at the window's end, nor at any later one, so mice and keyboards cannot
  reconnect until the app restarts. If it stops after the window has ended, Qt
  no longer watches the adapter and nothing is left on. This is read from Qt
  6.12.1's source (`QtBluezDiscoveryManager` in `bluez5_helper.cpp`) and not
  tested. Reproduce it first: start a scan in another program, let one of the
  app's windows start, stop the other scan before that window's 4 s are over,
  and see whether the adapter's `Discovering` stays true through the app's idle
  gaps. The other scan hides the window's start in `Discovering`, so the window
  has to be timed from the app's 12 s cycle before that scan is started; a run
  where the stop missed the window shows nothing. A fix or an acceptance is
  decided on what that shows.

- **The AirPods come over when the phone pauses**: after a takeover stands back
  because the phone is playing, the app asks the AirPods again only when a
  player next starts here, so with a player here already playing they stay with
  the phone after it pauses. Issue #1 did not ask for a retry. The question for
  the operator: should the AirPods come to a player already playing here once
  the phone has paused, and after how long a pause, since a short one would take
  them from a phone paused only for a moment?

- **Quick returns with no takeover before them**: in the app's journal from
  2026-11-30 to 2026-12-14, the AirPods came back here within 20 s of a
  disconnect 19 times, 7 of them with no takeover logged in between, as on
  2026-12-05 at 23:08:17 and 23:08:50. What reconnects them is not known: BlueZ
  reconnecting after a lost link, the AirPods themselves and another program
  were not told apart. The question for the operator: do the AirPods still leave
  the phone unasked with the takeover standing back? If so, find the cause from
  the `bluetooth` unit's journal beside the app's; if not, drop this task.
