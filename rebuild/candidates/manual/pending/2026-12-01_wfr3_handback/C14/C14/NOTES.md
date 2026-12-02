# C14 (wfr3 closure pool, porter W3C14): notes

## Result
- 30 units probed (VERDICTS.tsv, one reason each): **3 ported** (u7, u21, u22), 10 header_lane (u1, u2, u3, u4, u10, u11, u12, u18, u28,
  u30), 17 held, 0 not_naming. The batch has 4 rows: u28 (header_lane) also hands its 0x008546A0 half (RULINGS_NEEDED C14-R1).
- One land_scripted run dir, `batches/C14/`, 4 rows, one unit each (UNITS.tsv): 0x004B0310 (u7), 0x008546A0 (u28 partial), 0x008ED510 (u21),
  0x008ED4D0 (u22). RESULTS.tsv: 4 ACCEPT.
- Tracker dry run (base then new in one session, both REPO_STABLE with the same stamp; spec with the batch's own TABLE / HAND files via
  apply_tables and the three relabels; `evidence/trkdiff_C14.txt`): exactly the 8 moves of EXPECTED_MOVES.tsv (written first,
  `evidence/expected_written_before_run.txt`), plus the stated non-move narrowing 0x00694D10 split_fixable 3 -> 2. 0 new splits.
  - split_fixable -> agree_pdb: 0x004B0310 (self), 0x004B6AD0 (u7), 0x008ED440 (u21), 0x008ED3B0 (u22).
  - agree_unverified -> agree_pdb: 0x004B6AE0 (the CScriptDataBase deleter, unlanded; FableWin.pdb spelling, one PDB set).
  - rtti_identified -> agree_pdb: 0x008546A0 (self).
  - split_unknown -> agree_std: 0x008ED510, 0x008ED4D0 (selves).
  - Counts at that base: agree_pdb 32,968 -> 32,974; agree_std 5,357 -> 5,359; split_fixable 3,575 -> 3,571; split_unknown 6,157 -> 6,155;
    agree_unverified 3,597 -> 3,596; rtti_identified 1,938 -> 1,937.

## Route per row
- 0x004B0310 (u7): the row-local CActiveQuest, two-parameter CCountedPointer<T, Destroy> / SCountBlock, CRegionVector, C2DCoordI and CCharString
  views and the made-up free deleters DestroyScript / DestroyScriptData -> the nested CQuestManager::CActiveQuest of engine/CQuestManager.h
  (FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST + _ACTIVATEMULTIPLEQUESTS already declare this ctor; + FABLE_RETAIL_NSCRIPT for CScriptBase.h) on
  engine/CCountedPointer.h and fable_string.h. The count blocks now store ?DeleteData@?$CCountedPointer@VCScriptBase@@@@SIXPAX@Z (0x004B6AD0)
  and ?DeleteData@?$CCountedPointer@VCScriptDataBase@@@@SIXPAX@Z (0x004B6AE0, FableWin.pdb only). Self -> the Ego_r / FableWin
  ??0CActiveQuest@CQuestManager@@QAE@JABVCCharString@@ABVCScriptInfo@@PAVCScriptBase@@PAVCScriptDataBase@@_N@Z, the spelling the landed caller
  0x004B3CE0 already binds. relabel `004b0310 CQuestManager::CActiveQuest CActiveQuest`.
- 0x008546A0 (u28 half): the made-up free __fastcall CCreatureAction_SpiritReturnToHero_Initialise -> the virtual override
  ?Initialise@CCreatureAction_SpiritReturnToHero@@UAEXXZ on engine/CCreatureAction_SpiritReturnToHero.h (_VIRTUAL_MODEL: vftable 0x01275C54 slot
  12), engine/CCreatureActionBase.h (_FULL_MEMBERS: TotalTime +0x10, ActionTime +0x14) and engine/CMainGameComponent.h (inline GetConstantFPS).
  Base call: the PDB ?Initialise@CCreatureActionBase@@UAEXXZ. A bare `// Flags: /Oa` line states the catalog flags (name_gate reads it).
- 0x008ED510 (u21) / 0x008ED4D0 (u22): the made-up free Copy_ToNameInserter4 / 8 over SDefEntry / CDefNameInserter stand-ins -> the STLport
  std::for_each of stlport/fable_algorithm.h (FABLE_RETAIL_STLP_FOR_EACH_BODY), explicitly instantiated over CCharString* with the functor
  CCreateIndicesFromItemNames and over std::pair<long, CCharString>* with CCreateItemNamesFromIndices. That is the ??$for_each spelling the landed
  caller 0x008ED2B0 binds (a first probe with _For_each also matched but is not the caller's spelling). The functor operator() targets
  0x008ED440 / 0x008ED3B0 already self-spell ??RCCreateIndicesFromItemNames@@QAEXABVCCharString@@@Z /
  ??RCCreateItemNamesFromIndices@@QAEXABU?$pair@JVCCharString@@@std@@@Z. No engine header declares either functor, so each row defines its
  functor class (as the landed target rows and the caller do): name_gate keeps one LOCAL_CLASS finding each (DEBT C14-D4).
  relabel `008ed510 std for_each`, `008ed4d0 std for_each`.
- No header edit, no overlay, no test edit: the lander's pre stage grades HEAD as is.

## Gates (batches/C14/evidence)
- vland --recheck-landed HEAD and new: 4/4 RELOCATION_MATCH / PASS both (vland/). Strict (r449d): HEAD 004B0310 / 008546A0 HEADER_POLICY,
  the 008ED rows PASS -> new 4/4 RELOCATION_MATCH PASS; new has no warning.
- objcmp: leaf RAW_EQUAL 213/213, 31/31, 61/61, 61/61, relocation offsets equal, `.drectve` equal on all four (SUMMARY.txt). Each Leaf is a
  symbol its new object defines (exact match). The only relocation changes are the renames (callee/*_diff.txt).
- name_gate (run with the HEAD catalog labels; the relabels are not applied in its sandbox): 0x004B0310 FAIL (9) -> PASS; 0x008546A0 FAIL
  (DIFFER: HEAD has no Flags line) -> PASS; 0x008ED510 / 0x008ED4D0 FAIL (4) -> FAIL (1), the LOCAL_CLASS functor (DEBT C14-D4, no worse).
- purity: genuine on both sides for all four; no __asm / naked / _emit / volatile (purity.tsv). clang precheck rc=0 for orig and rows.
- pk_all --leaf on each new object: neq 0 (HEAD neq 0). 0x004B0310 gains the two DeleteData copies (leafref y, reach y), EQ at 0x004B6AD0 /
  0x004B6AE0 (R524-1 met), plus n / n dtor and STLport copies (EQ or NOADDR); 0x008546A0 gains only the inline GetConstantFPS (NOADDR, n / n);
  the 008ED rows gain nothing reachable. The new 0x004B0310 object references ??3@YAXPAX@Z and _free (DEBT C14-D3).
- Definer link (expected counts written first, link_C14_expected.txt): C14 HEAD 0 / new 0; plant HEAD 1 / new 1; C14def with the census
  objects 0x004B3CE0, 0x004B6AD0, 0x004B9B90, 0x0069F480, 0x00855200, 0x008550E0, 0x00854660, 0x008ED2B0, 0x008ED440, 0x008ED3B0: HEAD 0 / new
  0. The callers' references to the nested ctor, the slot-12 override and the two ??$for_each are unresolved at HEAD and resolved by the new rows.
- Callee pairs: differential (callee/*_diff.txt: exactly the respells) and absolute against the dry-run records (callee_abs.txt: 7 SELF, 1
  TABLE (ConstantFPS), 1 in the dry-run spellings (0x004B6AE0, unlanded), 0 NOT_BOUND).
- Layout (laymove r3, layout/): all lines numeric and SAME_OFFSET.
- Old-spelling census (oldspelling_census.tsv): DestroyScript, DestroyScriptData, CCreatureActionBase_Initialise, CDefNameInserter4 / 8
  operator= are named only by their batch row (and its own mock test) in rebuild/src and rebuild/tests; no source spells the mangled tokens: 5
  deletes, no rewitness.
- Table: TABLE_CHANGES 5 delete + 4 add (the two DeleteData pairs and the two functor operator() pairs; rederive.tsv); HAND_TABLE_CHANGES 1 add:
  the R527-1 vftable slot pair ?Initialise@CCreatureAction_SpiritReturnToHero@@UAEXXZ -> 0x008546A0, witness 0x00855200 (vt_slots/).
  apply_table --dry on the sandbox copy (diffed equal to the repo table after the C13 landing): misses 0, multi-target 21 -> 21 (both files).
- T3 (T3_SCAN_full.txt, every column, rows and relocation targets): lines 574, 588, 589 close (the stand-in table lines are deleted), 2257 close
  (names batch row 0x008546A0 in column 2: the lander holds that row until the line is pulled), 269 keep (T3_PULL.tsv).
- land_check by import (land_check_shape.txt): screen OK, results OK (4), holds stops only on the missing wfr3-C14 claim line (the coordinator's);
  0x008546A0 has T3 line nf324 (pulled in T3_PULL); all four locks released.
- Hash-keyed lists: no HEAD row_sha1 hit; no landed row includes a batch source (hash_lists.txt). orig/ equals the repo for all four rows,
  rows/ equals drafts/, and the sandbox oracles / catalog equal the repo at the end; no header newer than the orig copies (orig_cmp.txt).
  DESCRIPTIVE.tsv is header only (all spellings are PDB or STLport).
- Hold lists: rebuild/oracles/descriptive_names.tsv, COORDINATION_CLAIMS.tsv and naming/HEADER_QUEUE.tsv name none of the four rows, their
  moved targets 0x004B6AD0 / 0x004B6AE0 / 0x008ED440 / 0x008ED3B0, the caller 0x008ED2B0 or the old Copy_ToNameInserter selves; of the
  wfr3 pools only C14.tsv names them. NAME_FIXES_QUEUE mentions 0x008ED3B0 / 0x008ED440 only as call sites of other targets (not these spellings).
- Conditional row: 0x008546A0 is handed although u28 is header_lane (C14-R1), and the lander holds it until T3 line 2257 is pulled. If R1 is
  denied, drop with it: its rows.txt / RESULTS / UNITS / SELF_SYMBOLS / head payload lines, the CCreatureActionBase_Initialise delete in
  TABLE_CHANGES, the HAND_TABLE_CHANGES add, its EXPECTED_MOVES line (0x008546A0), T3_PULL line 2257, DEBT C14-D2 and its half of C14-D1;
  the other three rows stand alone (their moves, table lines and gates do not depend on it).
- Tests: none edited; the HEAD tests are self-contained mocks (DEBT C14-D1, C14-D5).

## Not handed although a probe matched
- 0x00996230 (u2) and 0x007EB030 (u23) each probed RELOCATION_MATCH on their engine headers (drafts/, evidence/probes/, pk neq 0), but the old
  spellings have more landed emitters (u2: 0x009967E0, which needs CompressStream / FinishCompressStream declarations, and 0x00996A40; u23: 18
  constructors), so alone neither row would move or narrow its target; locks released unedited (FOLLOWUPS C14-F3 / F9).

## Process notes
- Every probe, lock, orig/ copy, link and the vland / strict / name_gate / tracker chains checked LANDING_IN_PROGRESS first (absent at every
  check). The C13 landing changed reloc_bindings.tsv / self_symbols.tsv at 05:06Z while this pool ran: the sandbox oracles were re-copied and
  diffed equal before the table dry runs and the tracker run.
- At most two compile jobs at once (in practice one). One tracker dump at a time; work/ cleaned with clean.py at the end.
- No git, no rm / sleep / kill, no writes outside this folder. Tools are C13's (tools/), paths changed to C14; link.sh rewritten for C14's rows.
