# Agent BEH49 (2026-12-07): the behaviour lane after BEH48

You replace agent BEH48 (its 13 runs landed, `batches/2026-12-07_landing_beh48_*`; your worktree HEAD is the later landing commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH48.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `BEH49`). Workspace
   `$S/w23/agentBEH49` (write only there); worktree `$S/w23/wt_BEH49` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-07_landing_beh48_uAC1/README.md`** (rulings R48-1 to R48-5, the open list) and its
   AGENT_NOTES.md / HELD.tsv / NAME_FIXES.tsv; the BEH47 record `2026-12-07_landing_beh47_uON1/README.md`.
3. **`$S/w23/agentBEH48/`** (NOTES.md, tools/, tmpl/), read-only: copy what you use. Shared coordinator tools: `$S/w23/tools/` (slotscreen.py,
   symeq.py, ppid.py, vtmi.py).

## Rules you inherit
As BRIEF_BEH48. Header set: BEH48's plus every action / sequence header BEH48 changed or created (WalkOutOf.h is hand-written on landing beh46
ruling 2's form). stlport/fable_containers.h is the def lane's. Before editing a header not named here, check it is not in BRIEF_DEF40.md's
set and say which in NOTES. 0x008B3350 landed in landing def38 (`ov`): drop that HEADER_REQUESTS line. land_check has no T3PORT switch: a
row keyed in T3_PORT_QUEUE is held; say which line it needs retired (T3_PULL.tsv, exact line) or re-keyed (RULINGS_NEEDED). A made-up name you
keep needs a DESCRIPTIVE_NAMES line. Never use pkill. Never write a landed address in `0x` form in a proposed T3 line. A relabel.tsv has no
header line. Never propose a table line binding a made-up spelling, nor an `add` giving an address a second spelling. Derived `??_E` slot
lines are never applied. Never leave a background job running when you hand back. Evidence files hold address + mnemonic only. **Every**
grade, compile, hdrcheck, pk_all, vtgate and land_check call waits while `$S/LANDING_IN_PROGRESS` exists. DEF40 runs at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. **The rest of nf293's family (keyed at 0x008BC8C0 since R48-1):** the slot selves first, then the rows they block. 0x00908D80 / 0x00908D90
   (Whisper IsValid; find the retail name of the target flag test), then `??_G` 0x008B4AE0 / 0x008B4B60; the six WillForcePushLongRange slot
   selves 0x008B5370..0x008B53C0 with a VIRTUAL_MODEL, then `??_G` 0x008B53D0; 0x008C63A0 PerformAction (model the +0x1C8 member from the PDB
   layout, never a pad guess) with the TrollAngryGroundPound ctor 0x00908000; the CastWillLightningSpell ctor 0x008BC8C0. Put nf293's line in
   T3_PULL when the last of them lands.
2. **The CCreatureAction `??_G` leads (R48-3):** 0x0097D130 / 0x008C0020 / 0x008C0040 and the nine in BEH48's NAME_FIXES (0x008B8760 ...
   0x0090A7C0), using the row helper's `new C(source)` through the FableWin implicit copy ctor; no inline ctor retail does not have. Each must
   byte-match with pk clean.
3. 0x009080B0 TrollProjectileAttack (pointer form) with its caller 0x009079C0; 0x008BB6F0 CastPhysicalShieldSpell; 0x00525CD0
   CThingManager::OnLevelsUnload (retires the R37-4 debt in 0x00525D90; STLport templates from fable_containers.h go through a HEADER_REQUESTS
   line to the def lane).
4. 0x00693B30 / 0x00693C70; 0x008CCD70 + 0x008CCC10; 0x00C26240; 0x009624D0, 0x0096FCD0 / 0x0096FF10; the public FinishAction callers;
   SetKiller + OnDie; the pool (`$S/w23/beh_unlanded.tsv`, 57 rows).

Every new row: strict headers + strict leaf, the relocation-symbol check, pk_all vs HEAD (symeq every gained NEQ pick-any copy at a table
address), vtgate2 (VTG_EXTRA with the run's SELF_SYMBOLS when the run respells its own slot rows); hdrcheck2 `=same` plus the includer proof;
a scan of every respelt symbol's retail callers. No git; write only under `$A`; kill only your own PIDs. Hand back per run and per batch with
NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv, HELD.tsv, EXPECTED_MOVES_ALL.tsv (net
moves) and the landing order. End with a short report.
