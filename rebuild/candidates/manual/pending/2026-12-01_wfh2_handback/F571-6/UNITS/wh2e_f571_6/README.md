# Unit wh2e_f571_6 = F571-6 (WH2E, workflow wfh2; HEAD cce341f68e; tracker base = own sandbox base at HEAD, 0 differences from lwh1/post_trk)

One row, one unit (0x0045C614 CCreatureGenerationFamilyDef::operator=, the binder). The header item adds the PDB copy-assignment declaration
to engine/CCreatureGenerationFamilyDef.h. The row then drops its row-local CLongVector / CGenerateTypeVector / CCreatureGenerationFamilyDef
models for the header class with stlport `FABLE_RETAIL_STLP_VECTOR_ASSIGN`, so the two member assignments call the PDB vector operator=
spellings. Its operator= target 0x0045C64D (vector<ECreatureGeneratorGenerateType>::operator=) is not edited, because its landed self is
already the FableWin.pdb spelling. This row was its only stand-in binder, so the unit closes its split. 0x00454886 (vector<long>::operator=)
is also a relocation target, and it keeps its other stand-in binders.

## Row
- **0x0045C614** self unchanged (`??4CCreatureGenerationFamilyDef@@QAEAAV0@ABV0@@Z`, Ego_r + FableWin). The source now has a `// Leaf:` line,
  which HEAD's lacked.
  - The packed `FABLE_RETAIL_DEF_CLASS_BASE` CParentDefClassBase include is kept as HEAD has it.
  - It is followed by `FABLE_RETAIL_STLP_VECTOR_ASSIGN` + `FABLE_RETAIL_CCREATUREGENERATIONFAMILYDEF_ASSIGN_DECL` + `#include "engine/CCreatureGenerationFamilyDef.h"`.
    That header's own CParentDefClassBase include is guard-skipped.
  - `#pragma optimize("s", on)` now sits after the includes (F519-3).
  - The body is unchanged.
  - Callees: `??4CParentDefClassBase@@QAEAAV0@ABV0@@Z` (unchanged), `??4?$vector@JV?$allocator@J@std@@@std@@QAEAAV01@ABV01@@Z` (0x00454886's self),
    and `??4?$vector@W4ECreatureGeneratorGenerateType@@V?$allocator@W4ECreatureGeneratorGenerateType@@@std@@@std@@QAEAAV01@ABV01@@Z` (0x0045C64D's self).
- Test: HEAD's self-contained host test is kept (PASS in both vland ns runs). No tests/ entry.
- Catalog: unchanged (CCreatureGenerationFamilyDef::operator=). CATALOG.tsv is empty and there is no relabel.tsv.
- Names: the self is in Ego_r + FableWin. The vector<ECreatureGeneratorGenerateType> operator= is FableWin.pdb only (one PDB: proven, no descriptive line).
  The vector<long> operator= is the tracker's PDB spelling for 0x00454886.

## Header (HEADERS/, HEADERS_wh2e_f571_6.diff against the current repo copy; add-only, new opt-in)
- engine/CCreatureGenerationFamilyDef.h adds `FABLE_RETAIL_CCREATUREGENERATIONFAMILYDEF_ASSIGN_DECL` after the ALLOC opt-in's `#endif` and
  before `};` (the HEADER_QUEUE text). It declares `public: CCreatureGenerationFamilyDef& operator=(const CCreatureGenerationFamilyDef& other);`.
  - Declaration only, with no layout change.
  - The macro name was unused before. A grep of rebuild/ and tools/ finds it only in the NF571 hand-back and HEADER_QUEUE.
  - The hunk matches NF571's overlay ov/c614, with an updated comment, re-applied onto the HEAD copy.
- pin_asserts (evidence/pin_asserts.txt): pinned 0, because the header has no FABLE_STATIC_ASSERT.
- No new header, so the RHP37-3 census does not apply.
- Includers (evidence/includers/CCreatureGenerationFamilyDef.h.txt, from hclosure): 13 rows.
  - The rows: 0044c72b 00454dc5 0045c60f 00461ac8 004696c1 00749f00 0074a100 0074af50 0074b2b0 007c99f0 007fe040 008a9020 00974110.
  - equiv_check on the real tree: 0 / 13 differ.
  - equiv_check on the token tree (a planted top-level typedef): 13 / 13 flag. 0x0045C60F flags through its test only; its source names
    the header in a comment.
  - The unit row reaches the header only through its new source.
- Includer sample (evidence/includers/sample_objeq.txt; definers of the header's other opt-ins first): 0x0044C72B ALLOC, 0x004696C1 TRANSFER,
  0x0074B2B0 GENERATOR_CREATE_PASS29, then 0x00974110 (the header's founding row), 0x0045C60F (the Copy thunk that jumps to this row) and
  0x00749F00 (plain).
  - Each was compiled HEAD v overlay. None has catalog CompilerFlags.
  - Result: 6 / 6 SYMS_EQUAL SECTIONS_EQUAL.

## Gates (evidence/)
- **vland** (vland/; repo vland.py --recheck-landed, overlay on the new side only):
  - Non-strict: RELOCATION_MATCH PASS on both sides.
  - Strict: HEAD HEADER_POLICY (SHARED_HEADER_AVAILABLE CCreatureGenerationFamilyDef) -> new RELOCATION_MATCH PASS. Better.
- **objects** (objcmp/, syms/, SUMMARY.txt, on vland's ns objects):
  - The leaf is raw-equal and masked-equal, 57 / 57. The new `// Leaf:` is a defined symbol of the new object (exact line).
  - Defined symbols: identical.
  - Undefined symbols: `??4CLongVector@@QAEAAU0@ABU0@@Z` / `??4CGenerateTypeVector@@QAEAAU0@ABU0@@Z` are traded for the two PDB vector
    spellings, and nothing else changes. By R521-1's object test this is rename-only, but every full gate was run.
  - No ??_7 / ??_G / ??_E / ??_R in either object (0 / 0), so no vftable probe is needed.
- **.drectve** (drectve.txt): equal HEAD v new (`/DEFAULTLIB:"LIBC" /DEFAULTLIB:"OLDNAMES"`).
- **pk** (pk/; repo pk_all --leaf --tsv --merge-anon --fold-eg): the `# leaf` line names the self on both sides. No copies and no NEQ on
  either side. Nothing is gained, so no --addrs run.
- **layout** (layout/spec_wh2e.tsv, LAYMOVE_wh2e.tsv; repo laymove.py r3, --new-inc overlay): 12 / 12 SAME_OFFSET.
  - CCreatureGenerationFamilyDef: sizeof 92 = 92, Creatures 60 = 60, DifficultyLevel 72 = 72, GeneratorObject 76 = 76, GenerationTypes 80 = 80.
  - CParentDefClassBase: sizeof 57 = 57.
  - The two swapped vector models, member by member (HEAD row-local CLongVector / CGenerateTypeVector v the STLport vector):
    Creatures m_first / m_last / m_end 60 / 64 / 68 = _M_start / _M_finish / _M_end_of_storage._M_data 60 / 64 / 68, and GenerationTypes
    80 / 84 / 88 = 80 / 84 / 88. Each vector is 12 bytes on both sides.
  - The HEAD side dumped in `complete` mode. On the new side clang 18 crashed in complete mode, so it used the tool's `fallback plain+force` mode.
  - A first spec also asked for CParentDefClassBase `__vftable`, which read NO_FIELD on both sides because the vfptr belongs to its base
    CDefClassBase. That line was dropped from the spec rather than counted.
- **callee pairs** (callee/0045c614/pairs.txt; witness501s grade_src = reloc_identity.check, data refs included): RELOCATION_MATCH on both
  sides, 57 bytes, same offsets [10, 22, 46].
  - Differential: only the two vector spellings change.
  - Absolute: every new pair equals its target's tracker self (00431ed0, 00454886, 0045c64d SELF_EQ).
- **definer link** (link/; EXPECTED stated in tools/job_u1.sh before the run): HEAD objects of 0x0045C64D / 0x00454886 / 0x00431ED0 /
  0x0045C60F, plus the HEAD v new object of 0x0045C614.
  - Duplicates 0 -> 0, added 0.
  - Control (+ a planted second copy of the new 0x0045C614 object): added exactly 1, `??4CCreatureGenerationFamilyDef@@QAEAAV0@ABV0@@Z`, as stated.
  - The HEAD set leaves `??4CGenerateTypeVector..` / `??4CLongVector..` unresolved. The new set resolves both, and adds no new unresolved
    symbol (link/unresolved_counts.txt: 9 -> 7).
  - Scope: no other landed row names a symbol the unit gains. The self is unchanged, and the two PDB vector spellings are defined by their
    own landed rows.
- **name_gate** (ng/): FAIL(5) -> PASS. Gone: the two split FAILs, SHARED_HEADER_AVAILABLE, and the LOCAL_CLASS lines for CLongVector and
  CGenerateTypeVector.
- **table** (callee/0045c614/derive.txt; TABLE_CHANGES.tsv; HAND_TABLE_CHANGES.tsv header only; apply_table_dry.txt):
  - 0x0045C614 witnesses one line, `??4CGenerateTypeVector@@QAEAAU0@ABU0@@Z 0045c64d 0045c614`, and it does not reproduce. It gets a
    **replace** to the FableWin spelling, same target and witness. The new pair is tabled nowhere else.
  - The new vector<long> pair is already tabled under witness 00afe660 (NF517: no add).
  - HEAD's CLongVector pair was an untabled duplicate of the 004ec174 line, which is untouched.
  - apply_table --dry: replace 1, misses 0, multi-target 21 -> 21. Hand file: 0 lines, 21 -> 21.
- **old-spelling census** (census/old_spellings.txt):
  - `??4CGenerateTypeVector..` is emitted only by this row, so no landed object emits it after landing and the line is replaced.
  - `??4CLongVector..` is still declared by 24 other landed rows. Its only table line (witness 004ec174) is untouched.
- **hash-keyed lists**: 0x0045C614 has no line in datum_witnesses / einit_anchors / einit_thunks (case-blind grep), so there is no HASHLIST_CHANGES.
- **SELF_SYMBOLS**: one line with the self unchanged. Only leaf_given is refreshed, from HEAD's truncated `??4CCreatureGenerationFamilyDef@`
  to the full Leaf.
- **T3** (T3_PULL.tsv, T3_CLOSED.tsv, evidence/t3_grep.txt): no line names 0x0045C614 in any column.
  - nf303 938 (0x0045C64D) is **closed**: the unit removes its only stand-in binding, and the dry run moves 0045c64d to agree_pdb.
  - nf303 935 (0x00454886) and nf374 2918 (0x00431ED0) are pull_and_restore, because the unit does not answer them.
- **tracker** (trkdiff.txt; evidence/EXPECT.txt written first; own sandbox base at HEAD = lwh1/post_trk, 0 differences): agree_pdb 32,730 -> 32,731.
  - Moves: exactly EXPECTED_MOVES.tsv, 0045c64d split_fixable -> agree_pdb (pdb_sets fablewin, n_spellings 2 -> 1).
  - 0 NEW_SPLIT.
  - The sandbox applied TABLE_CHANGES, HAND_TABLE_CHANGES and SELF_SYMBOLS.
- **row-file includers**: no other row, test or header includes `CCreatureGenerationFamilyDef_operator_0045c614.cpp` through
  `../src/compiled/` (grep of rebuild/src, rebuild/tests and rebuild/include: none). No other landed row's input changes, apart from the
  header closure above.
- **header-name grep outside the closure**: 0x004696FA CPersistContext::TransferVector names engine/CCreatureGenerationFamilyDef.h only in a
  comment (line 15), with no #include, so it is not an includer. engine/INDEX.tsv lists the class as QUARANTINED with no opt-in list, so
  it needs no hunk.
- **stale** (evidence/stale_check.txt): orig/ source and test, and the header base, are cmp-equal to the repo. head/payload.json source
  and test equal the repo files.
- **locks**: 0045c614 was locked as WH2E and released before land_check pre (LOCKS.txt).
- **land_check pre** (land_check_pre_rundir.txt): the screen passes. It stops at holds only because the workflow claim `wfh2 header-port
  workflow` is still claimed; the row-level holds are clear.
  - Stage 3 was not run here, because it calls `git ls-files` / `git show` and this lane may not run git.
  - The own stale check above covers it.
- **debt** (DEBT.tsv): the kept HEAD test is a self-contained host model (RHP11-3 debt by class, pre-existing, unchanged).

## Lands
rows/0045c614.cpp, HEADERS_wh2e_f571_6.diff, TABLE_CHANGES.tsv (1 replace), SELF_SYMBOLS.tsv (0045c614, self unchanged), T3 close nf303 938,
and T3 pull_and_restore for nf303 935 and nf374 2918.
