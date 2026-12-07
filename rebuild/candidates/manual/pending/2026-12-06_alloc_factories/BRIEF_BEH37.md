# Agent BEH37 (2026-12-07): the behaviour lane after BEH36

You replace agent BEH36 (its uOB / uHQ / uMF landed, `batches/2026-12-07_landing_beh36_*`: T3 nf324 / nf314 closed; your worktree HEAD is
the later landing commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH36.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `BEH37`). Workspace
   `$S/w23/agentBEH37` (write only there); worktree `$S/w23/wt_BEH37` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-07_landing_beh36_uOB/README.md`** (rulings 1-6, the open list) and its AGENT_NOTES.md /
   HELD.tsv / NAME_FIXES.tsv; the BEH32 record `2026-12-07_landing_beh32_uUA/README.md` (ruling 2).
3. **`$S/w23/agentBEH36/`** (NOTES.md, tools/), read-only: copy what you use. Shared coordinator tools: `$S/w23/tools/` (ppid.py,
   slotscreen.py, symeq.py, vtgate2.py).

## Rules you inherit
As BRIEF_BEH36. Header set: BEH36's plus CCreatureAction_GeneralInterruptedAttack.h and CCreatureAction_WaspQueenLashOutAttack.h. Before
editing a header not named here, check it is not in BRIEF_DEF30.md's set and say which in NOTES. A TABLE_CHANGES line witnessed by a row
outside your run goes in HAND_TABLE_CHANGES.tsv. Derived `??_E` slot lines are never applied; list any derived slot line that would move a
status in EXPECTED_MOVES. Evidence files hold address + mnemonic only. **Every** grade, compile and land_check call waits while
`$S/LANDING_IN_PROGRESS` exists. Keep the workspace small. DEF30 runs at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. The CONFLICT slot selves 0x00857D10 GetWeaponTrailUsedInStrikeAction and 0x008C5E90 CCreatureAction_WaspQueenDie::Clone; SetKiller
   0x00669230 with its binder 0x00663F50 (one unit); the 0x006E0DE0 Detach access unit (0x006E0AF0 / 0x006E0DB0).
2. The binders still emitting made-up forms: 0x00962A90 (moves 0x006EDC50), 0x0097DA40, 0x00859A20's binders (landing_beh36_uOB NAME_FIXES).
3. 0x009212C0 and 0x0093D180 full ports; 0x008FD010 IsStopping only if the CAIBrain +0x05 member gets a PDB name.
4. The behaviour pool rows in `$S/w23/beh_unlanded.tsv`, smallest first, each with its callee ctor port where the landed self takes `CThing*`
   for the PDB `CThing&` (0x00742710 RN-W2B-1 and 0x00742850 T3 nf455 b2h stay held).

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD (symeq every gained NEQ pick-any copy at a
table address), vtgate2; hdrcheck2 `=same` plus the includer proof. No git; write only under `$A`; kill only your own PIDs. Hand back per run
and per batch with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv, HELD.tsv and the
landing order. End with a short report.
