# run gsm (agent DEF78, 2026-12-09): T3 nf291 self port of 0x0043151D GFSerialiseMapBinaryIn<long, CCharString> onto the shared bodies (three add-only header opt-ins)

HAND_TABLE_CHANGES: 1 lines. Headers changed: see below. Tests unchanged (self-contained models that do not include the row), not shipped. CATALOG_CHANGES: 0 lines; DESCRIPTIVE_NAMES: 0 lines; relabel.tsv: 0 lines. SELF_SYMBOLS: 1 lines. 1 tracker moves. T3_PULL: 1 lines. Base wt_T1B2 at 63f9a69ada.
Rows (1; rowchk + bchk + bchk2 2026-12-09: UNMATCHED 0, B pools 0, no B claim, not a landed row of any acctB / hand3c / landB batch (every file searched), T3 and claims as listed in evidence/ROWCHK.txt): 0043151d.

| row | self (new; old in brackets when it changes) | change |
|---|---|---|
| 0x0043151D | `??$GFSerialiseMapBinaryIn@JVCCharString@@U?$less@VCCharString@@@std@@@@YIXAAVCMemoryDataInputStream@@AAV?$map@VCCharString@@JU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@@Z` (old `??$GFSerialiseMapBinaryIn@JVCCharString@@U?$less@VCCharString@@@std@@@@YIXAAUCMemoryDataInputStreamReader@@AAV?$map@VCCharString@@JU?$less@VCCharString@@@std@@@std@@@Z`) | self port (T3 nf291 0x0043151D, rewritten by RN77-1): the row moves from its row-local stream reader / 3-parameter map / same-TU long-traits stand-in model onto the shared GFSerialiseMapBinaryIn body (engine/CPersistTraits.h, stlport/fable_map.h, the retail stream models |

**Read first.**
- **HAND_TABLE_CHANGES.tsv has 1 line.** It moves the witness of `?TransferBinaryIn@?$CPersistTraits@J@@QBEXAAUCMemoryDataInputStreamReader@@PAJ@Z` (0x0040FE60) from this row to the landed account-A row 0x00619620, which still references that spelling. The matching delete is in TABLE_CHANGES.tsv.
- **Three shared headers change.** All three changes are add-only opt-ins. HEADERS/ carries `engine/CPersistTraits.h`, `stlport/fable_containers.h` and `engine/CDataInputStream.h`. The grade used the GRADE_OVERLAY form: a full include copy with the three files swapped in (x/gov_gsm), because `stlport/fable_containers.h` is included by bare quoted name from its siblings. The includer proof is in HEADERS/logs/ppid.txt.
  - 25,678 includers: 25,662 same, 16 DIFF.
  - 14 of the 16 DIFFs are only the `__FILE__` path in assert strings from the ppid symlink copy; they read same once the include root is normalised (evidence/PPID_DIFF_normalised.txt).
  - The other 2 are tests 0x0064AE80 and 0x0064E978. Each defines `abort()` as `fixtureAbort(__LINE__)`. The six lines this run adds to std::pair move fable_containers.h's `__stl_throw_out_of_range` from line 2404 to 2410, so the abort code on that failure path changes. No code or pass-path change; an add-only opt-in in std::pair cannot avoid it.
  - Positive control: the row DIFFs.
- **Pick-any scaffolding, flagged for the reviewer (F-DEF78-1).** The row carries an explicit specialization `template<> inline void CPersistTraits<long>::TransferBinaryIn(...)`. It repeats the header's generic body text inside a `#pragma optimize("", on)` island. Its only purpose is to compile this TU's COMDAT copy of 0x0040FE60 in speed mode. Without it, the size TU emits a 99-byte copy, NEQ to retail's 129 bytes, and postsim holds the run under R524-1. With it, the copy is byte-EQ, PKLAND finds 0 and postsim holds 0. The form follows the R46-1 precedent of row 0x00A96E40 (`stdmap_map_00a96e40.cpp`, DEF47): an explicit specialization on the model's own text under the optimize state of the owner row. That precedent goes the other way, size on speed. An explicit instantiation (`template void ...`) cannot do this: VC7.1 generates it under the TU's size state, giving 99 bytes (tested, x/t v8). This is not routine; the reviewer should accept or reject it.

**What.** This is the T3 nf291 self port of row 0x0043151D, GFSerialiseMapBinaryIn<long, CCharString, less<CCharString> >. The row moves from its row-local Reader adapter and std models onto the shared bodies:
- engine/CPersistTraits.h FABLE_RETAIL_GFSERIALISEMAPBINARYIN, on stlport/fable_map.h and the retail stream models, as rows 0x007ADBF0 and 0x00632B90 do.
- New self: the two-PDB `??$GFSerialiseMapBinaryIn@JVCCharString@@U?$less@VCCharString@@@std@@@@YIXAAVCMemoryDataInputStream@@AAV?$map@...V?$allocator@...@std@@@Z`.
- Old self: the 0-set `...AAUCMemoryDataInputStreamReader@@...` spelling.

**Header opt-ins (all add-only; 0 hits elsewhere, evidence/MACRO_GREP.txt).**
1. `FABLE_RETAIL_CPERSISTTRAITS_CCHARSTRING_BINARYIN_FORCEINLINE` (engine/CPersistTraits.h): the CCharString key read is FABLE_FORCEINLINE. Under optimize("s"), plain inline leaves it a call, but retail expands it in place (0x00431598..0x004315B3).
2. `FABLE_RETAIL_STLP_PAIR_CONVERT_FORCEINLINE` (stlport/fable_containers.h): the `pair<const K,V>(const pair<K,V>&)` conversion before insert_unique is forced inline (0x004315C5..0x004315D7).
3. `FABLE_RETAIL_CDATAINPUTSTREAM_READ_ISVALIDPOSITION` (engine/CDataInputStream.h): Read spelled `!IsValidPosition(newPosition)`, then the in-chunk test. This is the spelling of the landed per-row models 0x00757990, 0x00755D00, 0x007AD7F0 and 0x0040FE60. It gives 0x0040FE60's block order: the #else spelling swaps the jb/ja targets of the two invalid-position exits, 2 bytes off. The leaf is EQ under both spellings.

**Table.**
- Three deletes on witness 0043151d: the made-up map::clear / map::insert spellings, and the Reader TransferBinaryIn, whose witness moves to 00619620.
- The new object binds only lines already in the table: `_Rb_tree::clear` 0x0043027A, `_Rb_tree::insert_unique` 0x00431606, and `CPersistTraits<long>::TransferBinaryIn(CMemoryDataInputStream&, long&)` 0x0040FE60.
- evidence/CENSUS_compile.txt covers 100 sources. The Reader traits spelling is still referenced by 00619620, and defined in the same TU by 00463732, 00475aa6 and 006c9e40. The two map spellings have no other user.

**Evidence and inference.**
- Verified: leaf 233 bytes and the 0x0040FE60 copy 129 bytes, both byte-EQ (clx + bdiff, x/t v7 = this row).
- Verified: both grades are RELOCATION_MATCH non-strict and strict. HEAD strict failed with SHARED_HEADER_AVAILABLE.
- Verified: the tracker moves split_fixable -> agree_pdb, and queue line 8149 goes partial -> closed.
- Inferred: retail's 0x0040FE60 is a speed-TU copy. Its 129-byte /O2 shape matches the speed-compiled body, and our size TU cannot produce it without the island.

## Table (TABLE_CHANGES, 3 lines: 3 deletes, 0 adds)
- delete `?clear@?$map@VCCharString@@JU?$less@VCCharString@@@std@@@std@@QAEXXZ` -> 0043027a (witness 0043151d)
- delete `?insert@?$map@VCCharString@@JU?$less@VCCharString@@@std@@@std@@QAE?AU?$pair@U_Rb_tree_iterator@std@@_N@2@ABU?$pair@$$CBVCCharString@@J@2@@Z` -> 00431606 (witness 0043151d)
- delete `?TransferBinaryIn@?$CPersistTraits@J@@QBEXAAUCMemoryDataInputStreamReader@@PAJ@Z` -> 0040fe60 (witness 0043151d)
- Census before the deletes: evidence/CENSUS_compile.txt (compile census at HEAD, object symbols) and evidence/CENSUS_only_binder.txt (identifier grep, worktree and main).

## Queue lines (evidence/QUEUE_STATUS_diff.txt, main tracker before v after)
- 8149 | land1011by | 0043151d | ??$GFSerialiseMapBinaryIn@JVCCharString@@U?$less@VCCharString@@@std@@@@YIXAAVCMemoryDataInputStream@@AAV?$map@VCCharString@@JU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@@Z | partial -> closed

## Gates (evidence/)
- Non-strict: RELOCATION_MATCH PASS head 1, new 1, after 1 of 1 rows. Strict: head 0, new 1; verdict lines DIFFERENT at head and new (R-NFB11-3: strict exactly as at HEAD).
- relsym: head `relsym: 1 objects, 0 problems, 0 vftables unbound at the retail address`; new `relsym: 1 objects, 0 problems, 0 vftables unbound at the retail address`; after `relsym: 1 objects, 0 problems, 0 vftables unbound at the retail address`.
- pk (main tables + run): 0 distinct NEQ. postsim holds: 0.
- purity: ## crawl/purity.py classify, HEAD (orig/) / new (rows/): 0043151d genuine/genuine
- passchk: passchk: 0 bad; ppcheck: 1 same / 0 DIFF; vtgate2 / vtmi: all OK.
- land_check pre: STOPPED only on T3 nf291 0x0043151D (the line this run pulls, T3_PULL.tsv); rest (REL=nf291): PASS (after the claim check).
- witness: {'table_lines': 0}; missing pairs: 0.
- Tracker (main, fresh before): 0043151d split_fixable -> agree_pdb.
