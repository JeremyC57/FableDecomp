# B_CPTRHELP_1: five counted-pointer STLport helpers move onto the shared headers with their callers' spellings; CEnginePrimitiveSimulationInfo::Clear is ported off its row-local model

Account B link-first kit (B2, group 2: wrong binding, split_unknown). Built with `respell_batch.py prep / build --headers` (hand row
edits; `logs/B_CPTRHELP_1.tsv`, `logs/edits.patch`). Built at 4294e9d769. Gated at 4294e9d769: `KIT_B_CPTRHELP_1_GATES_PASS` (`logs/land_check.log`).
**REVIEW** (header edit, add-only; binder port of a row-local class model).

**Problem.** Each self was a row-local stand-in (`UninitFillN_CPairCountedRef8_<addr>`, `Move_CountedPointer_<addr>`, `DestroyRange_CountedPointer_<addr>`
over local Dinkumware-shaped models) while its callers spell the STLport instance and emit it as a pick-any COMDAT of their own: the callers resolved to
their own copies (group 2 split_unknown) and the rows were dead. 0x00B83580 and 0x00B82EC0 also kept a second binder spelling:
CEnginePrimitiveSimulationInfo::Clear 0x00B81E20 (agree_pdb) called them as `DestroyRange_00b83580` / `Move_00b82ec0` over a local
CSimulationPointer model (A log 2657 rule 2: both spellings are the one function at each address; the kit carries the binder's respell).

**Rows (6).** Self respells onto engine/CCountedPointer.h + stlport/fable_containers.h (FABLE_RETAIL_STLP_VECTOR), one explicit instantiation each (pick-any),
`__fastcall` through the headers' existing opt-ins (no per-row flag):
- 0x00AB1070 `??$__uninitialized_fill_n@PAV?$CCountedPointer@VC3DAnimFileSequenceChunk@@@@IV1@@std@@YIPAV?$CCountedPointer@VC3DAnimFileSequenceChunk@@@@PAV1@IABV1@ABU__false_type@0@@Z`: MATCH (FABLE_RETAIL_GROUP_REMAP_PASS29); 4 / 4 shared COMDATs IDENTICAL to caller _M_insert_overflow 0x00AB33E0.
- 0x00B82860 `??$__uninitialized_fill_n@PAV?$CCountedPointer@VCEngineSimulationBase@@@@IV1@@std@@YIPAV?$CCountedPointer@VCEngineSimulationBase@@@@PAV1@IABV1@ABU__false_type@0@@Z`: MATCH (FABLE_RETAIL_GROUP_REMAP_PASS29); 4 / 4 IDENTICAL to caller _M_insert_overflow 0x00B83C30.
- 0x00B83580 `??$__destroy_aux@PAV?$CCountedPointer@VCEngineSimulationBase@@@@@std@@YIXPAV?$CCountedPointer@VCEngineSimulationBase@@@@0ABU__false_type@0@@Z`: RELOCATION_MATCH (FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL); 4 / 4 IDENTICAL to 0x00B83C30 and ~vector 0x00B83DF0 (resize 0x00B840C0 emits no copy).
- 0x00A96430 `??$__copy@PAV?$CCountedPointer@VC3DClothPrimitive@@@@PAV1@H@std@@YIPAV?$CCountedPointer@VC3DClothPrimitive@@@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z`: RELOCATION_MATCH; 4 / 4 IDENTICAL to C3DPrimitive2::LoadBinary 0x00A92900 (resize 0x00A98540 emits no copy).
- 0x00B82EC0 `??$__copy@PAV?$CCountedPointer@VCEngineSimulationBase@@@@PAV1@H@std@@YIPAV?$CCountedPointer@VCEngineSimulationBase@@@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z`: RELOCATION_MATCH; caller resize 0x00B840C0 (emits no copy); 4 / 4 IDENTICAL to the ported 0x00B81E20.
- Binder port 0x00B81E20 `?Clear@CEnginePrimitiveSimulationInfo@@QAEXXZ` (agree_pdb, stays): the local model is replaced by
  engine/CEnginePrimitiveSimulationInfo.h (`Simulations` CArray<CCountedPointer<CEngineSimulationBase> > +0x08, Ego_r.pdb) and the body is
  `Simulations.clear();` (STLport erase(begin(), end()); retail has no empty-range test, as the old comment notes). RELOCATION_MATCH with the
  existing FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL; every shared COMDAT IDENTICAL to 0x00B840C0 (5), 0x00B83C30 (6), 0x00B83DF0 (4) and the two selves.

**Header (add-only).** engine/CEnginePrimitiveSimulationInfo.h gains the member declaration `void Clear();  // 0x00B81E20` (Ego_r / FableWin PDB name,
non-virtual: no layout or vtable change). Includers: engine/CEngineSimulationManager.h only; gate 4b runs on them.

**Names.** No self spelling is in a PDB name set (grep -F on the full mangled name in egor / fablewin / egod_carved: 0 each). DESCRIPTIVE.tsv adds the five
self spellings with basis `one-source:caller-binding`. ORACLE_EDITS.tsv respells the five stand-in catalog names to `std::__uninitialized_fill_n` /
`std::__copy` / `std::__destroy_aux` (precedents B_STDAUX_1, B_STDHELP_1). Old self spellings: no binder, no other definer. 0x00B81E20 keeps its PDB name.

**Not taken.** 0x00B833F0 (__destroy_aux<CCountedPointer<CParticleSimulation>*>): its HEAD spelling (global `__false_type`) is bound by 0x00B83D30, which
would have to come along. 0x00AF0D80: bound under two pointee spellings (CParticleSystem by 0x00AF0EF0 / 0x00AF10E0, CGuiVarTransferBase by 0x00AF0FA0):
one is wrong; not resolved here.

**Link items cleared (group 2 wrong binding).** 0x00AB1070, 0x00A96430, 0x00B82860, 0x00B83580, 0x00B82EC0.

**Home changes.** Each self becomes the pick-any home of its instance; the callers' copies stay (IDENTICAL). No copy retired.

**Rows touched that are in band, not on B_LIST / out of band.** 0x00B81E20 (agree_pdb binder, in band). Nothing out of band.

**Moves.** EXPECTED_MOVES.tsv: the five selves split_unknown -> agree_descriptive. 0x00B81E20 stays agree_pdb.

**Left.** 0 lines.

## Landing
- Queue subject: `land: five counted-pointer STLport helpers (0x00AB1070, 0x00A96430, 0x00B82860, 0x00B83580, 0x00B82EC0) move onto the shared headers with their callers' spellings and CEnginePrimitiveSimulationInfo::Clear 0x00B81E20 drops its row-local model, 6 rows, 5 tracker moves`
- Body: `Link-first group 2 (account B, B2): each helper was a stand-in while its callers spelt the STLport instance and resolved to their own pick-any copies. The rows now explicitly instantiate the shared header templates (MATCH / RELOCATION_MATCH, leafeq), comdat_cmp IDENTICAL to the callers' copies, with the headers' existing fastcall opt-ins; Clear is ported onto engine/CEnginePrimitiveSimulationInfo.h (add-only Clear declaration) so it binds the same spellings. Descriptive one-source:caller-binding names, five catalog stand-in names respelt. Built at 4294e9d769.`
