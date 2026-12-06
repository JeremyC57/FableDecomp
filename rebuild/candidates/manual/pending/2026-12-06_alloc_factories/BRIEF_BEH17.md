# Agent BEH17 (2026-12-06): the behaviour lane after BEH16

You replace agent BEH16 (its rsM / rsBC landed, `batches/2026-12-06_landing_beh16_*`; your worktree HEAD is that commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH16.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `BEH17`). Workspace
   `$S/w23/agentBEH17` (write only there); worktree `$S/w23/wt_BEH17` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-06_landing_beh16_rsM/README.md`** (rulings 1-3, header grants) and its AGENT_NOTES.md
   ("Slot 41": the 7-row closure).
3. **`$S/w23/agentBEH16/`** (NOTES.md, staged_rsC/, tools/) and BEH15's, read-only: copy what you use. Shared coordinator tools:
   `$S/w23/tools/` (ppid.py, slotscreen.py, symeq.py, **vtgate2.py**, now also `coordinator/vtgate2.py` in the repo).

## Rules you inherit
As BRIEF_BEH16 (R522-7; ruling 9 with vtgate2 on every emitted `??_7`; NF532-4 identity by symeq.py; RN564-2; R-WFB1-AMBIG; R524-1; one
PDB set = proven; T3-named rows held unless your run is that port, and say so in NOTES so the coordinator closes the line; base-header proof
by transitive includers or a diff wholly inside unused new `#ifdef`s). RESULTS.tsv old / new columns hold bare symbols only; a respell that
changes a row's name or class also hands back `relabel.tsv` (`addr<TAB>class<TAB>name`). Runs in land_scripted format with
EXPECTED_MOVES.tsv; land_check pre run by you (claim-only FAIL is fine). **Every** grade, compile and land_check call waits while
`$S/LANDING_IN_PROGRESS` exists. Keep the workspace small. Header set: BEH16's plus **engine/CEnginePrimitivePrepareInfo.h** and
**engine/CTCBattleCharge.h** (add-only), minus the def lane's. CThingComponentSet.h / CSmallVector.h stay DEF13's: use DEF12's landed
`FABLE_RETAIL_CTHINGCOMPONENTSET_ENTRIES` opt-in as it is, and file a HEADER_REQUESTS line if slot 15 needs more. DEF13 runs at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. **`PRIORITY beh17` small items:** the typed Interpolate opt-in that drops 0x0051EAB0's cast; the CTCBattleCharge.h declaration that drops
   0x004CC000's local model.
2. **CThing slot 41** as one unit (BEH16's closure): 0x004C8DA0, 0x00839080, 0x007037D0, 0x00667310, 0x006AD580, 0x00832840, each self to its
   Ego_r + FableWin spelling. If it does not fit your context, split it only where a sub-unit leaves no row binding a spelling that no row
   defines, and say so.
3. **CThing slot 15** 0x004CA930 CreateFromDef as T3 nf374's port with the 0x004CC9B0 reserve respell.
4. **rsC** with the staged CThing.h `_ORIGINAL_SAVE`: 0x004C9030 + binders 0x005296B0 / 0x008385B0 (+ 0x005299C0), NoThings 0x013B8A20.
5. 0x00970610 / 0x0095B280; MinionSitAtWork 0x0090F770 / 0x0090FBF0; 0x00934920; CThingMarker; JackOfBladesStage3; BackAway / HeroTitle /
   Marriage; nested entity-script Allocs in-class.

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, vtgate2; hdrcheck2 `=same` plus the
includer proof. No git; write only under `$A`; kill only your own PIDs. Hand back per run and per batch with NOTES.md, RULINGS_NEEDED.tsv,
NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv and the landing order. End with a short report.
