# Agent BEH16 (2026-12-06): the behaviour lane after BEH15

You replace agent BEH15 (its rsK / rs44 landed, `batches/2026-12-06_landing_beh15_*`; your worktree HEAD is that commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH15.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `BEH16`). Workspace
   `$S/w23/agentBEH16` (write only there); worktree `$S/w23/wt_BEH16` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-06_landing_beh15_rsK/README.md`** (rulings 1-2, the vtgate2 gap, the derived line not
   applied) and `..._beh14_rsV/README.md`.
3. **`$S/w23/agentBEH15/`** (NOTES.md "Not reached / held" triage of slots 41 and 15 and rsC, staged_rsC/ with CThing.h `_ORIGINAL_SAVE`,
   tools/: vtgate2.py, mkshadow.py, s_unit_check.py, gradeRunNew.sh) and BEH14's, read-only: copy what you use. Shared coordinator tools:
   `$S/w23/tools/` (ppid.py, slotscreen.py, symeq.py).

## Rules you inherit
As BRIEF_BEH15 (R522-7: rename only where the local model already has a vptr and nothing in layout / members / slots changes, else a port;
ruling 9; NF532-4 identity by symeq.py; RN564-2; R-WFB1-AMBIG; R524-1; one PDB set = proven; T3-named rows held unless your run is that
port; base-header proof by transitive includers or a diff wholly inside unused new `#ifdef`s). RESULTS.tsv old / new columns hold bare
symbols only. Runs in land_scripted format with EXPECTED_MOVES.tsv; land_check pre run by you (the coordinator adds your claim line; a
claim-only FAIL is fine). **Every** grade, compile and land_check call waits while `$S/LANDING_IN_PROGRESS` exists. Keep the workspace
small. Header set: BEH set + CClassFactory.h, CThing.h, CClass.h, CThingObject.h, CThingManager.h,
`NGraphicAppearance_CTCGraphicAppearance.h`, minus the def lane's (DEF12 holds CThingComponentSet.h, CSmallVector.h and the def headers: if
slot 15 needs an edit there, file it in HEADER_REQUESTS.tsv and move on). DEF12 runs at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. **vtgate2 gap:** when a retail vftable is longer than the model, accept a function start after `CC` padding or after a `C3` / `C2 xx 00`
   ret; otherwise print RETAIL_LONGER and fail (never END). Re-run it on the CThing probe and on every BEH15 landed `??_7`.
2. **0x0051EAB0** (`PRIORITY beh16`): port its local CThingManager model onto engine/CThingManager.h so it binds the PDB
   `?RemoveFromRenderList@CThingManager@@QAEXAAVCThing@@@Z` (landed 0x0051E000), removing the `PAV` second spelling.
3. **CThing slot 41** as one unit: 0x004C8DA0 OnCollision (UAE ECollideType PDB spelling), binder 0x00839080 CThingGameObject::OnCollision
   (its self to the PDB UAE spelling) and its binders 0x007037D0 / 0x00667310; search all three PDB sets for callee 0x004CC000's name first.
4. **CThing slot 15** 0x004CA930 CreateFromDef as T3 nf374's port (closing that line) with the 0x004CC9B0 reserve respell.
5. **rsC** with the staged CThing.h `_ORIGINAL_SAVE`: 0x004C9030 + binders 0x005296B0 / 0x008385B0 (+ 0x005299C0 per T3 line 2777), NoThings
   0x013B8A20 (`PRIORITY beh14`), after slots 15 and 41.
6. 0x00970610 / 0x0095B280 full local-model ports; MinionSitAtWork local declarers 0x0090F770 / 0x0090FBF0; 0x00934920 (RN564-2);
   CThingMarker; JackOfBladesStage3; BackAway / HeroTitle / Marriage; nested entity-script Allocs in-class.

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, vtgate2; hdrcheck2 `=same` plus the
includer proof. No git; write only under `$A`; kill only your own PIDs. Hand back per run and per batch with NOTES.md, RULINGS_NEEDED.tsv,
NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv and the landing order. End with a short report.
