# wfm4 NAVQT notes (porter WM4NAVQT, 2026-12-02)

Second porter on this unit: the first was stopped by a container restart at about 02:20 and left no NOTES. Its rows, tests, header
overlay, grades, pk, link census and tracker dumps were re-read and re-checked here; what holds is reused, every gate is re-taken on
the final sources at the current HEAD (repo unchanged since 02:02 by `find -newer`, apart from the wfm4 BRIEF copy).

## Design (kept from the predecessor; nothing at HEAD contradicts it)
- NEW 0x00A79B30 `CNavQuadTreeNode::Initialise` (wfm2 P2 draft) lands on the engine headers. Its object emits, as pick-any COMDATs,
  the header's inline `CNavQuadTreeNode` ctor (98 B, EQ at 0x00A7A570) and the same-TU bodies of engine/CNavQuadTreeBuild.inl
  (`IsAreaClear` 1042 B EQ at 0x00A78E20, `IsAreaBlockedByLines`, the two `_M_insert_overflow` growth paths).
- Unit co-row 0x00A7A570 (binder, F-M2P2-1): ported from five row-local models (incl. a local `struct vector`, which spelled
  `U?$vector@_KU?$allocator`) onto engine/CNavQuadTreeNode.h; its self and its call to 0x00A79B30 now spell the PDB `V?$vector@_KV`.
  The object emits the header's inline ctor as a pick-any COMDAT through an anonymous-namespace placement helper (nf86 / nf88 form).
- Unit co-row 0x00A78E20 (owner of `IsAreaClear`): why it is in the unit. With the wfm2 draft alone, the link census v0 adds two
  NEW pick-any copies beside HEAD 0x00A78E20's NoDuplicates definitions (`IsAreaClear`, `vector<unsigned __int64>::_M_insert_overflow`):
  R-WFM2-DUP new pairs. Ported onto CNavQuadTreeBuild.inl (an address-of helper makes the object emit the inline body pick-any),
  the two rows link side by side; the census v1 adds 0 symbols and the planted control (v1 + HEAD 00a78e20.obj) adds exactly those 2.
  The port also removes 00a78e20's strong copy of `IsAreaBlockedByLines` that sat beside owner 0x00A76F30 (now Any v NoDuplicates).
- 0x0129DCAC (R-WFM4-3): the build TU reads the level table under the landed descriptive `g_QuadTreeLevelSizes`, through a new
  nested opt-in `FABLE_RETAIL_NAVQUADTREE_BUILD_LANDED_LEVEL_SIZES` in engine/CANavQuadTreeNode.h (GetSize body). LEVEL_SIZE stays
  a FOLLOWUPS lead. NEW and 00a78e20 define the macro; no HEAD row does.
- 0x013D2D2C BlockedNode keeps the landed spelling (F-M2P2-3 stays queued): DEBT.

## Source differences found and fixed (hand-authored)
- NEW: the wfm2 draft read the table as `LEVEL_SIZE[QuadTreeLevel] * 0.25f`; now `GetSize() * 0.25f` (the header inline, the same
  `fld [table + level*4]`), so the one spelling comes from the header branch. Grade unchanged (RELOCATION_MATCH).
- 0x00A7A570: the row-local `CANavQuadTreeNode(pos, level, layer) : ... LeafNode(true), Blocked(false)` + derived init list are the
  header's own inline ctor; bytes equal (leaf compare below). The placement-new helper is the emission harness only.
- 0x00A78E20: the row-local same-TU bodies are the .inl's bodies verbatim; the strong out-of-line specialisations become the .inl's
  `template<> inline` ones.

- 0x00A76640 (added to the unit by this porter). The predecessor's tracker dump (02:20, never read before the restart) showed
  0x00A76640 agree_unverified -> split_fixable: NEW calls `?GoToHigherDetail@CNavQuadTreeNode@@IBE_NABV?$vector@VC2DBoxF@@...` (the
  PDB spelling, egor 00bbcfd0 / fablewin 03286830, through the header's protected declaration) while the landed row's self was the
  stand-in `...QBE_NABUC2DBoxFVector@@@Z` (public, a row-local `struct C2DBoxFVector`). A split a new row opens against a landed owner
  is cleared by porting the owner in the same unit (brief), so 0x00A76640 was ported onto engine/CNavQuadTreeNode.h.
  - Retail 0x00A76640 read next to the HEAD object: both ends loaded before the empty test (end kept in edi), the box from
    `fld [level*4+table] ; fmul 0.5` and four stores, the first two corners as expanded fcomp chains, the last two through
    `call 0x00535CD0` with C2DVector temporaries copied by dword moves.
  - Source changes, one at a time: (1) the classes from the headers (CNavQuadTreeNode / CANavQuadTreeNode / C2DBoxF / C2DVector,
    STLport `std::vector<C2DBoxF>` whose `const_iterator` is `const C2DBoxF*`, so `begin()` / `end()` into two locals keeps the
    retail register use); (2) the node box is the header's inline `GetAreaCovering()` (its body is exactly the four stores; GetSize
    reads g_QuadTreeLevelSizes under the new nested opt-in); (3) the row-local `C2DBoxF::Contains(float, float)` helper (a made-up
    name, emitted as `?Contains@C2DBoxF@@QBE_NMM@Z` by HEAD) is gone: the first two corner tests are written as the comparisons
    themselves, in ContainsPoint's order (x >= TLX, x < BRX, y >= TLY, y < BRY). First grade RELOCATION_MATCH, leaf raw-equal
    289 B with equal relocations; strict PASS (HEAD strict is HEADER_POLICY).
  - New test on the real header: the row body pasted verbatim, ContainsPoint instrumented (call log + retail's half-open rule),
    765 cases against an independent corner oracle; mutation `<` -> `<=` in the pasted body FAILs.

## Process notes
- The predecessor's tools in work/tools were partly overwritten by copies of the SFX porter's (grade.sh, unit.sh, landed.sh, mk*.py)
  when this porter set up; no result depended on the lost versions (all gates were re-taken with vrun.sh / mk_unit.py / mk_landed.py).
- Runs voided by landing markers (wfr3 C07 at about 02:40, C08 02:43-02:45): link v2 / v2p (re-run), objeq sample (re-run), the
  equiv_check that may have overlapped (re-run). Grades of record: work/final.log (02:47-02:48), no marker.
- Disk: tracker sandboxes (100 MB each) were removed after extraction; one record dump (work/trk/t_B.tsv) kept.

## Gate log
(see GATES.md)
