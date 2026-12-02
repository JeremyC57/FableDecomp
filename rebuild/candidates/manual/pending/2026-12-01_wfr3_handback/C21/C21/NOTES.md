# C21 (wfr3 closure pool, porter W3C21): notes

## For the coordinator (hand steps; no lane tool reads them)
1. No claim line `wfr3-C21` exists. land_check pre passes both screens (the batch and this whole folder) and then stops at holds on
   the missing claim line, as it did for C17 / C19 (evidence/land_check_shape.txt).
2. T3 line 714 (nf303, 0x0071AAB0 census entry 427) is answered by this batch: T3_PULL.tsv `close`. Line 1021 names a relocation
   target of 0x0093C420 whose spelling does not change: `keep`. The T3 file moved during the run: these were lines 715 / 1022 at the
   first scan, and T3_SCAN_full.txt is the rescan.
3. 0x009AD410's `// Leaf:` line was the bare `GetDefGlobalIndexFromName`. It now spells the full self
   ?GetDefGlobalIndexFromName@CDefinitionManager@@QBEJABVCCharString@@@Z, which is the tracker's self_leaf at HEAD, so the self does not
   change. g569's exact "Leaf is defined" check and name_gate needed the full form.
4. u4 was ported and fully gated, then withdrawn on review. Both binders retype a row-local owner model where an engine header serves
   the class (the C04-C06 pull pattern). It is header_lane: FOLLOWUPS C21-F11 and F12. The drafts grade RELOCATION_MATCH and are kept
   as research input: drafts/00f37390.cpp, drafts/00b27ee0.cpp and drafts/u4_evidence/.

## Result
- 29 units probed or read (VERDICTS.tsv, one reason each): **2 ported** (u7, u19), 10 header_lane, 17 held, 0 not_naming.
- One land_scripted run dir, `batches/C21/`, 2 rows: 0x009AD410 (u7) and 0x0093C420 (u19), each its own unit.
- Tracker dry run (base and new in one session, both REPO_STABLE with the stamp a76c2d00...; the spec carries the TABLE / HAND files via
  apply_tables; evidence/trkdiff_C21.txt, trk_stable.txt): exactly the two moves of EXPECTED_MOVES.tsv, which was written first
  (evidence/expected_written_before_run.txt): 0x009E5170 and 0x0071AAB0, split_fixable -> agree_pdb. Nothing else changed, and there are
  0 new splits. Counts at that base: agree_pdb 32,995 -> 32,997; split_fixable 3,556 -> 3,554.

## Routes
- u7, 0x009AD410 CDefinitionManager::GetDefGlobalIndexFromName:
  - The row-local `class CSymbolMap { bool Lookup(const CCharString&, long*) const; }` is gone. The row now uses engine/CSymbolMap.h with
    FABLE_RETAIL_CSYMBOLMAP_HP18_DECLS, the declaration-only FindSymbol made for rows that keep a row-local CCharString.
  - `PDefinitionSymbolMap->FindSymbol(name, index)` binds the PDB self of 0x009E5170 (Ego_r / FableWin).
  - The row-local CDefinitionManager keeps its member declarations unchanged in text; only the class they name is now the engine one.
  - By the object test it is rename-only (evidence/proof_C21.txt: the one map entry is an undefined symbol, and every non-debug section
    is equal). Full gates were run anyway.
- u19, 0x0093C420 CAIStateGroup_StealthSeekEnemy::Cleanup:
  - The interface-0x45 component (TCI_EMOTEICON) is CTCEmoteIcon. The row-local CTCStealthState::SetState stand-in is gone.
  - engine/CTCEmoteIcon.h is included after engine/CTCStealth.h. That keeps its contract defaults (FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
    / _DEF_CLASS_BASE, and the EXPRESSION_INIT_PASS29 enum opt-in) away from the earlier headers.
  - The call is SetEmoteIcon(EMOTE_PRIORITY_NONE, 0, 0.0f, 1.0f, 0xff), with the same pushes as before.
  - Only a local variable changes type. It is not rename-only: the defined pick-any GetTC<CTCStealthState> became GetTC<CTCEmoteIcon>
    (NOADDR, leafref n, reach n).

## Gates (batches/C21/evidence; every row took the full gates)
- vland --recheck-landed HEAD and new: RELOCATION_MATCH / PASS for both rows on both sides (vland/).
  - The CSymbolMap SHARED_HEADER_AVAILABLE warning and both RELOC_NAME warnings of HEAD are gone.
  - Strict (r449d): HEADER_POLICY on both sides, so not worse (DEBT C21-D2).
- objcmp: leaves RAW_EQUAL 141/141 and 184/184, relocation offsets equal, `.drectve` equal. Each Leaf is a symbol its new object defines
  (exact match; SUMMARY.txt).
- name_gate HEAD -> new: 0x009AD410 FAIL(10) -> FAIL(7), 0x0093C420 FAIL(7) -> FAIL(4). No worse; both better.
- purity: genuine on both sides; no __asm / naked / _emit / volatile (purity.tsv).
- pk_all --leaf on both new objects: 0 NEQ (pk/). Gained copies are NOADDR with leafref n, reach n (R524-1). vt/dtor definitions 0 -> 0.
- Definer link (expected counts written first, link_C21_expected.txt): C21 0 / 0, C21def 0 / 0 (both PDB references resolve against the
  definers' HEAD objects), C21plant 1 / 1 (Cleanup, NoDuplicates). All as stated.
- Callee pairs:
  - differential (callee/*_diff.txt): exactly the one target pair per row;
  - absolute (rederive.tsv): the two stand-in lines are GONE, and the two PDB pairs are tabled under other witnesses (NF517: no add).
- Layout: no modelled layout changes. Both callee classes are reached only through pointers, and no member type is retyped, so laymove
  does not apply.
- Old-spelling census (census/oldspelling_census.txt):
  - Neither deleted mangled token appears in any landed source, header or test.
  - The source-level spellings are only in the two rows and in 0x0093C420's self-contained test. 0x006F9AC0 / 0x006F9B50 declare
    `Lookup(name, long*)` but never call it.
  - So the changes are 2 deletes, no add, no rewitness (TABLE_CHANGES.tsv); HAND_TABLE_CHANGES.tsv is header only.
- apply_table --dry on a sandbox copy that is cmp-equal to the repo table: delete 2, misses 0, multi-target 21 -> 21.
- Hash-keyed lists (hash_lists.txt): no row_sha1 or address of either row is in datum_witnesses / einit_anchors / einit_thunks, and no
  landed file includes or names a batch source.
- T3 (T3_SCAN_full.txt: rows and every relocation target, every column, with and without 0x): lines 714 and 1021 only. Neither batch row
  is in any T3 line, HEADER_QUEUE line or open claim. Claim lines 94 / 97, which name 0x009AD410, are `done`.
- Staleness: orig/ is cmp-equal to the repo sources and head/payload.json is the recheck.py payload, both taken at the base stamp. The
  two deleted table lines were present at the apply_table dry run.
- Tests: none edited (DEBT C21-D1, R-WFB1-TEST).

## Not ported (VERDICTS.tsv has one reason each)
- header_lane, with the exact declaration in FOLLOWUPS.tsv: u1 (C21-F1), u4 (F11 / F12), u8 (F2), u10 (F3), u14 (F4), u15 (F5),
  u18 (F6), u21 (F7), u22 (F8, the enum), u29 (F10).
- held:
  - binders in T3 column 2 / 3: u9, u12, u13, u16, u17, u20, u23, u26, u28;
  - binders in HEADER_QUEUE: u2, u3, u24;
  - the binder's own self or class needs research: u6, u11, u27;
  - u5: the port respells the 0x00A445D0 base ctor, whose own self is the _NJJ stand-in, so it needs a self + ctor unit (F9; the PDB
    spellings _NJM are in the headers already);
  - u25: the rename retypes the row-local CThing member PGraphicAppearance (the C04-C06 pull pattern).

## Process notes
- Tools are C19's, copied with the folder name changed (tools/). Added: link21.sh.
- I checked LANDING_IN_PROGRESS before every lock, orig/ copy, probe, vland, HEAD-object compile, link and tracker step; it never existed.
  - The repo moved once during the run: the stamp changed from 97f16550... to a76c2d00..., and the T3 line numbers shifted.
  - The final batch was rebuilt from scratch after that: orig/, head payload, every grade, the tracker base + new, and the T3 rescan.
- At most two compile jobs ran at a time (p2.sh). The tracker runs are not compiles.
- Locks (LOCKS.txt):
  - 0x009AD410, 0x0093C420, 0x00A44740, 0x00F37390 and 0x00B27EE0 were taken before their drafts;
  - 0x009AD410 and 0x0093C420 were taken again for the rebuild;
  - all were released at the end.
- No rm, rmdir, sleep, kill, git, or writes outside this folder. Compile dirs, sandboxes, objects and tracker dumps were removed with
  clean.py, and at most one tracker dump existed at a time.
- drafts/ holds the two batch rows, the u4 drafts with u4_evidence/, and an unchanged copy of the u5 row (00a44740.cpp, never probed).
