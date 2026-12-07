# Agent BEH51 (2026-12-07): the behaviour lane after BEH50

You replace agent BEH50 (its uWL / uSG / uFC / uDS / uSB landed, `batches/2026-12-07_landing_beh50_*`; your worktree HEAD is the later landing
commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH50.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `BEH51`). Workspace
   `$S/w23/agentBEH51` (write only there); worktree `$S/w23/wt_BEH51` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-07_landing_beh50_uWL/README.md`** (rulings R50-1 to R50-3, the open list) and its
   AGENT_NOTES.md / HELD.tsv / NAME_FIXES.tsv; the DEF42 record `2026-12-07_landing_def42_tc/README.md` ("For the BEH lane": the
   mem_fun1_t / bind2nd macros).
3. **`$S/w23/agentBEH50/`** (NOTES.md, tools/), read-only: copy what you use. Shared coordinator tools: `$S/w23/tools/`.

## Rules you inherit
As BRIEF_BEH50. Header set: BEH50's plus every header BEH50 changed (incl. engine/CCombatSequenceBase.h `_STATREGISTERCLASS`). stlport/ and
fable_algorithm.h are the def lane's: use DEF42's opt-ins as they are, and ask for more through HEADER_REQUESTS. Before editing a header not
named here, check it is not in BRIEF_DEF43.md's set and say which in NOTES. land_check has no T3PORT switch: give the exact T3 line to retire
in T3_PULL.tsv (no header line), or a re-key as old / new line files; never hand back a run that passes only with a patched land_check. No run
may make another landed row's object newly NEQ (R41-1). A made-up name you keep needs a DESCRIPTIVE_NAMES line. Never use pkill. Never write a
landed address in `0x` form in a proposed T3 line. A relabel.tsv has no header line. Never propose a table line binding a made-up spelling,
giving an address a second spelling, or making a symbol multi-target. Derived `??_E` slot lines are never applied. Never leave a background
job running when you hand back. Evidence files hold address + mnemonic only. **Every** grade, compile, hdrcheck, pk_all, vtgate and land_check
call waits while `$S/LANDING_IN_PROGRESS` exists. DEF43 runs at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. **0x00525CD0 CThingManager::OnLevelsUnload** (unblocked by landing def42 hb: define `FABLE_RETAIL_STLP_MEM_FUN_PTR`,
   `_MEM_FUN1_PTR`, `_BIND2ND`, `_FOR_EACH_BODY`); retires the R37-4 debt in 0x00525D90; its callee 0x005271B0's made-up name.
2. **BEH50's NAME_FIXES leads:** 0x006F8180, 0x006F8980, 0x006F8390, 0x008C9F40, 0x008EDB90, 0x008EDBD0, 0x008ED650, 0x0073D860, 0x00861E00.
3. **The other 62 CreateSeq* / Create factories** on uFC's form (`_STATREGISTERCLASS`), in runs of related rows.
4. The 0x00859A20 public-FinishAction callers (about 30 rows, one port family); the older `PRIORITY beh51` lines; 0x00693B30 / 0x00693C70;
   0x008CCD70 + 0x008CCC10; 0x00C26240; 0x009624D0, 0x0096FCD0 / 0x0096FF10; SetKiller + OnDie; the pool (`$S/w23/beh_unlanded.tsv`, 57 rows).

Every new row: strict headers + strict leaf, the relocation-symbol check, pk_all vs HEAD (symeq every gained NEQ pick-any copy at a table
address; a changed already-NEQ copy goes in RULINGS_NEEDED), vtgate2 (VTG_EXTRA with the run's SELF_SYMBOLS when the run respells its own slot
rows); hdrcheck2 `=same` plus the includer proof; a scan of every respelt symbol's retail callers. No git; write only under `$A`; kill only
your own PIDs. Hand back per run and per batch with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv,
DESCRIPTIVE_NAMES.tsv, HELD.tsv, EXPECTED_MOVES_ALL.tsv (net moves, header line) and the landing order. End with a short report.
