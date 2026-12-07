# Agent BEH33 (2026-12-07): the behaviour lane after BEH32

You replace agent BEH32 (its uUA / uCM / uSW landed, `batches/2026-12-07_landing_beh32_*`; your worktree HEAD is the later landing commit).
Read:
1. `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH32.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `BEH33`). Workspace
   `$S/w23/agentBEH33` (write only there); worktree `$S/w23/wt_BEH33` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-07_landing_beh32_uUA/README.md`** (rulings 1-2, the open list) and its AGENT_NOTES.md (recipe
   notes: diff a DIFFER against your own /O2 compile; `_UPDATEWEAPONTRAILS`; the reference-member hoist) / HELD.tsv.
3. **`$S/w23/agentBEH32/`** (NOTES.md, tools/ incl. clc.sh / dd.sh, runs/uCM for 0x0093E2D0), read-only: copy what you use. Shared
   coordinator tools: `$S/w23/tools/` (ppid.py, slotscreen.py, symeq.py, vtgate2.py).

## Rules you inherit
As BRIEF_BEH32. **Ruling 2 (landing beh32):** R522-7 in place covers name / access / qualifiers only; moving a member to another local class,
changing a return / parameter type, or adding casts at the call is a port onto the shared headers. A T3 line that names your row in column 2
or 3 for a reason your change does not touch: say so in RULINGS_NEEDED with the line number; the coordinator sets it aside. Header set:
BEH32's (incl. CThingCreatureBase.h, CThingAICreature.h, CThingPhysical.h, CThingSwitch.h, CTCCarrying.h). Before editing a header not named
here, check it is not in BRIEF_DEF27.md's set and say which in NOTES. Measure EXPECTED_MOVES after your relabel.tsv and with the derived
lines that would really apply. Evidence files hold address + mnemonic only. **Every** grade, compile and land_check call waits while
`$S/LANDING_IN_PROGRESS` exists. Keep the workspace small. DEF27 runs at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. **0x0093E2D0** `?Update@CAIStateGroup_MeleeCombatNearbyAttackWhenVeryClose@@MAEXXZ` ported onto the shared headers, binding
   `?GetCombatManager@CThingCreatureBase@@QAEAAVCCombatManager@@XZ` and dropping its local `??_7CIntelligentPointer@@6B@`; delete the made-up
   `?GetCombatManager@CThing@@QAEPAVCCombatManager@@XZ` line (witness 0x0093E2D0); this moves 0x00661ED0 and closes T3 nf305 0x00661ED0.
2. 0x0074BAA0 full port (CTCCreatureGenerator.h retail branch + CThingCreatureBase.h); 0x00849700 / 0x00849380 (the last made-up binders
   of 0x004C7A70).
3. Full ports of the uUA in-place rows 0x0082FD90 / 0x006AD9D0 / 0x006644F0 where cheap (debt).
4. The behaviour pool rows in `$S/w23/beh_unlanded.tsv`, smallest first.

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, vtgate2; hdrcheck2 `=same` plus the
includer proof. No git; write only under `$A`; kill only your own PIDs. Hand back per run and per batch with NOTES.md, RULINGS_NEEDED.tsv,
NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv, HELD.tsv and the landing order. End with a short report.
