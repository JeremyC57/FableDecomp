# Agent BEH42 (2026-12-07): the behaviour lane after BEH41

You replace agent BEH41 (its uSI / uBK / uFA landed, `batches/2026-12-07_landing_beh41_*`; your worktree HEAD is the later landing commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH41.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `BEH42`). Workspace
   `$S/w23/agentBEH42` (write only there); worktree `$S/w23/wt_BEH42` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-07_landing_beh41_uSI/README.md`** (rulings 1-3, the open list) and its AGENT_NOTES.md /
   HELD.tsv / NAME_FIXES.tsv; the BEH40 record `2026-12-07_landing_beh40_uFE/README.md`; the BEH37 record (`held_uSK/`).
3. **`$S/w23/agentBEH41/`** and `$S/w23/agentBEH39/tools/` (pooltri2.py), read-only: copy what you use. Shared coordinator tools:
   `$S/w23/tools/`.

## Rules you inherit
As BRIEF_BEH41. Header set: BEH41's plus CCreatureAction_BanditKingAttack.h, CAIStateGroup_BanditKingCharge.h and
CCreatureAction_SummonerLightningOrbInto.h. Before editing a header not named here, check it is not in BRIEF_DEF35.md's set and say which in
NOTES. A T3 line your run retires goes in `T3_PULL` in its README, with the exact line. Derived `??_E` slot lines are never applied. Never
leave a background job running when you hand back. Evidence files hold address + mnemonic only. **Every** grade, compile and land_check call
waits while `$S/LANDING_IN_PROGRESS` exists. DEF35 runs at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. The BanditKingAttack family: the three ctor callers 0x008C92C0 / 0x00906C60 / 0x00906E40 onto the shared headers (0x008C9410 then leaves
   split_fixable), and 0x008C9670 `??_G` (made-up self).
2. 0x008CC0B0 CModeSummonerSummon ctor ported to the PDB reference form (with its caller 0x008CB060's binding).
3. The BalverineLungeAttack unit: ctor 0x008CCC70 with its callers 0x0094F640 / 0x0094F730 / 0x00907010; then 0x009624D0 / 0x0096FCD0 /
   0x0096FF10 with the callee ports they need; then the public `FinishAction@CCombatActionBase` callers of 0x00859A20.
4. The SetKiller + full OnDie unit (0x00669230 + 0x00663F50); the pool (`$S/w23/beh_unlanded.tsv`, 57 rows).

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD (symeq every gained NEQ pick-any copy at a
table address), vtgate2; hdrcheck2 `=same` plus the includer proof. No git; write only under `$A`; kill only your own PIDs. Hand back per run
and per batch with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv, HELD.tsv and the
landing order. End with a short report.
