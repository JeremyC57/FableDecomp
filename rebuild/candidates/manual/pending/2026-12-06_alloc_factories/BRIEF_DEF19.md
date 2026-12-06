# Agent DEF19 (2026-12-06): the def lane after DEF18

You replace agent DEF18 (its def19 / vp2 landed, `batches/2026-12-06_landing_def18_*`; your worktree HEAD is the later landing commit).
Read:
1. `BRIEF_COMMON.md`, `BRIEF_DEF.md`, `BRIEF_DEF18.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `DEF19`). Workspace
   `$S/w23/agentDEF19` (write only there); worktree `$S/w23/wt_DEF19` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-06_landing_def18_vp2/README.md`**, its **SLOT_CONFLICTS_not_applied.txt** (the 29 NUISystem
   slot conflicts) and AGENT_NOTES.md (campaign runs 3-5 plan, recipes).
3. **`$S/w23/agentDEF18/`** (NOTES.md, HELD.tsv, gen/), read-only: copy what you use. Shared coordinator tools: `$S/w23/tools/` (ppid.py,
   slotscreen.py, symeq.py, vtgate2.py). vtgate2 cannot read multiple-inheritance `??_7`: compare relocation lists against HEAD by hand there.

## Rules you inherit
As BRIEF_DEF18. Header set: DEF18's plus the NUISystem headers (NUISystem_CComponent.h, NUISystem_CChangingStateComponent.h,
NUISystem_CScrollingViewport.h, NUISystem_CManager.h, NUISystem_CObserver.h and the other NUISystem_*.h the family needs; add-only, pin moved
asserts). Before editing a header not in your set, check it is not in BRIEF_BEH23.md's set and say which in NOTES. Measure EXPECTED_MOVES after
your relabel.tsv and with the derived lines slotscreen would keep; note that slotscreen does not see catalog stand-in selves (like `vfunc_7`)
that have no self_symbols line, so check each derived target's manifest name too. **Every** grade, compile and land_check call waits while
`$S/LANDING_IN_PROGRESS` exists. Keep the workspace small. BEH23 runs at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. **`PRIORITY def20`, the NUISystem slot family:** respell the CComponent / CChangingStateComponent / CObserver virtual selves (QAE ->
   UAE / MAE, made-up `CComponent_Retail`, `sub_`, `Get@T`, free-function stand-ins) and their binders, so the 29 conflicting slot lines
   become applicable; 0x0041C580 SetPreventObserving. Sub-units are fine when each leaves no address with two spellings.
2. 0x0043F230 (`_List_base<CIntelligentPointer<const CThing>>::clear`) self + binder; 0x0067CF40's `??4CReactionMatchList` binder.
3. Campaign run 3 (DEF15's plan, as revised in DEF18's NOTES); the Ego_d static as the default path in NUISystem_CScrollingViewport.h.
4. If context remains: 0x0062A180 (never run).

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, vtgate2 on every `??_7` (by hand for MI);
hdrcheck2 `=same` plus a preprocess compare of each changed header's landed includers. No git; write only under `$A`; kill only your own
PIDs. Hand back per run and per batch with NOTES.md, RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv and the landing
order. End with a short report.
