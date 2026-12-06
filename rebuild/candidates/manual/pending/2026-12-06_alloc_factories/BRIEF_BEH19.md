# Agent BEH19 (2026-12-06): the behaviour lane after BEH18

You replace agent BEH18 (its rsPT / rsAR / rs15 landed, `batches/2026-12-06_landing_beh18_*`; your worktree HEAD is that commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH18.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `BEH19`). Workspace
   `$S/w23/agentBEH19` (write only there); worktree `$S/w23/wt_BEH19` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-06_landing_beh18_rs15/README.md`** and its AGENT_NOTES.md; BEH16's staged_rsC/ (CThing.h
   `_ORIGINAL_SAVE`, one add-only block that still applies) and BEH15's rsC triage in `..._beh15_rsK/AGENT_NOTES.md`.
3. **`$S/w23/agentBEH18/`** (NOTES.md, tools/), read-only: copy what you use. Shared coordinator tools: `$S/w23/tools/` (ppid.py,
   slotscreen.py, symeq.py, vtgate2.py).

## Rules you inherit
As BRIEF_BEH18 (R522-7; ruling 9 with vtgate2 on every emitted `??_7`; NF532-4 identity by symeq.py; RN564-2; R-WFB1-AMBIG; R524-1; one
PDB set = proven; T3-named rows held unless your run is that port, and say so in NOTES so the coordinator closes the line; base-header proof
by transitive includers or a diff wholly inside unused new `#ifdef`s; moved lines pin line-based asserts). RESULTS.tsv old / new columns hold
bare symbols only; hand back relabel.tsv when a row's name or class changes. Runs in land_scripted format with EXPECTED_MOVES.tsv; land_check
pre run by you (claim-only FAIL is fine). **Every** grade, compile and land_check call waits while `$S/LANDING_IN_PROGRESS` exists. Keep the
workspace small. Header set: BEH18's (CThing-family headers, CClass.h, CClassFactory.h, CThingManager.h, CEnginePrimitivePrepareInfo.h,
CTCBattleCharge.h, CTCAssassinRush.h, CTCPerceiveThing.h) plus CThingDeadCreature.h, minus the def lane's (CThingComponentSet.h /
CSmallVector.h are the def lane's: use their landed opt-ins as they are, and file HEADER_REQUESTS lines for anything more). Before editing a
header not named here, check it is not in BRIEF_DEF15.md's set and say which in NOTES. DEF15 runs at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. **rsC**, now unblocked (slots 15, 41, 44 bind PDB spellings): 0x004C9030 CThing's ctor + binders 0x005296B0 / 0x008385B0 (+ 0x005299C0
   per T3 nf374 line "0x005296B0 ... binder 0x005299C0"), as the T3 nf374 / nf437 ports (say which lines close), with the staged CThing.h
   `_ORIGINAL_SAVE`; NoThings 0x013B8A20 `?NoThings@CThing@@2JA` (`PRIORITY beh14`). vtgate2 must read the whole `??_7CThing` as bound.
2. **`PRIORITY beh19`:** 0x00835AA0 CThingDeadCreature::CreateFromDef self QAE -> MAE (RTTI slot 15).
3. 0x00970610 / 0x0095B280 full local-model ports; MinionSitAtWork local declarers 0x0090F770 / 0x0090FBF0; 0x00934920 (RN564-2);
   CThingMarker; JackOfBladesStage3; BackAway / HeroTitle / Marriage; nested entity-script Allocs in-class.

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, vtgate2; hdrcheck2 `=same` plus the
includer proof. No git; write only under `$A`; kill only your own PIDs. Hand back per run and per batch with NOTES.md, RULINGS_NEEDED.tsv,
NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv and the landing order. End with a short report.
