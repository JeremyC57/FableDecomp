# B_STDAUX_1: four STLport template rows (two __copy, list::_M_insert_dispatch, vector::_M_insert_overflow) move onto the shared stlport / engine headers with their callers' spellings, so each becomes the pick-any home of the copy its caller already emits

Account B link-first kit (B2, group 2: wrong binding, split_unknown). Built with `respell_batch.py prep / build --headers` (hand
row edits; `logs/B_STDAUX_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`). Built at ad98352e96. Gated at ad98352e96: `KIT_B_STDAUX_1_GATES_PASS`
(`logs/land_check.log`).

**Problem.** Each row was a row-local model of an STLport template instance (a `SElement56` / local `CCountedPointer` struct with a
made-up free function, a local `namespace std` list, or a
vector over the placeholder `CUnprovenElement_00b6c4c0`), so it defined a stand-in spelling, while its callers spell the real STLport
instance and emit it as a pick-any COMDAT of their own: the callers resolved to their own copies (group 2 split_unknown,
W_nonrow_copy_pickany), and the rows were dead.

**Rows (4).** All self respells onto shared headers; no row-local class model is left. Each row is one explicit instantiation of the header
template, so its COMDAT is pick-any (selection 2) like the callers'; every pick-any COMDAT the row emits that a caller also emits was checked
comdat_cmp IDENTICAL (counts below; callers compiled at the tip with their own // Flags). No home helper, no header edit, no compiler flag
added (rows compile with their catalog flags, as at HEAD).
- 0x00A311B0 `??$__copy@PAU?$pair@KVC3DDummyObject@@@std@@PAU12@H@std@@YIPAU?$pair@KVC3DDummyObject@@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z`:
  stlport/fable_containers.h over engine/C3DDummyObject.h. MATCH. 1 / 1 shared COMDAT IDENTICAL to caller C3DMeshStats::InitialiseFromFileData
  0x00A2F740's (/Gr).
- 0x00ADCC80 `??$_M_insert_dispatch@U?$_List_iterator@VCVertexGroupBlock@@U?$_Const_traits@...@std@@@std@@@?$list@VCVertexGroupBlock@@...@1@1ABU__false_type@1@@Z`:
  stlport/fable_containers.h list under caller list<CVertexGroupBlock>::operator= 0x00ADD020's opt-ins (incl. its pick-any scaffold
  FABLE_RETAIL_STLP_TREE_ULONG_LONG_SIZE_OWNER, carried with the caller's reason). RELOCATION_MATCH. 42 / 42 shared COMDATs IDENTICAL.
- 0x00A95C00 `??$__copy@PAV?$CCountedPointer@VC3DGroup2@@@@PAV1@H@std@@YIPAV?$CCountedPointer@VC3DGroup2@@@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z`:
  engine/CCountedPointer.h (FABLE_RETAIL_CCOUNTEDPOINTER + _RELEASEDATA) + stlport/fable_containers.h. RELOCATION_MATCH. 4 / 4 shared
  COMDATs IDENTICAL to caller 0x00A90D60's; caller 0x00A985A0 references it undefined (binds the home).
- 0x00B6C4C0 `?_M_insert_overflow@?$vector@UCSubPatchSorterEntry@CEngineLandscapeRenderer@@V?$allocator@...@std@@@std@@QAEXPAUCSubPatchSorterEntry@CEngineLandscapeRenderer@@ABU34@ABU__false_type@2@I_N@Z`:
  engine/CEngineLandscapeRenderer.h (FABLE_RETAIL_CENGINELANDSCAPERENDERER_ZSORT, the callers' opt-in). RELOCATION_MATCH. 16 / 16 and 3 / 3
  shared COMDATs IDENTICAL to callers 0x00B67E30 / 0x00B6C840. The element is the header's CSubPatchSorterEntry, retiring the placeholder.

**Proof.** objeq_rename (0x00A311B0) and leafeq (the other three), per LEAFEQ.tsv. Callee pair (HAND.tsv, 0x00ADCC80): the old local model
called the stand-in `??0?$_Rb_tree@KU?$pair@$$CBKJ@std@@U?$less@K@2@@std@@QAE@ABV01@@Z`; the header body calls
`??0?$map@KJU?$less@K@std@@V?$allocator@U?$pair@$$CBKJ@std@@@2@@std@@QAE@ABV01@@Z`, the spelling 0x00A96E40's own self defines (both bind
0x00A96E40 at HEAD; the stand-in keeps its other binders 0x00ADC330 / 0x00ADC3B0 / 0x00ADC440, untouched).

**Names.** None of the four self spellings is in a PDB name set (egor / fablewin / egod_carved, grep -F on the full mangled name: 0 each).
DESCRIPTIVE.tsv adds each with basis `one-source:caller-binding` (precedent 0x00593235, B_DEQUEAUX_2, B_STDTPL_1): the callers named above
bind the spelling (reloc_bindings) and STLport 4.6 names the member. ORACLE_EDITS.tsv respells the two stand-in shaped catalog names
(`_global::Copy_SElement56_00a311b0`, `_global::Move_CountedPointer_00a95c00` -> `std::__copy`). Old self spellings: no binder, no other
definer (A rule 2657).

**Headers.** None changed.

**Link items cleared (group 2 wrong binding).** 0x00A311B0, 0x00ADCC80, 0x00A95C00, 0x00B6C4C0.

**Home changes.** Each row becomes the pick-any home of its instance; the callers' copies stay (pick-any, IDENTICAL). No copy retired, no
caller edited.

**Rows touched that are in band, not on B_LIST / out of band.** None (all four selves are on B_LIST; callers untouched).

**Moves.** EXPECTED_MOVES.tsv: the four rows split_unknown to agree_descriptive (the DESCRIPTIVE lines; as B_DEQUEAUX_2 / B_VMAPBOUND_1).

**Left.** 0 lines.

**Dropped.** 0x00B2EFB0 (std::__destroy_aux<CGraphicFrame*>) was in the first build: on the header under its caller 0x00B2D330's opt-ins it is
RELOCATION_MATCH and 9 / 9 IDENTICAL to the caller, but its object then emits pick-any ?UnInitialise@CGraphicFrame / ?Release@CGraphicFrameData
copies whose homes (0x0041C150, 0x0041C700, 0x00A00B90, 0x0041C090) are NODUPLICATES (gate 6b strong-definition pre-check, LNK2005), and a
??_GCGraphicFrame copy NEQ to its home 0x00B2ED60. It stays held.

## Landing
- Queue subject: `land: four STLport template rows (two __copy, list<CVertexGroupBlock>::_M_insert_dispatch, vector<CSubPatchSorterEntry>::_M_insert_overflow) move onto the shared headers with their callers' spellings as pick-any homes, 4 rows, 4 tracker moves`
- Body: `Link-first group 2 (account B, B2): each row was a row-local model defining a stand-in spelling while its callers spelt the real STLport instance and resolved to their own pick-any copies. Each row now explicitly instantiates the shared header template (MATCH / RELOCATION_MATCH, objeq_rename or leafeq), comdat_cmp IDENTICAL to the callers' copies; descriptive one-source:caller-binding names, two catalog stand-in names respelt. Built at ad98352e96.`
