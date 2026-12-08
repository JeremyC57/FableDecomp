# Agent BEH69 (2026-12-08): the BEH naming lane after BEH68, plus account B's name fixes

You replace agent BEH68. All four of its runs landed (`batches/2026-12-08_landing_beh68_{uTD,uCT,uMB,uHB}`):
- 0x00EED030's OnPersist port and the 0x00EED060 re-land;
- the three script ctor units in the pick-any form;
- ~CModeBase 0x00739E20 in the pick-any form;
- the new shared header engine/NCreatureMode_CModeHoverBase.h, with 0x00744040 / 0x00744160 / 0x00743D40 / 0x008EAC40 / 0x008EC050 on it.

Your worktree HEAD is the commit that added this brief.

**Owner (2026-12-08):** account A works this lane; account B (the other Claude account, branch `FullDecomp-B`) works the remaining
`UNMATCHED_ROWS.tsv` rows. **Never touch an address that is in `rebuild/candidates/manual/UNMATCHED_ROWS.tsv`.** If a fix would need one,
record it in RULINGS_NEEDED.tsv and move on.

## Environment
```
export S=/tmp/claude-0/-home-user-FableDecomp/40effb6c-294b-5111-9a88-ca0c32f095ec/scratchpad
source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentBEH69; W=$S/w23/wt_BEH69; T=$W/tools/decomp_pipeline/linux_lane/lane_tools; cd $W
```
- **Wine pipe trap:** if `pgrep -x wineserver32` finds nothing, run `wine cmd /c exit </dev/null >/dev/null 2>&1` once before grading.
- BEH68's workspace `$S/w23/agentBEH68/` (NOTES.md, tools/, runs/) stays on disk. Read it only; never write there.
- **Disk is tight** (about 3 to 7 GB free machine-wide). Delete grade and object trees under `$A` once a run is recorded, and never copy the
  worktree.

## Read
1. In this folder: `BRIEF_COMMON.md`, `BRIEF_BEH.md`, `BRIEF_BEH67.md` and `BRIEF_BEH68.md` (the rules you inherit), and `README.md` ("R1 ruled").
   `<YOU>` = `BEH69`.
2. **The BEH68 landing record** `batches/2026-12-08_landing_beh68_uTD/README.md` (rulings RN68-1..3 and 4-6) with its AGENT_* files
   (HEADER_REQUESTS, DEBT, NAME_FIXES, NOTES), and the `_uCT`, `_uMB`, `_uHB` folders' AGENT_README.md.
3. **Account B's name fixes:** the `acctB_b12b` / `acctB_b12b2` lines of naming/NAME_FIXES_QUEUE.tsv, and B's records
   `batches/2026-12-08_landing_acctB_b12b` / `_b12b2` (read only; the rows there are B's).
4. **GOTCHAS (2026-12-08 lines)** and the tool kit: `$S/w23/agentBEH68/tools/` and
   `tools/decomp_pipeline/linux_lane/lane_tools/agent_kits/beh66/`. Copy what you use into `$A/tools/`. The shared gates are in `$S/w23/tools/`.

## Rules you inherit
- Everything in BRIEF_BEH68's "Rules you inherit", plus RN68-1..3 and the gate practice in docs/HANDOFF.md ("Gate practice (2026-12-06)",
  R522-7).
- **Header set:**
  - Yours: the NCreatureMode, CAIStateGroup (except CAIStateGroup_OpinionReactionRoot.h), CLevelScriptNoMasterBase,
    CGlobal_DebugCycleThroughSpeechScript, CThingSearchTools, CAIStateGroup_MinionLeaveRegion, CExpression_FishScript and
    NCreatureMode_CModeHoverBase headers, add-only.
  - New this time: `engine/CGlobal_ToggleTimeDisplayScript.h` and `engine/CExpression_PickpocketScript.h` (BEH68's header requests,
    granted: new shared headers, PDB layout).
  - **Not yours** (agent T1B1 runs at the same time): `engine/NScript*.h`, `engine/CQ_*.h`, `engine/CV_*.h`, `engine/CScript*.h`,
    `engine/CWorld.h`, `engine/CAIStateGroup_OpinionReactionRoot.h`. Request a change to one in HEADER_REQUESTS.tsv.
  - The DEF lane's headers are not yours either: `engine/CTCIdleScheduler.h`, `engine/CTCInventory*.h`, `engine/CTCFishing.h`,
    `NUISystem_CComponent*.h`, `NUISystem_CClickable.h`, and the def headers.
  - B's headers from its latest landing (`engine/CCombatAction_StabThing.h`, `CCombatAction_KickThingOnGround.h`,
    `CCreatureAction_InterruptableMidAttackAutoTurn.h`) are B's: request, never edit.
  - A rename or a change to virtual-ness inside a shared header goes to RULINGS_NEEDED.tsv first.
- **EXPECTED_MOVES_ALL.tsv columns:** exactly `address old new run`, with a header line.
- **Landing marker:** every gated call waits while `$S/LANDING_IN_PROGRESS` exists.
- **No git** (not even read-only). Write only under `$A`. Kill only PIDs you started.
- Never repeat a failing call more than twice with the same arguments.

## Scope, in order (batch by batch)
Hand back each run as soon as it passes all gates. Keep a running count in NOTES.md. Stop when your context runs low.

1. **Account B's name fixes** (`acctB_b12b`, `acctB_b12b2`; B asked for these):
   - 0x00668B80, 0x006F09D0, 0x00792240, 0x0078E3F0, 0x007926C0, 0x0078E5B0, 0x00793A00, 0x00F3C990: each landed spelling (self and
     bindings) to the spelling B gives, with two sources each (or one PDB set, noted).
   - 0x00668B80 and 0x00F3C990 have no landed self (self_symbols): for them only the catalog label (relabel.tsv) and bindings change.
   - B notes 0x0078E5B0 may be an ICF fold of two constructors: decide from the bytes and both PDBs, and say why.
   - Check each address against UNMATCHED_ROWS.tsv first. B's own rows (`landing_acctB_*`) are not to be re-ported; only A's landed rows
     and the reloc_bindings lines change.
2. **`PRIORITY beh69`** (NAME_FIXES_QUEUE.tsv), in this order:
   - 0x00742290: the made-up self and binder → the folded STLport `_List_base<CCountedPointer<T> >::clear`;
   - the two new headers, then move their landed includers onto them; the 0x00EED030 file rename (`global_...` → the class name);
   - the BEH68 DEBT scaffolding emitters (uCT / uMB), only if a form without scaffolding exists; otherwise record why not;
   - the about 21 rows that still model CModeHoverBase locally → engine/NCreatureMode_CModeHoverBase.h;
   - the rest: the 8 nB1 script Allocs (0x00EE90A0 +7) onto CLevelScriptNoMasterBase, 0x00743DB0 (new row, with its manifest line), optional
     0x008E3720.
3. **The older open `PRIORITY beh66` .. `beh60` lines**, newest first.

## Gates and hand-back
As BRIEF_BEH68.
- New rows go in the batch form, with a screened DERIVED_TABLE_CHANGES_proposed.tsv. Ports / respells go in land_scripted format.
- **TABLE_CHANGES.tsv:** one line per (symbol, target). reloc_bindings keeps one witness per pair, so a second `add` of the same pair makes
  apply_table refuse the whole table (DEF59 cb).
- Include:
  - NOTES.md (with the count), RULINGS_NEEDED.tsv, NAME_FIXES.tsv, HEADER_REQUESTS.tsv, R522_7.tsv, DESCRIPTIVE_NAMES.tsv, HELD.tsv and
    DEBT.tsv (if any);
  - EXPECTED_MOVES_ALL.tsv (columns `address old new run`, with a header line);
  - the landing order;
  - per run, the exact T3_PORT_QUEUE lines it answers (`source address`).
- List every reloc_bindings line a run deletes or respells (the coordinator logs these for account B).
- End with a short report.
