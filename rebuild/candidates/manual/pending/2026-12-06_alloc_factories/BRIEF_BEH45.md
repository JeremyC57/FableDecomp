# Agent BEH45 (2026-12-07): the behaviour lane after BEH44

You replace agent BEH44 (its uK1 / uK2 / uK3 / uSB landed, `batches/2026-12-07_landing_beh44_*`; your worktree HEAD is the later landing
commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH44.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `BEH45`). Workspace
   `$S/w23/agentBEH45` (write only there); worktree `$S/w23/wt_BEH45` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-07_landing_beh44_uK1/README.md`** (rulings 1-2, the open list) and its AGENT_NOTES.md /
   HELD.tsv / NAME_FIXES.tsv; the BEH43 record `2026-12-07_landing_beh43_uAU/README.md`; the BEH37 record (`held_uSK/`).
3. **`$S/w23/agentBEH44/`** (NOTES.md, tools/) and `$S/w23/agentBEH39/tools/` (pooltri2.py), read-only: copy what you use. Shared
   coordinator tools: `$S/w23/tools/`.

## Rules you inherit
As BRIEF_BEH44. Header set: BEH44's plus the action headers BEH44 changed (LeapBack, CombatBoast, TrollSwipe, InterruptableMidAttack,
StrafeBackward / StrafeForward, DiagonalStrafeBR / BL, VillagerAttackKnockdown), CCreatureActionBase.h and CCombatSequenceBase.h (add-only
opt-ins; prove widely included headers by transitive includers). An inline ctor the callers expand is an `_INLINE_CTOR` opt-in with the body;
the declaration-only `_CTOR` stays for the COMDAT copy's own row. Before editing a header not named here, check it is not in BRIEF_DEF37.md's
set and say which in NOTES. A made-up name you keep needs a DESCRIPTIVE_NAMES line with its basis. Never use pkill. Never write a landed
address in `0x` form in a proposed T3 line. Derived `??_E` slot lines are never applied. Never leave a background job running when you hand
back. Evidence files hold address + mnemonic only. **Every** grade, compile and land_check call waits while `$S/LANDING_IN_PROGRESS` exists.
DEF37 runs at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. **The CCombatSequenceBase lifecycle rows** 0x008B0A60 / 0x008B0AB0 / 0x008B0B10 / 0x008B0B60 and CCombatSequenceGeneric::OnCreateSpecial
   0x008B3430: the header's `std::vector<CCombatAction>` reproducing retail's inline vector code (0x008B3010 `_Destroy_range`, 0x008B3350
   `_M_insert_overflow`) with a ctor / dtor declaration opt-in.
2. **BEH44's name-fix leads:** the ctor COMDAT copies 0x00906A80 / 0x009081F0 / 0x0097CF90; the made-up `??_G` selves 0x006F7FD0 /
   0x006F8030 / 0x006F7FB0 / 0x009084F0; 0x006926B0 IsPartOfComboChain; 0x00693B30 / 0x00693C70, which retire the last two made-up spellings
   at 0x013BA8B4; the 0x008B0650 catalog label.
3. 0x008CCD70 with the DropInFromSky ctor 0x008CCC10; the 0x00C26240 catalog-name lead; 0x009624D0, 0x0096FCD0 / 0x0096FF10; the public
   `FinishAction@CCombatActionBase` callers.
4. SetKiller + full OnDie (0x00669230 + 0x00663F50); the pool (`$S/w23/beh_unlanded.tsv`, 57 rows).

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD (symeq every gained NEQ pick-any copy at a
table address), vtgate2; hdrcheck2 `=same` plus the includer proof. No git; write only under `$A`; kill only your own PIDs. Hand back per run
and per batch with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv, HELD.tsv and the
landing order. End with a short report.
