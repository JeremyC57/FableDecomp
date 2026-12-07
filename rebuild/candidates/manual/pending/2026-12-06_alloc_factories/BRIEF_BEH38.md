# Agent BEH38 (2026-12-07): the behaviour lane after BEH37

You replace agent BEH37 (its uVE / uDT / uWC landed, `batches/2026-12-07_landing_beh37_*`; uSK held; your worktree HEAD is the later
landing commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH37.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `BEH38`). Workspace
   `$S/w23/agentBEH38` (write only there); worktree `$S/w23/wt_BEH38` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-07_landing_beh37_uVE/README.md`** (rulings 1-4, the open list) and its AGENT_NOTES.md /
   HELD.tsv / NAME_FIXES.tsv / `held_uSK/`; the BEH32 record `2026-12-07_landing_beh32_uUA/README.md` (ruling 2).
3. **`$S/w23/agentBEH37/`** (NOTES.md, runs/uSK, tools/), read-only: copy what you use. Shared coordinator tools: `$S/w23/tools/` (ppid.py,
   slotscreen.py, symeq.py, vtgate2.py).

## Rules you inherit
As BRIEF_BEH37. Header set: BEH37's plus CAIStateGroup_VersusEnemyBase.h, CThingDeadCreature.h and CTCDParticleEmitter.h. Before editing a
header not named here, check it is not in BRIEF_DEF31.md's set and say which in NOTES. A TABLE_CHANGES line witnessed by a row outside your
run goes in HAND_TABLE_CHANGES.tsv. Derived `??_E` slot lines are never applied; list any derived slot line that would move a status in
EXPECTED_MOVES. Never leave a background job running when you hand back. Evidence files hold address + mnemonic only. **Every** grade,
compile and land_check call waits while `$S/LANDING_IN_PROGRESS` exists. Keep the workspace small. DEF31 runs at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. 0x00857D10 GetWeaponTrailUsedInStrikeAction onto the PDB callee spelling (ruling 4); the SetKiller unit 0x00669230 + the full OnDie
   0x00663F50 port (reuse `held_uSK/`).
2. The 0x0097DA40 unit (7 binding lines, 16 callers) and the 0x00859A20 callers.
3. 0x009212C0 and 0x0093D180 full ports.
4. The behaviour pool rows in `$S/w23/beh_unlanded.tsv`, smallest first, each with its callee ctor port where the landed self takes `CThing*`
   for the PDB `CThing&` (0x00742710 RN-W2B-1 and 0x00742850 T3 nf455 b2h stay held).

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD (symeq every gained NEQ pick-any copy at a
table address), vtgate2; hdrcheck2 `=same` plus the includer proof. No git; write only under `$A`; kill only your own PIDs. Hand back per run
and per batch with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv, HELD.tsv and the
landing order. End with a short report.
