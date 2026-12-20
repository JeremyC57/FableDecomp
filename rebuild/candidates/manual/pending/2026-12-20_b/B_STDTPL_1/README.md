# B_STDTPL_1: five STLport member rows (two vector::resize, map::operator[], set const_iterator::operator++, list::erase) move onto the shared stlport headers with their callers' spellings, so each becomes the pick-any home of the copy its caller already emits

Account B link-first kit (B2, group 2: wrong binding, split_unknown). Built with `respell_batch.py prep / build --headers` (hand row
edits; `logs/B_STDTPL_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`). Built at c1ff877167. Gated at c1ff877167: `KIT_B_STDTPL_1_GATES_PASS` (`logs/land_check.log`).

**Problem.** Each row was a row-local model of an STLport member instance (a `CRetailVector_<addr>` struct, a one-argument map / list
model, or an iterator over `CUnprovenValue_<addr>`), so it defined a stand-in spelling, while its only caller spells the real STLport
instance and emits it as a pick-any COMDAT of its own: the caller resolved to its own copy (group 2 split_unknown,
W_nonrow_copy_pickany), and the row was dead.

**Rows (5).** All self respells onto shared headers; no row-local class model is left. Each row is an explicit instantiation of the
header member, so its COMDAT is pick-any (selection 2) like the caller's; every pick-any COMDAT the row emits that the caller also emits
was checked comdat_cmp IDENTICAL (counts below; callers compiled at the tip with their own // Flags). No home helper. No compiler flag
added (rows compile with the default flags, as at HEAD).
- 0x00BEE5D0 `?resize@?$vector@PBVCTexture@@V?$allocator@PBVCTexture@@@std@@@std@@QAEXIABQBVCTexture@@@Z`, stlport/fable_containers.h
  with FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE (STLport's own body, out of line) + FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
  (_M_fill_insert called, as retail). RELOCATION_MATCH. 11 / 11 shared COMDATs IDENTICAL to caller
  CEnginePrimitiveManagerMeshBase::GetOverlaidTextures 0x00BEC950's.
- 0x009B70D0 `?resize@?$vector@PAVCInstantiatedDefInfo@CDefinitionManager@@...@QAEXIABQAVCInstantiatedDefInfo@CDefinitionManager@@@Z`,
  stlport/fable_containers.h under the caller's STLport opt-ins (FABLE_RETAIL_STLP_VECTOR_ORIGINAL_RESIZE_INSERT_CHAIN_PASS22 ...) and
  engine/CDefinitionManager.h's existing nested-record declaration opt-in FABLE_RETAIL_CDEFINITIONMANAGER_CINSTANTIATEDEFINFO_DECL (as
  landed row 0x009B4BD0). RELOCATION_MATCH. 7 / 7 shared COMDATs IDENTICAL to caller CDefinitionManager::LoadBinaryDefinitions
  0x009AFB90's (/Gr).
- 0x00BD9110 `??A?$map@KV?$CArray@VC3DVector@@@@U?$less@K@std@@V?$allocator@...@std@@QAEAAV?$CArray@VC3DVector@@@@ABK@Z`,
  stlport/fable_map.h (FABLE_RETAIL_STLP_MAP, the caller's opt-in) over engine/CArray.h / engine/C3DVector.h. RELOCATION_MATCH.
  48 / 48 shared COMDATs IDENTICAL to caller CEngineInternalPrimitiveAnimatedMesh::InitialiseBoneScalings 0x00BD2A90's.
- 0x00AD0A30 `??E?$_Rb_tree_iterator@KU?$_Const_traits@K@std@@@std@@QAEAAU01@XZ`, stlport/fable_map.h under the caller's STLport
  opt-ins (member-only explicit instantiation). MATCH. 2 / 2 shared COMDATs IDENTICAL to caller
  QuadricOptimiserInternals::COptimisedPrimitive::PerformSubContraction 0x00ACCBF0's (/Gr).
- 0x009E47E0 `?erase@?$list@VCMaintainedEvent@@V?$allocator@VCMaintainedEvent@@@std@@@std@@QAE?AU?$_List_iterator@...@Z`,
  stlport/fable_containers.h list under the caller's opt-ins (FABLE_RETAIL_STLP_LIST_ERASE_NOINLINE ...) over engine/CMaintainedEvent.h.
  RELOCATION_MATCH. 5 / 5 shared COMDATs IDENTICAL to caller CMouse::ProcessMaintainedEventsFromEvent 0x00A66FD0's.

**Callee pairs (HAND.tsv, LEAFEQ).** The old local models called stand-in callee spellings; the header bodies call the spellings the
callees' own selves already carry: InsertN -> vector::_M_fill_insert 0x00BEDEC0 / 0x009B4FF0, map::insert_unique (one-argument map) ->
_Rb_tree::insert_unique(hint, v) 0x00BD8DC0, ??0?$CArray@VC3DVector@@ -> ??0?$vector@VC3DVector@@...(const&) 0x006F0810 (both spellings
bind 0x006F0810 at HEAD). respell_batch's TABLE_CHANGES.tsv deletes the three stand-in callee spellings (their only binder is respelt)
and adds the real ones at 0x00BEDEC0 / 0x009B4FF0 / 0x00BD8DC0, whose split_unknown then moves to agree_std. The CArray<C3DVector> copy
ctor spelling keeps its other binders (0x00B21630, 0x00BD8B30), untouched.

**PK_DEBT.tsv.** 0x00BD9110's object emits the pick-any CArray<C3DVector> copy ctor `??0?$CArray@VC3DVector@@@@QAE@ABV0@@Z`
(retail 0x006F0810 is the out-of-line vector<C3DVector> copy ctor both spellings bind; the inline CArray ctor emits a 19-byte forwarder,
NEQ, as HEAD's own copy also was NEQ). It is listed as debt with emitter 0x00BD2A90 (the caller), whose copy is comdat_cmp IDENTICAL
(EXTRA_RULES 2026-11-24 debt, extended to respells by the 2026-12-15 ruling; precedent B_DEQUEAUX_2).

**Names.** None of the five self spellings is in a PDB name set (egor / fablewin / egod_carved, grep -F on the full mangled name: 0 each).
DESCRIPTIVE.tsv adds each with basis `one-source:caller-binding` (precedent 0x00593235, B_DEQUEAUX_2, B_STDFIND_1): the caller named
above binds the spelling (reloc_bindings) and STLport 4.6 names the member. ORACLE_EDITS.tsv respells three stand-in shaped catalog
names (0x00BEE5D0, 0x009B70D0 `_global::Resize_CRetailVector_<addr>`; 0x00AD0A30 `..CUnprovenValue_00ad0a30..`) to the std names.

**Old spellings (A rule 2657).** None of the five old self spellings has a binder or another definer at HEAD (bind.tsv, grep of rebuild/src).

**Headers.** None changed.

**Link items cleared (group 2 wrong binding).** Selves 0x00BEE5D0, 0x009B70D0, 0x00BD9110, 0x00AD0A30, 0x009E47E0;
plus callees 0x00BEDEC0, 0x009B4FF0, 0x00BD8DC0 (split_unknown -> agree_std through the table lines; in band, not on B_LIST, no source edit).

**Home changes.** Each row becomes the pick-any home of its instance; the callers' copies stay (pick-any, comdat_cmp IDENTICAL). No copy
retired, no caller edited.

**Rows touched that are in band, not on B_LIST / out of band.** Table lines only at 0x00BEDEC0 / 0x009B4FF0 / 0x00BD8DC0 (in band, not on
B_LIST, in no pause file); callers read, not edited.

**Moves.** EXPECTED_MOVES.tsv (8): the five selves split_unknown to agree_descriptive; 0x00BEDEC0, 0x009B4FF0, 0x00BD8DC0 split_unknown
to agree_std.

**Left.** 0 lines.

## Landing
- Queue subject: `land: vector<const CTexture*> / vector<CDefinitionManager::CInstantiatedDefInfo*>::resize, map<unsigned long,CArray<C3DVector> >::operator[], set<unsigned long>::const_iterator::operator++ and list<CMaintainedEvent>::erase move onto the shared stlport headers with their callers' spellings as pick-any homes, 5 rows, 8 tracker moves`
- Body: `Link-first group 2 (account B, B2): each row was a row-local stand-in model while its only caller spelt the STLport instance and resolved to its own pick-any copy. The rows now explicitly instantiate the shared stlport/fable_containers.h / fable_map.h members (MATCH / RELOCATION_MATCH), comdat_cmp IDENTICAL to every caller copy; five descriptive one-source:caller-binding names (in no PDB set), three catalog names respelt, and the stand-in callee spellings replaced by the callees' own (three callees move to agree_std). Built at c1ff877167.`
