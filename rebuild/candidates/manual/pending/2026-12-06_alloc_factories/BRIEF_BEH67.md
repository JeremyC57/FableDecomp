# Agent BEH67 (2026-12-08): the BEH naming lane after BEH66

You replace agent BEH66. Its five runs landed (`batches/2026-12-08_landing_beh66_*`): 0x00CDD2F0's inline-ctor form (uLS), the last tier-1 row
0x00EE9450 (nDC), and the uJB / uMG / uAF respells. **Tier 1 is finished.** This lane now works the BEH naming / re-port lines. Your worktree HEAD
is the commit that added this brief.

**Owner (2026-12-08):** account A resumes its lane; account B (the other Claude account, branch `FullDecomp-B`) works the remaining
`UNMATCHED_ROWS.tsv` rows. **Never touch an address that is in `rebuild/candidates/manual/UNMATCHED_ROWS.tsv`** (none of your queue is; if a
fix would need one, record it in RULINGS_NEEDED.tsv and move on).

## Environment
The scratchpad moved. The old path in BRIEF_COMMON (`/tmp/claude-0/-home-user-FableDecomp/5221bbec-.../scratchpad`) is now a symlink to it,
so either form works. Use:
```
export S=/tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad
source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentBEH67; W=$S/w23/wt_BEH67; T=$W/tools/decomp_pipeline/linux_lane/lane_tools; cd $W
```
- Wine pipe trap: if no `wineserver` is running (`pgrep -x wineserver32`, read-only check), the first `wine` call boots services that inherit
  the caller's stdout and hang the grader. The coordinator keeps one booted; if it is gone, run `wine cmd /c exit </dev/null >/dev/null 2>&1`
  once before grading.

## Read
1. In this folder: `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH66.md` (rules you inherit) and `README.md` ("R1 ruled"). `<YOU>` = `BEH67`.
   - Workspace: `$S/w23/agentBEH67` (write only there).
   - Worktree: `$S/w23/wt_BEH67` (FABLE_ROOT, read-only).
2. **The BEH66 landing records** `rebuild/candidates/manual/batches/2026-12-08_landing_beh66_uLS/README.md` (rulings RN66-1..5; the
   "Debt and open" list), and the `_nDC`, `_uJB`, `_uMG`, `_uAF` records with their AGENT_NOTES.md, HELD.tsv, NAME_FIXES.tsv, DEBT.tsv.
3. **The saved held run** `pending/2026-12-06_alloc_factories/held_beh66_uPS/` (uPS 0x0073FCB0, BEH66_HELD.tsv with the 0x0091E660 plan).
4. **The BEH lane's tool kit**, saved in the repo because the old scratchpad is gone:
   `tools/decomp_pipeline/linux_lane/lane_tools/agent_kits/beh66/` (with BEH66's AGENT_NOTES.md) and `agent_kits/earlier/` (ORIGIN.tsv).
   Copy what you use into `$A/tools/` and fix any hard-coded scratchpad path. Shared gates: `$S/w23/tools/` (= `lane_tools/coordinator/*.py`).

## Rules you inherit
Everything in BRIEF_BEH66's "Rules you inherit" (R41-1, R52-1 Option S, R56-1..3, R57-3, R47-2 / R58-2 / R55-1 / R57-4 T3 handling, R58-3,
R59-1, R61-1, R62-2, EXPECTED_MOVES_ALL columns `address old new run`, pk against main HEAD, derived lines, processes, evidence files, the
landing marker), plus BEH66's rulings RN66-1..5 and the gate practice in docs/HANDOFF.md ("Gate practice (2026-12-06)", R522-7).
- **Header set:** BEH66's, plus the claimed `engine/CLevelScriptNoMasterBase.h`, `engine/CGlobal_DebugCycleThroughSpeechScript.h`,
  `engine/CThingSearchTools.h`; add-only opt-ins. `engine/CTCFishing.h` and `NUISystem_CComponent*.h` are the DEF lane's (BRIEF_DEF57.md).
  A rename or a change to virtual-ness inside a shared header goes to RULINGS_NEEDED.tsv first (the coordinator announces it to account B).
- **Landing marker:** every gated call waits while `$S/LANDING_IN_PROGRESS` exists. DEF57 runs at the same time.

## Scope, in order (batch by batch)
Hand back each batch as soon as it passes all gates. Keep a running count in NOTES.md. Stop when your context runs low.
1. **`PRIORITY beh67`** (NAME_FIXES_QUEUE.tsv), in this order:
   - the Hover `??_G` chain: 0x00743D40 onto a virtual (UAE) `??1CModeHoverBase` model, then 0x00744130 / 0x007441A0 as thin rows;
   - 0x0073D9A0 (`IsAllowingPlayerSpecialMovementMoves` → the FableWin NCreatureMode spelling), then re-try uPS 0x0073FCB0 (RN66-5:
     it needs 0x0073FC10's typed-view `??_7` port first);
   - 0x0091E660 + 0x0091E4B0 (the GetAllThings<IsRegionNode> instance from 0x0091E4B0's own TU; the ExitPoint C3DVector debt);
   - the DEBT re-ports: 0x00EE90F0 / 0x00EE9480 onto engine/CGlobal_DebugCycleThroughSpeechScript.h; 0x00EE9F00 / 0x00EEB730 / 0x00EED060
     onto engine/CLevelScriptNoMasterBase.h (`FABLE_RETAIL_CLEVELSCRIPTNOMASTERBASE_CTOR_INLINE`); the 8 nB1 script Allocs (0x00EE90A0 +7)
     onto the CLevelScriptNoMasterBase base; 0x00CDD310 as a thin row on 0x00CDD2F0;
   - 0x00743DB0 (retail's out-of-line WalkInAllDirections ctor; no manifest row yet: hand it back as a new row with its manifest line);
   - optional: the 0x008E3720 uAF form.
2. **The older open `PRIORITY beh66` .. `beh60` lines**, newest first.

## Gates and hand-back
As BRIEF_BEH66.
- New rows in the batch form, with screened DERIVED_TABLE_CHANGES_proposed.tsv; ports / respells in land_scripted format.
- Include NOTES.md (with the count), RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv, HELD.tsv,
  DEBT.tsv (if any), EXPECTED_MOVES_ALL.tsv (with a header line), and the landing order.
- List every reloc_bindings line a run deletes or respells (the coordinator logs these for account B).
- End with a short report.
