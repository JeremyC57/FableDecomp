# Agent DEF36 (2026-12-07): the def lane after DEF35

You replace agent DEF35 (its gu landed, `batches/2026-12-07_landing_def35_gu`; your worktree HEAD is the later landing commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF35.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `DEF36`). Workspace
   `$S/w23/agentDEF36` (write only there); worktree `$S/w23/wt_DEF36` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-07_landing_def35_gu/README.md`** (R35-1 to R35-3, the open list) and its AGENT_NOTES.md,
   R35-1_EVIDENCE.md, HELD.tsv, NAME_FIXES.tsv; the DEF34 record `2026-12-07_landing_def34_vs/README.md`.
3. **`$S/w23/agentDEF35/`** (NOTES.md, evidence_r35_1/, gen/), read-only: copy what you use. Shared coordinator tools: `$S/w23/tools/`.

## Rules you inherit
As BRIEF_DEF35. Header set: DEF35's plus **stlport/fable_containers.h for the R35-1 decl-only `_Vector_base(n,a)` opt-in** and
**stlport/fable_map.h (R35-3), changes only inside new `#ifdef` opt-ins that no landed source defines**. CWorld.h stays with the BEH lane.
Before editing any other header, check it is not in BRIEF_BEH42.md's set and say which in NOTES. A T3 line your run retires goes in the run's
T3_PULL.tsv with the exact line. Derived `??_E` slot lines are never applied. Never leave a background job running when you hand back.
Evidence files hold address + mnemonic only. **Every** grade, compile and land_check call waits while `$S/LANDING_IN_PROGRESS` exists. BEH42
runs at the same time. land_check runs without the git shim on PATH.

## Scope, in order (stop when your context runs low; keep tool output short)
1. **R35-1 (a):** one run renaming 0x0050FA40 to `??0?$_Vector_base@JV?$allocator@J@std@@@std@@QAE@IABV?$allocator@J@1@@Z` (derived from
   0x00D38F30's FableWin spelling; no descriptive line, it is a std:: spelling) and porting 0x00D38F30 with the decl-only opt-in. Correct the
   landed "(ICF)" comment. 0x00450E3A keeps `_Vector_base<void*>`, so that spelling names one address again. The NEQ in
   CThingManager_OnLevelUnload_00525d90's row-local copy goes in DEBT.tsv with a census (symeq) of every landed carrier.
2. **R35-3:** one run with the six STL respell ports (0x005F9452 / 0x00579842, 0x005F8FBC / 0x005795EC, 0x005F895F / 0x0057937C) and
   0x005F3BCF on the shared headers (drops the made-up `??0CLongFillVector` line at 0x00512630); bring the made-up CAbilityComponentMap line
   witnessed by 0x0057832D along if it fits, else list it.
3. 0x0066E734 `??0CBase@NHeroInformationScreens@@QAE@XZ` (NAME_FIXES; rename only if R522-7 allows, else a port).
4. Campaign run 4 (0x0047E07F, full retail-layout CTCInGameMenu.h variant) and run 5 (0x0056BE00 / 0x00625ED0).

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, vtgate2 on every `??_7` (by hand for MI);
hdrcheck2 `=same` plus a preprocess compare of each changed header's landed includers. No git; write only under `$A`; kill only your own
PIDs. Hand back per run and per batch with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv,
HELD.tsv, FLAGS.tsv if any, and the landing order. End with a short report.
