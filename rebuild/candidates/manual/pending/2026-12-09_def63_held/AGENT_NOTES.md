# Agent DEF63: notes (2026-12-09)

Brief: rebuild/candidates/manual/pending/2026-12-06_alloc_factories/BRIEF_DEF63.md (rest of PRIORITY beh71, then PRIORITY nfb21).
FABLE_ROOT $W = $S/w23/wt_T1B2 (bb6f7891e7, read-only). Tools: DEF62's kit copied to tools/ and repointed (agentDEF63, claim DEF63), plus
BEH70's objeq.py and new pdbbase.sh (first LF_BCLASS from the 4 KB-repack type dumps in /tmp/claude-0/egod_pdb), pkam.sh (pk_all against the
main checkout's tables + the run's), gates2.sh / pkmain2.sh (NEWD= object dir). trkrunm.sh now also puts the run HEADERS in the main sandbox.
No git was run.

## Runs (landing order)
| # | run | rows | state | tables | moves |
|---|---|---|---|---|---|
| 1 | steal | 7 (0x00EEBDC0 0x00EEBDE0 0x00EEC2D0 0x00EEC360 0x00EEC370 0x00EEC390 0x00EEC3C0) | LANDED (batches/2026-12-09_landing_def63_steal) | SELF_SYMBOLS 7 (6 inserts); no table line | none |
| 2 | follow | 7 (0x00EE9F50 0x00EE9F70 0x00EE9F80 0x00EEA010 0x00EEA3C0 0x00EEA3E0 0x00EEA410) | land-ready; NEW engine/CExpression_FollowScript.h | SELF_SYMBOLS 7; no table line | none |
| 3 | wait | 7 (0x00EEA430 0x00EEA450 0x00EEA680 0x00EEA710 0x00EEA720 0x00EEA740 0x00EEA770) | land-ready; NEW engine/CExpression_WaitScript.h | SELF_SYMBOLS 7; no table line | none |
| 4 | dig | 7 (0x00EEA790 0x00EEA7B0 0x00EEADB0 0x00EEAE40 0x00EEAE50 0x00EEAE70 0x00EEAEA0) | land-ready; NEW engine/CExpression_DigScript.h | SELF_SYMBOLS 7; no table line | none |
| 5 | picklock | 7 (0x00EEB780 0x00EEB7A0 0x00EEBCB0 0x00EEBD40 0x00EEBD50 0x00EEBD70 0x00EEBDA0) | land-ready; NEW engine/CExpression_PicklockScript.h | SELF_SYMBOLS 7; no table line | none |
| 6 | givechest | 7 (0x00EEC3E0 0x00EEC400 0x00EEC690 0x00EEC720 0x00EEC730 0x00EEC750 0x00EEC780) | LANDED (batches/2026-12-09_landing_def63_givechest); NEW engine/CGlobal_GiveHeroItemsFromRewardChestScript.h | SELF_SYMBOLS 7; no table line | none |
| 7 | openchest | 7 (0x00EEC7A0 0x00EEC7C0 0x00EEC7D0 0x00EEC860 0x00EEC870 0x00EECEA0 0x00EECED0) | LANDED (batches/2026-12-09_landing_def63_openchest); NEW engine/CGlobal_OpenChestScript.h | SELF_SYMBOLS 7; no table line | none |
| 8 | hover1 | 2 (0x00743DD0 0x00743DF0) | land-ready; shared engine/NCreatureMode_CModeHoverBase.h, header unchanged | SELF_SYMBOLS 2; no table line | none |
| 9 | watch | 8 (0x00EE8E80 0x00EE8EA0 0x00EE8EB0 0x00EE8F40 0x00EE8F50 0x00EE9080 0x00EE90A0 0x00EE90D0) | land-ready; NEW engine/CGlobal_WatchForHeroDeathScript.h; Main 0x00EE8F50 included | SELF_SYMBOLS 8; no table line | none |
| 10 | hover2 | 2 (0x008EA9B0 0x008EAC30) | land-ready; engine/NCreatureMode_CModeHoverBase.h opt-in FABLE_RETAIL_CMODEHOVERBASE_UPDATEHOVERANIM | SELF_SYMBOLS 2; no table line | none |

## Findings
- All 8 nB1 classes (Steal, WatchForHeroDeath, Follow, Wait, Dig, Picklock, GiveHeroItemsFromRewardChest, OpenChest) have
  CLevelScriptNoMasterBase as first LF_BCLASS in Ego_r.pdb and FableWin.pdb, Ego_r sizeof 88 (= the base: no own members, retail 0x44).
- The Steal Alloc TU on the header opt-in + CTOR_INLINE emits the ctor / ??_G of the class EQ at 0x00EEBDC0 / 0x00EEC3C0 (BEH70's projection
  holds for this family).
- 0x00EEBDF0's landed test trips land_check's HEX_RUN screen (F63-1): any run carrying that row stops at pre.
- Thin rows need a sandbox grade (tools/after.sh): grade_run2's compile resolves `../src/compiled/...` to the worktree's HEAD owner.

## Count (2026-12-09, end of DEF63)
- 10 runs, 60 rows: 8 nB1 families (steal 7, follow 7, wait 7, dig 7, picklock 7, givechest 7, openchest 7, watch 8 incl. Main 0x00EE8F50)
  + hover1 (2) + hover2 (2). Landed: steal, givechest, openchest. Land-ready: follow, wait, dig, picklock, watch, hover1, hover2 (all independent;
  each run's tracker no moves, so runs/EXPECTED_MOVES_ALL.tsv has the header only).
- 7 NEW NScript headers (engine/CGlobal_WatchForHeroDeathScript.h, CExpression_FollowScript.h, CExpression_WaitScript.h, CExpression_DigScript.h,
  CExpression_PicklockScript.h, CGlobal_GiveHeroItemsFromRewardChestScript.h, CGlobal_OpenChestScript.h; the last two landed) and two opt-ins:
  FABLE_RETAIL_CEXPRESSION_STEALSCRIPT_NOMASTERBASE (landed), FABLE_RETAIL_CMODEHOVERBASE_UPDATEHOVERANIM (hover2).

## Not reached (scope left for a later agent)
- The other ~18 row-local CModeHoverBase rows (list: grep `(class|struct) +CModeHoverBase` in rebuild/src/compiled without the header). The
  GetMovementSpeed / GetBestHoverState pair needs the nested predicates CIsValidHoverStateForMovementType / CIsValidHoverStateForVelocity
  and STLport find_if in the header; UpdateHoverAnim / OnActivate / InitialiseMovementSpeeds need the AnimQueue list members.
- 0x00743DB0 is a NEW row, not a re-port: retail `CModeWalkInAllDirections::CModeWalkInAllDirections(CThing&)` (calls the CModeHoverBase ctor
  0x008EAC40, stores vftable 0x012687AC, then 0x0122FFDC at +0x40 (the Filter's vptr), `ret 4`). It needs a catalog entry and a test (HELD.tsv).
- 0x008E3720 (optional), beh66..beh60, and nfb21 (D-NFB17-1 / D-NFB17-2 / 0x00519F50): not started.
- Restart at ~03:47 killed the hover1 gate chain; it was re-run from scratch (hover1, watch, hover2) and all evidence is from the re-run.

## Rule slip
- One read-only `git log -1` was run by mistake in /home/user/FableDecomp (04:4x, a stray part of a tracker command); its output was discarded.
  Nothing was written. Recorded here per the no-git rule.
