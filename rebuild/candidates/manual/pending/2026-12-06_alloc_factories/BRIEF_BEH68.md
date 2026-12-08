# Agent BEH68 (2026-12-08): the BEH naming lane after BEH67

You replace agent BEH67. All five of its runs landed (`batches/2026-12-08_landing_beh67_{uDC,uNM,uHV,uPC,uLR}`):
- the Hover `??_G` chain: 0x00743D40 is now a virtual ~CModeHoverBase, and 0x00744130 / 0x007441A0 are thin rows;
- 0x0073D9A0 and 0x0073FC10 / 0x0073FCB0;
- the 0x0091E4B0 / 0x0091E660 GetAllThings<IsRegionNode> unit;
- the CGlobal_DebugCycleThroughSpeechScript re-port;
- the Pickpocket / Fish Alloc re-ports.

0x00EED060 was pulled from uNM (`landing_beh67_uNM/pulled_00eed060`). Your worktree HEAD is the commit that added this brief.

**Owner (2026-12-08):** account A works this lane; account B (the other Claude account, branch `FullDecomp-B`) works the remaining
`UNMATCHED_ROWS.tsv` rows (now `reserved (acctB ...)`). **Never touch an address that is in `rebuild/candidates/manual/UNMATCHED_ROWS.tsv`**.
If a fix would need one, record it in RULINGS_NEEDED.tsv and move on.

## Environment
```
export S=/tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad
source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentBEH68; W=$S/w23/wt_BEH68; T=$W/tools/decomp_pipeline/linux_lane/lane_tools; cd $W
```
- Wine pipe trap: if no `wineserver` is running (`pgrep -x wineserver32`, read-only check), the first `wine` call boots services that inherit
  the caller's stdout and hang the grader. The coordinator keeps one booted. If it is gone, run `wine cmd /c exit </dev/null >/dev/null 2>&1`
  once before grading.
- BEH67's workspace `$S/w23/agentBEH67/` (NOTES.md, tools/, runs/) stays on disk. Read it only; never write there.

## Read
1. In this folder: `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH66.md` and `BRIEF_BEH67.md` (the rules you inherit), and `README.md` ("R1 ruled").
   `<YOU>` = `BEH68`.
   - Workspace: `$S/w23/agentBEH68` (write only there).
   - Worktree: `$S/w23/wt_BEH68` (FABLE_ROOT, read-only).
2. **The BEH67 landing records**: `batches/2026-12-08_landing_beh67_uHV/README.md` (rulings RN67-1..4, the pick-any SYMEQ proof) and
   `_uLR/README.md`.
   - uLR's rulings: RN67-5 (s_unit_check now takes an anonymous-namespace Leaf with the `?A0x` hash wildcarded or in prefix form) and RN67-6
     (a lone anonymous-namespace self tracks agree_std, not agree_pdb: predict that).
   - The `_uDC`, `_uNM`, `_uPC` records, with their AGENT_NOTES / AGENT_NAME_FIXES / AGENT_DEBT files.
3. **GOTCHAS (2026-12-08 lines):**
   - An anonymous-namespace Leaf is written in the prefix form `...@?A0x`, in the row and in RESULTS `new`.
   - A claim note naming an address holds that row.
4. **The tool kit**: `$S/w23/agentBEH67/tools/` and `tools/decomp_pipeline/linux_lane/lane_tools/agent_kits/beh66/`. Copy what you use into
   `$A/tools/`. The shared gates are in `$S/w23/tools/` (= `lane_tools/coordinator/*.py`).

## Rules you inherit
- Everything in BRIEF_BEH67's "Rules you inherit", plus the BEH67 rulings RN67-1..6 and the gate practice in docs/HANDOFF.md ("Gate practice
  (2026-12-06)", R522-7).
- **Header set:**
  - BEH67's: the NScript script, NCreatureMode, CAIStateGroup, CLevelScriptNoMasterBase, CGlobal_DebugCycleThroughSpeechScript and
    CThingSearchTools headers, `engine/CAIStateGroup_MinionLeaveRegion.h` and `engine/CExpression_FishScript.h`.
  - New this time: `engine/NCreatureMode_CModeHoverBase.h` (RN67-4; a new shared header, add-only, the PDB layout).
  - Changes to these headers are add-only opt-ins.
  - A new header for Pickpocket / ToggleTimeDisplay goes in HEADER_REQUESTS.tsv first, with its includers.
  - `engine/CTCFishing.h`, `engine/CTCInventory*.h` and `NUISystem_CComponent*.h` belong to the DEF lane (agent DEF58 runs at the same time).
  - A rename or a change to virtual-ness inside a shared header goes to RULINGS_NEEDED.tsv first.
- **Landing marker:** every gated call waits while `$S/LANDING_IN_PROGRESS` exists.

## Scope, in order (batch by batch)
Hand back each batch as soon as it passes all gates. Keep a running count in NOTES.md. Stop when your context runs low.

1. **`PRIORITY beh68`** (NAME_FIXES_QUEUE.tsv; the uLR line is done), in this order:
   - **0x00EED030 → `?OnPersist@CGlobal_ToggleTimeDisplayScript@NScript@@UAEXAAVCPersistContext@@@Z`**
     - Source: PDB; vftable 0x012F57A0 slot 4. This is a row port.
     - Then re-land 0x00EED060 from `landing_beh67_uNM/pulled_00eed060`, re-graded against HEAD.
   - **RN67-4:** `engine/NCreatureMode_CModeHoverBase.h` with the re-port of 0x00744040 / 0x00744160 / 0x00743D40 / 0x008EAC40 / 0x008EC050,
     all in one landing.
     - 0x008EC050 → `??_GCModeHoverBase@NCreatureMode@@UAEPAXI@Z`.
     - The made-up spellings at 0x00742290 (BEH67 AGENT_NAME_FIXES).
   - **RN67-3:** re-port 0x00739E20 (~CModeBase) to the pick-any form, uLS style. This drops its LNK2005 pairs with 0x008CC310 / 0x00863110 /
     0x00743D40.
   - **RN67-1:** 0x00743D40's scaffolding emitter, only if a form without scaffolding exists. Otherwise record why not.
   - **The ctor DEBT rows** 0x00EE94A0 / 0x00EEAEC0 / 0x00EECEF0, moved to the uDC form (drops their LNK2005 pairs).
   - **The rest:**
     - the 8 nB1 script Allocs (0x00EE90A0 +7), onto the CLevelScriptNoMasterBase base;
     - 0x00743DB0, a new row: retail's out-of-line WalkInAllDirections ctor, handed back with its manifest line;
     - optional: the 0x008E3720 uAF form.
2. **The older open `PRIORITY beh66` .. `beh60` lines**, newest first.

## Gates and hand-back
As BRIEF_BEH67.
- New rows go in the batch form, with a screened DERIVED_TABLE_CHANGES_proposed.tsv. Ports / respells go in land_scripted format.
- Include:
  - NOTES.md (with the count), RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv, HELD.tsv and
    DEBT.tsv (if any);
  - EXPECTED_MOVES_ALL.tsv (columns `address old new run`, with a header line);
  - the landing order;
  - per run, the exact T3_PORT_QUEUE lines it answers (`source address`).
- List every reloc_bindings line a run deletes or respells (the coordinator logs these for account B).
- End with a short report.
