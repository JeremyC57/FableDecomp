# Probes behind the third-case verdict (rerun 2026-12-15 with FABLE_ROOT = the kit worktree)

Earlier runs of probes 1 and 2 (and the minimal probe) were compiled with FABLE_ROOT on the shared checkout, because the lane env.sh
sets it after an earlier export. Those headers equalled HEAD, but every probe below was run again with FABLE_ROOT on the worktree.
Probe 2 carries a positive control: the overlay header defines FABLE_PROBE_OVERLAY_APPLIED and the probe source `#error`s without it.

| row | HEAD copy | probe 1: `inline CScriptThing::~CScriptThing() {}` after the include | probe 2: header overlay with an in-class `virtual ~CIsThingConscious() {}`, row's out-of-class inline removed |
|---|---|---|---|
| 0x00CDD6B0 (25-byte copy) | 25 bytes | leaf DIFFERENT (1012 -> 983 bytes); copy 84 bytes | overlay applied (control passes); leaf IDENTICAL; copy still 25 bytes |
| 0x00D3E2E0 (14-byte copy) | 14 bytes | not applicable: the row already defines ~CScriptThing inline (redefinition error) | overlay applied; leaf DIFFERENT (9440 -> 9488 bytes); copy 73 bytes |
| 0x00E16A80 (no copy; local model) | none | leaf DIFFERENT (199 -> 251 bytes); no copy | not applicable: the row does not include the shared header |

The verdict does not change: no spelling removes the copy without changing a graded leaf; making ~CScriptThing inline changes leaves; the
in-class form still emits the copy (as the minimal probe in vc71_probe/ predicts for any by-value destruction).
