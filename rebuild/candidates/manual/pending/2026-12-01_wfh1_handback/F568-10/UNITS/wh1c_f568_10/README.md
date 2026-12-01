# Unit wh1c_f568_10 = F568-10 (WH1C, workflow wfh1; HEAD 53ae959c97, tracker base = own sandbox base at that HEAD, identical to g2/post_trk)

One row, one unit. 0x00BFC600 CPatchTesselationEdgeStrip::Load drops its row-local stream / array / strip models for the engine headers
and one new add-only opt-in. The four LoadVerts targets (0x00BFC880 / 0x00BFCA20 / 0x00BFCBC0 / 0x00BFCD60) do not change: they are
relocation targets whose only non-PDB spelling was this row's call (they keep their row-local class: DEBT.tsv).

## Row
- **0x00BFC600** `?Load@CPatchTesselationEdgeStrip@@QAE_NPAVCMemoryDataInputStream@@PAUCMovableResourceHandler@@@Z` ->
  `?Load@CPatchTesselationEdgeStrip@@QAE_NAAVCDataInputStream@@PAVCMovableResource@@@Z` (Ego_r 0x00A4AEB0 and FableWin 0x02E03980,
  Engine_Landscape_Tesselation_Edge_Strip.obj in both: ghidra_out/egor_pdb_names.tsv, fablewin_pdb_names.tsv).
  - Body: `StartPos = stream.ReadUWORD(); Size = stream.ReadUWORD(); Vertical = stream.ReadEBOOL();` then four early-returning
    `LoadVerts(<member>, stream, resource)` calls, on engine/CDataInputStream.h (FABLE_RETAIL_CDATAINPUTSTREAM) and
    engine/CPatchTesselationEdgeStrip.h (FABLE_RETAIL_CPATCHTESSELATIONEDGESTRIP_LOAD).
  - Callees: the four `??$LoadVerts@U<T>@CPatchTesselationEdgeStrip@@@CPatchTesselationEdgeStrip@@AAE_NAAV?$CEdgeStipVertexArray@U<T>@..@@@@AAVCDataInputStream@@PAVCMovableResource@@@Z`
    (Ego_r + FableWin private member template by reference = each target's landed self); `?ReadWithSrcChunkOverflow@CDataInputStream@@AAEXPAEJ@Z` unchanged.
  - Test: the HEAD test is kept (a self-contained flat copy; PASS in both vland runs). No tests/ entry. DEBT.tsv.
  - Catalog: unchanged (CPatchTesselationEdgeStrip::Load, module CPatchTesselationEdgeStrip): relabel.tsv / CATALOG.tsv empty.

## Header (HEADERS/, HEADERS_wh1c_f568_10.diff against the current repo copy, add-only, new opt-in)
- engine/CPatchTesselationEdgeStrip.h `FABLE_RETAIL_CPATCHTESSELATIONEDGESTRIP_LOAD`: forwards `class CDataInputStream; class CMovableResource;`
  before the class; at the end of the class `public: bool Load(CDataInputStream& stream, CMovableResource* resource);` /
  `private: template<class T> bool LoadVerts(CEdgeStipVertexArray<T>& verts, CDataInputStream& stream, CMovableResource* resource);` / `public:`.
  The macro name was unused before (grep of rebuild/ and tools/: only the F568-10 FOLLOWUPS / HEADER_QUEUE text).
- pin_asserts (evidence/pin_asserts.txt): pinned 0 (the one assert is already `FABLE_STATIC_ASSERT_AT(105, ...)`).
- No new header: the RHP37-3 census does not apply.
- Includers (evidence/includers/CPatchTesselationEdgeStrip.h.txt): hclosure 133 rows. equiv_check (evidence/equiv): real tree 0 / 133
  differ; token tree 11 / 133 flag (00b68da0 00be3970 00be4660 00be4fe0 00be5c30 00be5c60 00be5e50 00be6880 00be7be0 00bf6930 00bf7bc0);
  the 122 others are NOT_INCLUDED under their own defines (noflag_why.txt, 244 / 244 files). The unit row reaches the header only in its new source.
- Includer sample (evidence/includers/sample_objeq.txt; sibling opt-in definers first: 0x00BE4660 / 0x00BE4FE0 ACCESSORS + PASS31
  FindWaterVert, 0x00BE6880 PASS28 Reset / ResizeVertexCount, 0x00BE3970 PASS31 FindVert, then 0x00BE5C60, 0x00B68DA0), compiled
  HEAD v overlay: 6 / 6 SYMS_EQUAL SECTIONS_EQUAL.

## Gates (evidence/)
- **vland** (vland/; repo vland.py --recheck-landed, overlay on the new side only): non-strict RELOCATION_MATCH PASS both sides; strict
  HEAD HEADER_POLICY (4 SHARED_HEADER_AVAILABLE: CDataInputStream, CMemoryDataInputStream, CEdgeStipVertexArray, CPatchTesselationEdgeStrip)
  -> new RELOCATION_MATCH PASS, 0 SHARED_HEADER warns. Not worse. The 4 RELOC_NAME warns (catalog labels of the template targets) are on both sides.
- **objects** (objcmp/, syms/, SUMMARY.txt, on vland's ns objects): leaf raw-equal and masked-equal 362 / 362; the new `// Leaf:` is a
  defined symbol of the new object (exact line); no ??_7 / ??_G / ??_E / ??_R in either object (no vftable probe needed).
  Defined: the self respelled; pick-any `CMemoryDataInputStream::{IsValidPosition, Read, ReadBool, ReadUShort}` -> `CDataInputStream::{Read,
  ReadUWORD, ReadEBOOL, ReadType<G>, ReadType<E>}`. Undefined: only the four LoadVerts spellings.
- **.drectve** (drectve.txt): DIFF, equal under the callee respell map (byte-equal False, mapped-equal True, 6 = 6 tokens). VC7.1 emits one
  `/alternatename:??$LoadVerts@U<T>@..=?LoadVerts@..` per member-template callee (HEAD already had the four, for the stand-in spellings;
  grep: no `alternatename` in rebuild/include or verify_and_land.py, so the lines are the compiler's). The four lines follow the respelled
  callees; no line is gained or lost. NF531-1 conditions (as checked for C3 0x005E9B70): the member template is declared in the shared header
  (the new opt-in, landing with this unit); the four new right-hand sides `?LoadVerts@CPatchTesselationEdgeStrip@@AAE_NAAV?$CEdgeStipVertexArray@U<T>@..@@@@AAVCDataInputStream@@PAVCMovableResource@@@Z`
  are in no reloc_bindings line, no self_symbols line and no rebuild/src / tests / include file, and no LoadVerts row object defines a
  `?LoadVerts@` symbol or carries an alternatename line; no `drectve` T3 line names LoadVerts or 0x00BFC*. NF303 Q2 / NF531-1 therefore allow it.
- **pk** (pk/; repo pk_all --leaf --tsv --merge-anon --fold-eg): `# leaf` names the new self; no NEQ either side. The five gained copies
  (`CDataInputStream::Read / ReadUWORD / ReadEBOOL / ReadType<G> / ReadType<E>`) are pickany, NOADDR, leafref n, reach n: may land
  (R524-1); no reach-y copy, so no `--addrs` run was needed.
- **callee pairs** (callee/pairs.txt; witness501s grade_src = reloc_identity.check, data refs included): same 7 offsets both sides;
  differential = only the four LoadVerts spellings; absolute = every new pair's symbol is its target's tracker self (SELF_EQ 5 / 5).
- **layout** (layout/spec_wh1c.tsv, LAYMOVE_wh1c.tsv; committed laymove.py r3, `complete` mode both sides): 16 / 16 SAME_OFFSET:
  strip sizeof 44 = 44, StartPos 4, Size 6, Verts 8, FanBaseVerts 16, WaterVerts 24, WaterFanBaseVerts 32, Tesselated 40, Vertical 41,
  Verts.Data 8, Verts.Count 12, WaterFanBaseVerts.Count 36; HEAD CMemoryDataInputStream -> CDataInputStream: sizeof 24 = 24,
  m_position / StreamPos 4, m_pData / CurrentSourcePtr 12, m_remaining / SourceChunkBytesRemaining 20.
- **definer link** (link/; EXPECTED stated in tools/job_u1.sh before the run): the four LoadVerts rows (HEAD sources) + HEAD v new 0x00BFC600:
  duplicates 0 -> 0, added 0. Control (+ a planted second copy of the new object): added exactly 1,
  `?Load@CPatchTesselationEdgeStrip@@QAE_NAAVCDataInputStream@@PAVCMovableResource@@@Z`, as stated. The HEAD set leaves the four old
  LoadVerts spellings unresolved; the new set resolves all four (link/unresolved_counts.txt).
- **name_gate** (ng/): FAIL(13) -> FAIL(4); the 4 left are the RELOC_NAME template-label lines HEAD has too (self and the 4 calls now OK,
  the 4 SHARED_HEADER lines gone).
- **table** (table/derive.txt; TABLE_CHANGES.tsv; apply_table_dry.txt): the 4 lines witnessed by 00bfc600 do not reproduce; the new PDB
  pairs are in no table line (missing), so 4 `replace` (same target, same witness 00bfc600). ReadWithSrcChunkOverflow is tabled under its
  own witness (unchanged). apply_table --dry: replace 4, misses 0, multi-target 21 -> 21. HAND_TABLE_CHANGES.tsv: none (dry: 0, 21 -> 21).
- **census** (census/old_spellings_text.txt): the dropped Load / LoadVerts spellings are emitted only by the HEAD 0x00BFC600 source and
  its kept test (not a landed object); the LoadVerts rows mention CMovableResourceHandler only in a comment. No other binder (tracker
  n_spellings: the old LoadVerts spellings come from 00bfc600 only).
- **definer-link scope / row-file includers / new spelling** (census/new_spelling_and_scope.txt): no self_symbols line and no landed `// Leaf:`
  names the new self or any of the five gained pick-any copies; no landed file includes `_00bfc600.cpp`; the new Load / LoadVerts reference
  spellings are declared only under the new macro (defined by the unit row alone) and the LoadVerts rows' own models; no header inline body
  binds them (RHP14-5).
- **hash-keyed lists** (hashlists.txt): 0 lines in datum_witnesses / einit_anchors / einit_thunks.
- **T3** (T3_PULL.tsv, T3_CLOSED.tsv, evidence/t3_grep.txt): nf312 lines 1394..1397 name the four targets in column 2 (0x00BFC600 only in
  column 4): closed, answered by this unit. No line names 0x00BFC600 in column 2 / 3.
- **tracker** (trkdiff.txt; EXPECT.txt written first; own sandbox base at HEAD = g2 base, 0 differences): agree_pdb 32,685 -> 32,690;
  the 5 moves are EXPECTED_MOVES.tsv exactly (00bfc600 agree_unverified -> agree_pdb; the four targets split_fixable -> agree_pdb,
  n_spellings 2 -> 1); 0 NEW_SPLIT.
- **land_check pre** (land_check_pre_rundir.txt): screen OK; stops at holds only because the wfh1 claim line is still `claimed`.
  A --handback screen of the whole folder flagged only files under work/ (scratch objects, tracker sandbox copies; not hand-back).

## Locks / landing
Lock 00bfc600 (WH1C) taken at HEAD with the marker absent; released at hand-back. Before hand-back orig/ (source + test) and the header base
were cmp-equal to the repo. Lands: rows/00bfc600.cpp, HEADERS_wh1c_f568_10.diff, TABLE_CHANGES.tsv (4 replace), SELF_SYMBOLS.tsv, T3 closes.
