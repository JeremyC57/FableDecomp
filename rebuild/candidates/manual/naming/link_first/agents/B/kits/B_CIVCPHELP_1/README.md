# B_CIVCPHELP_1: four CIVCountedPointer STLport helpers move onto the shared headers with their callers' spellings; vector<CIVCountedPointer<CManagedTextureData> >::_M_fill_insert is ported off its row-local models

Account B link-first kit (B2, group 2: wrong binding, split_unknown). Built with `respell_batch.py prep / build --headers` (hand row
edits; `logs/B_CIVCPHELP_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`). Built at 4294e9d769. Gated at 4133d56178: `KIT_B_CIVCPHELP_1_GATES_PASS` (`logs/land_check.log`).
**REVIEW** (binder port of row-local class / std models onto the shared headers; no header edit).

**Problem.** Each self was a row-local stand-in (`UninitFillN_CIVCountedPointer_00a6b340`, `Destroy_00a6b700`, `UninitCopy_00a957c0`, and a
`__copy_backward` over a local CIVCountedPointer<CLocalDetailPlacementGrid> model) while its callers spell the STLport instance over
CIVCountedPointer<CManagedTextureData> / CIVCountedPointer<N3DPrimitive::CTriangleList> and emit it as a pick-any COMDAT of their own (or
leave it undefined): the callers resolved to their own copies (group 2 split_unknown) and the rows were dead.

**Rows (5).** Self respells onto engine/CIVCountedPointer.h + engine/CIVCountedPointeeBase.h (FABLE_RETAIL_DEF_CLASS_BASE, FABLE_RETAIL_CIVCOUNTEDPOINTER)
+ stlport/fable_containers.h, one explicit instantiation each (pick-any), `__fastcall` through the headers' existing opt-ins (no per-row flag; the form of
the landed sibling 0x00A6AFD0 __uninitialized_copy<CIVCountedPointer<CManagedTextureData>*>):
- 0x00A6B340 `??$uninitialized_fill_n@PAV?$CIVCountedPointer@VCManagedTextureData@@@@IV1@@std@@YIPAV?$CIVCountedPointer@VCManagedTextureData@@@@PAV1@IABV1@@Z`: MATCH
  (FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_NOINLINE); 7 / 7 shared COMDATs IDENTICAL to caller _M_fill_insert 0x00A6BCD0 at HEAD, and to the ported row.
- 0x00A6B0E0 `??$__copy_backward@PAV?$CIVCountedPointer@VCManagedTextureData@@@@PAV1@H@std@@YIPAV?$CIVCountedPointer@VCManagedTextureData@@@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z`:
  MATCH (FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD + _PASS22_COPY_BACKWARD_FASTCALL, FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN). The old comment's
  CLocalDetailPlacementGrid pointee was the propagated catalog label's guess; the only caller 0x00A6BCD0 binds the CManagedTextureData instance.
- 0x00A957C0 `??$__uninitialized_copy@PAV?$CIVCountedPointer@VCTriangleList@N3DPrimitive@@@@PAV1@@std@@YIPAV?$CIVCountedPointer@VCTriangleList@N3DPrimitive@@@@PAV1@00ABU__false_type@0@@Z`:
  MATCH (FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26); 5 / 5 shared COMDATs IDENTICAL to caller _M_insert_overflow 0x00A97BE0 (HEAD).
- 0x00A6B700 `??$__destroy_aux@PAV?$CIVCountedPointer@VCManagedTextureData@@@@@std@@YIXPAV?$CIVCountedPointer@VCManagedTextureData@@@@0ABU__false_type@0@@Z`: MATCH
  (FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL). Callers 0x00A6BA60 / 0x00A6BE40 / 0x00A6C020 reference this spelling and emit no copy; 3 / 3 shared COMDATs IDENTICAL to
  ~CPreallocTexturePool 0x00A6BFC0. **No tracker move:** 0x00A6BFC0 still binds the address as `...ABV__false_type@0@@Z` (class key from its row-local std model,
  a different spelling it defines itself); porting that class model (CPreallocTexturePool / CResourceList vtable row) is out of this kit's scope. The respell still
  gives the three callers' references their home.
- Copy row (binder port) 0x00A6BCD0 `?_M_fill_insert@?$vector@V?$CIVCountedPointer@VCManagedTextureData@@@@...@QAEXPAV?$CIVCountedPointer@VCManagedTextureData@@@@IABV3@@Z`
  (spelling unchanged): its row-local CIVCountedPointer / std::vector / helper models are replaced by the shared headers (FABLE_RETAIL_STLP_VECTOR, _M_insert_overflow
  declaration only, and the NF68 out-of-line fastcall helper opt-ins of 0x00AD85D0: COPY_BACKWARD_NOINLINE, FILL_NOINLINE, UNINITIALIZED_FILL_N_NOINLINE,
  FABLE_STLP_OUTOFLINE_UNINIT_COPY). Why: at HEAD its pick-any `__copy_backward` and `operator=` copies differ from retail 0x00A6B0E0 (register allocation of the local
  operator=), so the self's MATCH copy and the binder's would be two different pick-any definitions of one symbol. Ported: RELOCATION_MATCH (leafeq), and every shared
  COMDAT comdat_cmp IDENTICAL to 0x00A6AFD0 (4), 0x00A6BA60 (5), 0x00A6BE40 (4), 0x00A6C020 (2) and the selves 0x00A6B0E0 (5) / 0x00A6B340 (7). No new row-local model.

**Names.** No self spelling is in a PDB name set (grep -F on the full mangled name in egor / fablewin / egod_carved: 0 each). DESCRIPTIVE.tsv adds the four
self spellings with basis `one-source:caller-binding` (element types: Ego_r.pdb vector / CArray<CIVCountedPointer<CManagedTextureData> > reserve / resize /
DeallocateMemory; FableWin.pdb CArray<CIVCountedPointer<N3DPrimitive::CTriangleList> >). ORACLE_EDITS.tsv respells the three stand-in catalog names
(0x00A6B340, 0x00A957C0, 0x00A6B700). Old self spellings: no binder, no other definer. 0x00A6BCD0 keeps its spelling.

**Link items cleared (group 2 wrong binding).** 0x00A6B340, 0x00A6B0E0, 0x00A957C0. 0x00A6B700 renamed (its three caller references now resolve to it), still split
through 0x00A6BFC0's own spelling.

**Home changes.** Each self becomes the pick-any home of its instance; the callers' copies stay (IDENTICAL). No copy retired.

**Rows touched that are in band, not on B_LIST / out of band.** 0x00A6BCD0 (copy row, in band, not on B_LIST). Nothing out of band. 0x00A6B000 (fill, the same
TU's split_fixable row, B3's scope) is not touched; the ported 0x00A6BCD0 still binds it under the same spelling.

**Moves.** EXPECTED_MOVES.tsv: 0x00A6B340, 0x00A6B0E0, 0x00A957C0 split_unknown -> agree_descriptive.

**Left.** 0 lines.

## Landing
- Queue subject: `land: four CIVCountedPointer STLport helpers (0x00A6B340, 0x00A6B0E0, 0x00A957C0, 0x00A6B700) move onto the shared headers with their callers' spellings and vector<CIVCountedPointer<CManagedTextureData> >::_M_fill_insert 0x00A6BCD0 drops its row-local models, 5 rows, 3 tracker moves`
- Body: `Link-first group 2 (account B, B2): each helper was a stand-in while its callers spelt the STLport instance and resolved to their own pick-any copies. The rows now explicitly instantiate the shared header templates (MATCH, leafeq) with the headers' existing fastcall opt-ins, comdat_cmp IDENTICAL to the callers' copies; _M_fill_insert is ported onto stlport/fable_containers.h + engine/CIVCountedPointer.h (RELOCATION_MATCH) so its copies match the new homes. Descriptive one-source:caller-binding names, three catalog stand-in names respelt. Built at 4294e9d769.`
