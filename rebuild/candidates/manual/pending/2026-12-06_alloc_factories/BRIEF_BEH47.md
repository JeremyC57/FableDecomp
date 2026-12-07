# Agent BEH47 (2026-12-07): the behaviour lane after BEH46

You replace agent BEH46 (its uOC / uOC2 / uVK / uDG landed, `batches/2026-12-07_landing_beh46_*`; uLC2 still held; your worktree HEAD is the
later landing commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH46.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `BEH47`). Workspace
   `$S/w23/agentBEH47` (write only there); worktree `$S/w23/wt_BEH47` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-07_landing_beh46_uOC/README.md`** (rulings 1-2, the open list) and its AGENT_NOTES.md /
   HELD.tsv (the 60 `??_G` rows, the 27 OnCreate rows) / NAME_FIXES.tsv; the BEH45 record `2026-12-07_landing_beh45_uLC/README.md`
   (`held_uLC2/`); the BEH37 record (`held_uSK/`).
3. **`$S/w23/agentBEH46/`** (NOTES.md, runs/uLC2 re-gated on BEH46's HEAD, tools/) and `$S/w23/agentBEH39/tools/` (pooltri2.py), read-only:
   copy what you use. Shared coordinator tools: `$S/w23/tools/` (incl. vtmi.py for multiple-inheritance vftables).

## Rules you inherit
As BRIEF_BEH46. Header set: BEH46's plus engine/CCreatureAction_InterruptableNearAttack.h, CCreatureAction_UnblockableMidAttack.h,
CCreatureAction_GenericLeaderCommand.h, CCreatureAction_VillagerBackOff.h, CCombatSequence2StrikeCombo.h, CCombatSequence_WillPhysicalShield.h
and CThingManager.h (add-only opt-ins). stlport/fable_containers.h is the def lane's. Before editing a header not named here, check it is not
in BRIEF_DEF38.md's set and say which in NOTES. A made-up name you keep needs a DESCRIPTIVE_NAMES line with its basis. Never use pkill. Never
write a landed address in `0x` form in a proposed T3 line. A relabel.tsv has no header line. Never propose a table line binding a made-up
spelling. Derived `??_E` slot lines are never applied. Never leave a background job running when you hand back. Evidence files hold address +
mnemonic only. **Every** grade, compile and land_check call waits while `$S/LANDING_IN_PROGRESS` exists. DEF38 runs at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. **nf303 for real (landing beh46 ruling 1):** port the 27 OnCreate rows that still emit made-up AddAction spellings (24 through
   `CCombatSequenceBase_008b0650`, 3 through `CCombatSequenceBase`: 0x00909070 / 0x009091D0 / 0x00909520) in a few runs, then land uLC2 (ctor
   0x008B0AB0, PushAction 0x008B0B10) with nf303's line in its T3_PULL. Report what of nf293's family stays open.
2. **The 60 CCombatSequence `??_G` rows** with made-up `?ScalarDeletingDestructor@<C>@@` selves, on uDG's pattern, in runs of related rows.
3. The six local declarers of CCreatureAction_InterruptableNearAttack (0x00906BA0 / 0x006F8610 / 0x0087C7C0 / 0x009067B0 / 0x00909FD0 /
   0x006F5C10) onto the new header; the `??_G` leads 0x0097D130 / 0x008C0020 / 0x008C0040; 0x008BB6F0; 0x00908E00 (ends 0x008BFBE0's split);
   0x00525CD0 CThingManager::OnLevelsUnload onto CThingManager.h (its made-up `CLongVector` self; retires the R37-4 debt in 0x00525D90).
4. 0x00693B30 / 0x00693C70; 0x008CCD70 + 0x008CCC10; 0x00C26240; 0x009624D0, 0x0096FCD0 / 0x0096FF10; the public FinishAction callers;
   SetKiller + OnDie; the pool (`$S/w23/beh_unlanded.tsv`, 57 rows).

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD (symeq every gained NEQ pick-any copy at a
table address), vtgate2; hdrcheck2 `=same` plus the includer proof. No git; write only under `$A`; kill only your own PIDs. Hand back per run
and per batch with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv, HELD.tsv and the
landing order. End with a short report.
