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
  a desktop Bluetooth panel, is scanning when one of the app's scan windows
  starts, Qt does not count the scan as its own. When that program stops, Qt
  starts discovery for the app and never stops it, so mice and keyboards cannot
  reconnect until the app restarts. This is read from Qt 6.12.1's source
  (`QtBluezDiscoveryManager` in `bluez5_helper.cpp`) and not tested. Reproduce
  it first: start a scan in another program, let one of the app's windows start,
  stop the other scan, and see whether the adapter's `Discovering` stays true
  through the app's idle gaps. A fix or an acceptance is decided on what that
  shows.
