# Agent BEH43 (2026-12-07): the behaviour lane after BEH42

You replace agent BEH42 (its uBA / uMS / uBL landed, `batches/2026-12-07_landing_beh42_*`; your worktree HEAD is the later landing commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH42.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `BEH43`). Workspace
   `$S/w23/agentBEH43` (write only there); worktree `$S/w23/wt_BEH43` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-07_landing_beh42_uBA/README.md`** (rulings 1-9, the open list) and its AGENT_NOTES.md /
   HELD.tsv / NAME_FIXES.tsv; the BEH41 record `2026-12-07_landing_beh41_uSI/README.md`; the BEH37 record (`held_uSK/`).
3. **`$S/w23/agentBEH42/`** (NOTES.md, work/uMS_held/, tools/) and `$S/w23/agentBEH39/tools/` (pooltri2.py), read-only: copy what you use.
   Shared coordinator tools: `$S/w23/tools/`.

## Rules you inherit
As BRIEF_BEH42. Header set: BEH42's plus engine/CCombatAction.h, engine/NCreatureMode_CModeSummonerSummon.h, CCreatureAction_BanditKingGetHit.h,
CCreatureAction_BalverineLungeAttack.h and **CAnimFilterOfGroup.h** (add-only / opt-in). Before editing a header not named here, check it is
not in BRIEF_DEF36.md's set and say which in NOTES. A made-up name you keep needs a `rebuild/oracles/descriptive_names.tsv` line in
DESCRIPTIVE_NAMES.tsv (with its basis) after the full PDB / FSE / EgoCore search. A T3 line your run retires goes in T3_PULL.tsv with the
exact line; never write a landed address in `0x` form in a proposed T3 line. Derived `??_E` slot lines are never applied. Never leave a
background job running when you hand back. Evidence files hold address + mnemonic only. **Every** grade, compile and land_check call waits
while `$S/LANDING_IN_PROGRESS` exists. DEF36 runs at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. **The uMS `??_G` / `??1` recipe (ruling 5):** respell first the made-up base-slot selves the implicit-copy helper drags in
   (CModeStandBase / CModeBase / CBaseIntelligentPointer slots, and the CAnimFilterOfGroup selves 0x0073E940 / 0x0073E9A0), each as its own
   run, so their vtables read OK. Then land 0x008CC310 / 0x008CC330 from BEH42's `work/uMS_held/`.
2. **Balverine:** the pointer-form ctors 0x008CCB80 / 0x008CCD30, then 0x0094F640 / 0x0094F730 / 0x008CCD70 (with the 0x0097DA40
   PerformActionAndWait / Terminate forms they need), which retires the pointer-form binder of 0x008CCC70.
3. **The CCombatSequence OnCreate pass (ruling 9):** the 20 rows with a row-local CCombatAction (incl. 0x009068A0 with the RELEASEDATA opt-in,
   0x008B0750 / 0x008B0780) onto CCombatAction.h.
4. 0x009624D0, 0x0096FCD0 / 0x0096FF10, the public `FinishAction@CCombatActionBase` callers, SetKiller + OnDie, then the pool (57).

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD (symeq every gained NEQ pick-any copy at a
table address), vtgate2; hdrcheck2 `=same` plus the includer proof. No git; write only under `$A`; kill only your own PIDs. Hand back per run
and per batch with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv, HELD.tsv and the
landing order. End with a short report.
