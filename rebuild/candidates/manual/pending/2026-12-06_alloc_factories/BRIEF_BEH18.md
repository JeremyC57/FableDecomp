# Agent BEH18 (2026-12-06): the behaviour lane after BEH17

You replace agent BEH17 (its rsI / rsBD / rs41 landed, `batches/2026-12-06_landing_beh17_*`; your worktree HEAD is that commit). Read:
1. `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH17.md` and `README.md` ("R1 ruled") in this folder (`<YOU>` = `BEH18`). Workspace
   `$S/w23/agentBEH18` (write only there); worktree `$S/w23/wt_BEH18` (FABLE_ROOT, read-only).
2. **`rebuild/candidates/manual/batches/2026-12-06_landing_beh17_rs41/README.md`** and its AGENT_NOTES.md (recipe notes: the in-TU
   noinline GetTCDriver specialization, the C2027 incomplete-CWorld trap).
3. **`$S/w23/agentBEH17/`** (NOTES.md, tools/), BEH16's staged_rsC/ and BEH15's triage of slot 15, read-only: copy what you use. Shared
   coordinator tools: `$S/w23/tools/` (ppid.py, slotscreen.py, symeq.py, vtgate2.py).

## Rules you inherit
As BRIEF_BEH17 (R522-7; ruling 9 with vtgate2 on every emitted `??_7`; NF532-4 identity by symeq.py; RN564-2; R-WFB1-AMBIG; R524-1; one
PDB set = proven; T3-named rows held unless your run is that port, and say so in NOTES so the coordinator closes the line; base-header proof
by transitive includers or a diff wholly inside unused new `#ifdef`s; a header edit that moves a line pins line-based asserts). RESULTS.tsv
old / new columns hold bare symbols only; hand back relabel.tsv when a row's name or class changes. Runs in land_scripted format with
EXPECTED_MOVES.tsv; land_check pre run by you (claim-only FAIL is fine). **Every** grade, compile and land_check call waits while
`$S/LANDING_IN_PROGRESS` exists. Keep the workspace small. Header set: BEH17's plus the CThing-family headers it used (CThingGameObject.h,
CThingCreatureBase.h, CThingAICreature.h, CThingPlayerCreature.h, CThingPhysical.h) and **CTCAssassinRush.h, CTCPerceiveThing.h**
(add-only), minus the def lane's. Before editing a header not named here, check it is not in BRIEF_DEF14.md's set and say which in NOTES.
CThingComponentSet.h / CSmallVector.h stay the def lane's: use DEF12's landed `FABLE_RETAIL_CTHINGCOMPONENTSET_ENTRIES` as it is. DEF14 runs
at the same time.

## Scope, in order (stop when your context runs low; keep tool output short)
1. **CThing slot 15** 0x004CA930 CreateFromDef as T3 nf374's port (closing that line) with the 0x004CC9B0 reserve respell.
2. **rsC** with the staged CThing.h `_ORIGINAL_SAVE`: 0x004C9030 + binders 0x005296B0 / 0x008385B0 (+ 0x005299C0 per T3 line 2777), NoThings
   0x013B8A20 (`PRIORITY beh14`).
3. **`PRIORITY beh18`:** the CTCAssassinRush.h / CTCPerceiveThing.h declarations that drop the last local classes of 0x004C8DA0 / 0x00832840.
4. 0x00970610 / 0x0095B280 full local-model ports; MinionSitAtWork local declarers 0x0090F770 / 0x0090FBF0; 0x00934920 (RN564-2);
   CThingMarker; JackOfBladesStage3; BackAway / HeroTitle / Marriage; nested entity-script Allocs in-class.

Every new row: strict headers + strict leaf, the relocation-symbol check, ppcheck, pk_all vs HEAD, vtgate2; hdrcheck2 `=same` plus the
includer proof. No git; write only under `$A`; kill only your own PIDs. Hand back per run and per batch with NOTES.md, RULINGS_NEEDED.tsv,
NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv and the landing order. End with a short report.
