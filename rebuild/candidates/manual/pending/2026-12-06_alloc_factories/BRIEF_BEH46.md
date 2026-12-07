# Agent BEH46 (2026-12-07): the behaviour lane after BEH45

You replace agent BEH45 (its uLC / uSF / uCT landed, `batches/2026-12-07_landing_beh45_*`; uLC2 held; your worktree HEAD is the later landing
commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH45.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `BEH46`). Workspace
   `$S/w23/agentBEH46` (write only there); worktree `$S/w23/wt_BEH46` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-07_landing_beh45_uLC/README.md`** (rulings 1-2, the open list, `held_uLC2/`) and its
   AGENT_NOTES.md / HELD.tsv / NAME_FIXES.tsv; the BEH44 record `2026-12-07_landing_beh44_uK1/README.md`; the BEH41 record
   `2026-12-07_landing_beh41_uSI/README.md` (ruling 2, the `_NATURAL_TAIL` precedent); the BEH37 record (`held_uSK/`).
3. **`$S/w23/agentBEH45/`** (NOTES.md, work/held_vk/, tools/) and `$S/w23/agentBEH39/tools/` (pooltri2.py), read-only: copy what you use.
   Shared coordinator tools: `$S/w23/tools/`.

## Rules you inherit
As BRIEF_BEH45. Header set: BEH45's (CCombatSequenceBase.h, CCreatureActionBase.h and the action headers, add-only opt-ins).
stlport/fable_containers.h is DEF37's: ask for changes in HEADER_REQUESTS.tsv. Before editing a header not named here, check it is not in
BRIEF_DEF37.md's set and say which in NOTES. A made-up name you keep needs a DESCRIPTIVE_NAMES line with its basis. Never use pkill. Never
write a landed address in `0x` form in a proposed T3 line. A relabel.tsv has no header line. Derived `??_E` slot lines are never applied.
Never leave a background job running when you hand back. Evidence files hold address + mnemonic only. **Every** grade, compile and land_check
call waits while `$S/LANDING_IN_PROGRESS` exists. DEF37 runs at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. **uLC2 with its binders (ruling 1):** land the ctor 0x008B0AB0 and PushAction 0x008B0B10 together with the made-up binder lines that
   T3 nf303 (0x008B0B10) is about: the five AddAction -> PushAction callers 0x00906150 / 0x00906380 / 0x00908C80 / 0x009092C0 / 0x009093F0,
   their four made-up OnCreate binder lines, and the two `?Dtor@...` lines that should be the 0x008B0A60 destructor. Close nf303's line with
   it (T3_PULL). Say in NOTES what of nf293's family unit (0x008B0AB0) is still open after it.
2. **0x0097CF90 (ruling 2):** the VillagerAttackKnockdown ctor with its slots Clone 0x0097D1C0 and IsBlockable 0x0097D0E0, on a
   `_NATURAL_TAIL`-style opt-in that drops `_pad_0x115[3]` with no offset change (BEH45's `work/held_vk/`).
3. 0x00693B30 / 0x00693C70 (the last two made-up spellings at 0x013BA8B4); 0x008CCD70 with the DropInFromSky ctor 0x008CCC10; the 0x00C26240
   lead.
4. 0x009624D0, 0x0096FCD0 / 0x0096FF10; the public `FinishAction@CCombatActionBase` callers; SetKiller + full OnDie; the pool
   (`$S/w23/beh_unlanded.tsv`, 57 rows).

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD (symeq every gained NEQ pick-any copy at a
table address), vtgate2; hdrcheck2 `=same` plus the includer proof. No git; write only under `$A`; kill only your own PIDs. Hand back per run
and per batch with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv, HELD.tsv and the
landing order. End with a short report.
