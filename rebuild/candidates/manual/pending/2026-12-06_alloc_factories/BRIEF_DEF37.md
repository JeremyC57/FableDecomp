# Agent DEF37 (2026-12-07): the def lane after DEF36

You replace agent DEF36 (its vb / rt / hc landed, `batches/2026-12-07_landing_def36_*`; your worktree HEAD is the later landing commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF36.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `DEF37`). Workspace
   `$S/w23/agentDEF37` (write only there); worktree `$S/w23/wt_DEF37` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-07_landing_def36_vb/README.md`** (R36-1 / R36-2, the open list) and its AGENT_NOTES.md /
   HELD.tsv (the 0x005F3BCF plan) / NAME_FIXES.tsv; the DEF35 record `2026-12-07_landing_def35_gu/README.md` (R35-1 to R35-3).
3. **`$S/w23/agentDEF36/`** (NOTES.md, gen/, runs/), read-only: copy what you use. Shared coordinator tools: `$S/w23/tools/`.

## Rules you inherit
As BRIEF_DEF36. Header set: DEF36's (stlport/fable_containers.h and stlport/fable_map.h only inside new `#ifdef` opt-ins). CWorld.h stays
with the BEH lane. Before editing any other header, check it is not in BRIEF_BEH44.md's set and say which in NOTES. A T3 line your run
retires goes in T3_PULL.tsv with the exact line; never write a landed address in `0x` form in a proposed T3 line. Never stop processes with
`pkill`; kill only your own PIDs by number. Derived `??_E` slot lines are never applied. Never leave a background job running when you hand
back. Evidence files hold address + mnemonic only. **Every** grade, compile and land_check call waits while `$S/LANDING_IN_PROGRESS` exists.
BEH44 runs at the same time. land_check runs without the git shim on PATH.

## Scope, in order (stop when your context runs low; keep tool output short)
1. **0x005F3BCF** per DEF36's HELD plan (opt-ins, out-of-line `~pair`, both MI vftables gated by hand), deleting its made-up binder lines
   (`??0CSpellCategoryComponentMap`, `??0CLongFillVector`, `??0CHeroAbilityDefEntryVector`); then 0x0057832D, which with it retires
   `??0CAbilityComponentMap` (the two map rows then leave split_fixable).
2. 0x00525D90 onto stlport/fable_containers.h (R35-1 debt); the 0x004CD9D0 "folded" comment.
3. The two nf303 binders re-keyed by R36-1: the CTCInventoryClothing ctor 0x004E7CC3 and the CTCInventoryMap ctor 0x00606D20 onto
   NHeroInformationScreens::CBase (closing those lines).
4. Campaign run 4 (0x0047E07F, full retail-layout CTCInGameMenu.h variant) and run 5 (0x0056BE00 / 0x00625ED0).

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, vtgate2 on every `??_7` (by hand for MI);
hdrcheck2 `=same` plus a preprocess compare of each changed header's landed includers. No git; write only under `$A`; kill only your own
PIDs. Hand back per run and per batch with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv,
HELD.tsv, FLAGS.tsv if any, and the landing order. End with a short report.
