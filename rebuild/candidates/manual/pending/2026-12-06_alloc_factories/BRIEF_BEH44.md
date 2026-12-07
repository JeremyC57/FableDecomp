# Agent BEH44 (2026-12-07): the behaviour lane after BEH43

You replace agent BEH43 (its uAU / uAF / uMS2 / uBV landed, `batches/2026-12-07_landing_beh43_*`; your worktree HEAD is the later landing
commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH43.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `BEH44`). Workspace
   `$S/w23/agentBEH44` (write only there); worktree `$S/w23/wt_BEH44` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-07_landing_beh43_uAU/README.md`** (rulings 1-3, the open list) and its AGENT_NOTES.md /
   HELD.tsv / NAME_FIXES.tsv; the BEH42 record `2026-12-07_landing_beh42_uBA/README.md`; the BEH37 record (`held_uSK/`).
3. **`$S/w23/agentBEH43/`** (NOTES.md, tools/) and `$S/w23/agentBEH39/tools/` (pooltri2.py), read-only: copy what you use. Shared
   coordinator tools: `$S/w23/tools/`.

## Rules you inherit
As BRIEF_BEH43. Header set: BEH43's plus engine/CTCCreatureModeManager.h (add-only opt-ins), CCreatureAction_BalverineBreakOffFromCombatLong.h
and CCreatureAction_BalverineCorneredJumpIntoSky.h. Before editing a header not named here, check it is not in BRIEF_DEF36.md's set and say
which in NOTES. The `??1` recipe is the qualified call to the implicit destructor (ruling 1). A made-up name you keep needs a
DESCRIPTIVE_NAMES line with its basis. A T3 line your run retires goes in T3_PULL.tsv with the exact line; never write a landed address in
`0x` form in a proposed T3 line. Derived `??_E` slot lines are never applied. Never leave a background job running when you hand back.
Evidence files hold address + mnemonic only. **Every** grade, compile and land_check call waits while `$S/LANDING_IN_PROGRESS` exists. DEF36
runs at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. **The CCombatSequence OnCreate pass:** the 20 rows with a row-local CCombatAction onto engine/CCombatAction.h (0x009068A0 with the
   RELEASEDATA opt-in, 0x008B0750 / 0x008B0780), in a few runs of related rows.
2. 0x008CCD70 with the DropInFromSky ctor 0x008CCC10 (its made-up `N_008ccc10` binder, NAME_FIXES); the 0x00C26240 catalog-name lead.
3. 0x009624D0, 0x0096FCD0 / 0x0096FF10 with the callee ports they need; the public `FinishAction@CCombatActionBase` callers of 0x00859A20.
4. The SetKiller + full OnDie unit (0x00669230 + 0x00663F50); the pool (`$S/w23/beh_unlanded.tsv`, 57 rows).

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD (symeq every gained NEQ pick-any copy at a
table address), vtgate2; hdrcheck2 `=same` plus the includer proof. No git; write only under `$A`; kill only your own PIDs. Hand back per run
and per batch with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv, HELD.tsv and the
landing order. End with a short report.
