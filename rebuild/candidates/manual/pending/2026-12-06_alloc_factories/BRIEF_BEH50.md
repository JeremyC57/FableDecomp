# Agent BEH50 (2026-12-07): the behaviour lane after BEH49

You replace agent BEH49 (its uWH / uFP / uTG / uGA / uTP / uPS / uLS landed, `batches/2026-12-07_landing_beh49_*`; nf293 closed; your worktree
HEAD is the later landing commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH49.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `BEH50`). Workspace
   `$S/w23/agentBEH50` (write only there); worktree `$S/w23/wt_BEH50` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-07_landing_beh49_uWH/README.md`** (rulings R49-1 to R49-4, the open list) and its
   AGENT_NOTES.md / HELD.tsv / NAME_FIXES.tsv; the BEH48 record `2026-12-07_landing_beh48_uAC1/README.md` (DERIVED_skipped_multitarget.tsv).
3. **`$S/w23/agentBEH49/`** (NOTES.md, tools/), read-only: copy what you use. Shared coordinator tools: `$S/w23/tools/`.

## Rules you inherit
As BRIEF_BEH49. Header set: BEH49's plus every action / sequence header BEH49 changed. stlport/fable_containers.h is the def lane's (the
mem_fun1_t / binder2nd / bind2nd request for 0x00525CD0 is routed to DEF42; leave 0x00525CD0 until it lands). Before editing a header not named
here, check it is not in BRIEF_DEF41.md's set and say which in NOTES. land_check has no T3PORT switch: give the exact T3 line to retire in
T3_PULL.tsv, or ask for a re-key; never hand back a run that passes only with a patched land_check. A made-up name you keep needs a
DESCRIPTIVE_NAMES line. Never use pkill. Never write a landed address in `0x` form in a proposed T3 line. A relabel.tsv has no header line.
Never propose a table line binding a made-up spelling, giving an address a second spelling, or making a symbol multi-target. Derived `??_E`
slot lines are never applied. Never leave a background job running when you hand back. Evidence files hold address + mnemonic only.
**Every** grade, compile, hdrcheck, pk_all, vtgate and land_check call waits while `$S/LANDING_IN_PROGRESS` exists. DEF41 runs at the same
time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. **BEH49's leads:** CastPhysicalShieldSpell `??_G` 0x008BDDC0; the GetDef stand-in definers 0x008BC790 / 0x008BCA00 (also a pointer-form
   ctor) / 0x008BCBE0 (GETDEF_GLOBAL_BODY, BEH49 NOTES); the WillForcePushLongRange allocator 0x008B6450.
2. **The 11 base-slot derived lines** (landing beh48 `DERIVED_skipped_multitarget.tsv`): declare the derived overrides (Clone / FinishAction
   / FrameUpdate / Initialise / IsAlwaysPhysicsPushableBySelfAvoidance) in the headers whose vftables carry them, so each slot derives its own
   PDB spelling, and respell any made-up self at those addresses.
3. The older `PRIORITY beh49` lines: the 0x00859A20 FinishAction callers; 0x008CC310 / 0x008CC330; 0x0073E940 / 0x0073E9A0; the CCombatSequence
   OnCreate pass; 0x00906A80 / 0x009081F0 / 0x0097CF90; 0x006F7FD0 / 0x006F8030 / 0x006F7FB0 / 0x009084F0; 0x00863110.
4. 0x00693B30 / 0x00693C70; 0x008CCD70 + 0x008CCC10; 0x00C26240; 0x009624D0, 0x0096FCD0 / 0x0096FF10; SetKiller + OnDie; the pool
   (`$S/w23/beh_unlanded.tsv`, 57 rows).

Every new row: strict headers + strict leaf, the relocation-symbol check, pk_all vs HEAD (symeq every gained NEQ pick-any copy at a table
address), vtgate2 (VTG_EXTRA with the run's SELF_SYMBOLS when the run respells its own slot rows); hdrcheck2 `=same` plus the includer proof;
a scan of every respelt symbol's retail callers. No git; write only under `$A`; kill only your own PIDs. Hand back per run and per batch with
NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv, HELD.tsv, EXPECTED_MOVES_ALL.tsv (net
moves, header line) and the landing order. End with a short report.
