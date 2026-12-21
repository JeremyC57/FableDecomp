# B_BONEVEC_1: the C3DMesh2 bone-list vector family (growth insert, uninitialized copy / fill, destroy) moves onto the shared STLport headers as vector<CCountedPointer<C3DBone2> >

Account B link-first kit (B2, group 2: wrong binding, split_unknown + stand-in). Built with `respell_batch.py prep / build --headers --hand` (hand row
edits; `logs/B_BONEVEC_1.tsv`, `logs/edits.patch`). Built at 4294e9d769. Gated at 4294e9d769: `KIT_B_BONEVEC_1_GATES_PASS` (`logs/land_check.log`).
**REVIEW** (respells a CUnprovenPointee stand-in binder: brief "Also try 0x00B96920 / 0x00A8DB30").

**Problem.** 0x00A8DB30 and 0x00A8D5C0 were row-local stand-ins (`DestroyRange_CountedPointer_00a8db30` / `UninitFillN_CPairCountedRef8_00a8d5c0`
over local Dinkumware-shaped models), and 0x00A8DDC0 / 0x00A8D580 spelt the STLport instances over `CCountedPointer<CUnprovenPointee_00a8ddc0>`.
C3DMesh2::InitialiseBones 0x00A8B990 (agree_pdb) binds 0x00A8DB30 as `std::__destroy_aux<CCountedPointer<C3DBone2>*>` and emits the whole
family as pick-any COMDATs of its own, so 0x00A8DB30 resolved to the caller's copy (group 2 split_unknown) and the rest of the family kept stand-in spellings.

**Type evidence (pointee C3DBone2, not guessed).** (1) 0x00A8B990 builds a local `vector<CCountedPointer<C3DBone2> >` bone list with push_back and
binds 0x00A8DB30 as `__destroy_aux<CCountedPointer<C3DBone2>*>` (reloc_bindings); (2) 0x00A8DDC0 calls that same 0x00A8DB30 and 0x00A8D580 / 0x00A8D5C0
(its only binder of the HEAD spellings), and retail links /OPT:NOICF, so one address is one element type; (3) Ego_d carries
`?size@?$vector@V?$CCountedPointer@VC3DBone2@@@@...` and `CArray<CCountedPointer<C3DBone2> >::push_back` (egod_carved_names.tsv). Every shared COMDAT
of each new self object is comdat_cmp IDENTICAL to the 0x00A8B990 object.

**Rows (4).** Self respells onto engine/CCountedPointer.h + stlport/fable_containers.h (FABLE_RETAIL_STLP_VECTOR), one explicit instantiation each (pick-any).
No row-local class model left; no helper, no header edit.
- 0x00A8DDC0 `?_M_insert_overflow@?$vector@V?$CCountedPointer@VC3DBone2@@@@V?$allocator@V?$CCountedPointer@VC3DBone2@@@@@std@@@std@@IAEXPAV?$CCountedPointer@VC3DBone2@@@@ABV3@ABU__false_type@2@I_N@Z`: RELOCATION_MATCH (keeps its HEAD `// Flags: /Gr`); 19 / 19 shared COMDATs IDENTICAL to 0x00A8B990.
- 0x00A8D580 `??$__uninitialized_copy@PAV?$CCountedPointer@VC3DBone2@@@@PAV1@@std@@YIPAV?$CCountedPointer@VC3DBone2@@@@PAV1@00ABU__false_type@0@@Z`: MATCH (keeps its HEAD `// Flags: /Gr`); 4 / 4 IDENTICAL.
- 0x00A8DB30 `??$__destroy_aux@PAV?$CCountedPointer@VC3DBone2@@@@@std@@YIXPAV?$CCountedPointer@VC3DBone2@@@@0ABU__false_type@0@@Z`: RELOCATION_MATCH with the header's existing FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL (no per-row flag); 3 / 3 IDENTICAL.
- 0x00A8D5C0 `??$__uninitialized_fill_n@PAV?$CCountedPointer@VC3DBone2@@@@IV1@@std@@YIPAV?$CCountedPointer@VC3DBone2@@@@PAV1@IABV1@ABU__false_type@0@@Z`: MATCH with the existing FABLE_RETAIL_GROUP_REMAP_PASS29 fastcall uninitialized_fill_n (no per-row flag); 3 / 3 IDENTICAL.
- HAND.tsv: 3 callee pairs (0x00A8DDC0's CUnprovenPointee callee spellings -> C3DBone2 at 0x00A8D580 / 0x00A8D5C0 / 0x00A8DB30).

**Kit scope (rule: carry every binder of the HEAD spelling).** The CUnprovenPointee_00a8ddc0 spellings of 0x00A8D580 / 0x00A8D5C0 / 0x00A8DB30 have one binder,
0x00A8DDC0 (in this kit). The 0x00A8DDC0 HEAD spelling has no binder (bind.tsv). 0x00A8B990 already spells C3DBone2: not edited.

**Names.** No self spelling is in a PDB name set (grep -F on the full mangled name in egor / fablewin / egod_carved: 0 each). DESCRIPTIVE.tsv adds all four with basis
`one-source:caller-binding`. ORACLE_EDITS.tsv respells three catalog names: `_global::DestroyRange_CountedPointer_00a8db30` -> `std::__destroy_aux`,
`_global::UninitFillN_CPairCountedRef8_00a8d5c0` -> `std::__uninitialized_fill_n`, and the CUnprovenPointee_00a8ddc0 `std::__uninitialized_copy<...>` -> C3DBone2.

**Headers.** None changed.

**Link items cleared.** 0x00A8DB30, 0x00A8D5C0 (group 2 wrong binding); 0x00A8DDC0, 0x00A8D580 (stand-in pointee).

**Home changes.** Each row becomes the pick-any home of its instance; the caller copies stay (IDENTICAL). No copy retired.

**Rows touched that are in band, not on B_LIST / out of band.** 0x00A8DDC0 and 0x00A8D580 are standin rows (not split_unknown), carried as the binder / callee of the family. Nothing out of band.

**Moves.** EXPECTED_MOVES.tsv: 0x00A8DDC0, 0x00A8D580 standin -> agree_descriptive; 0x00A8DB30, 0x00A8D5C0 split_unknown -> agree_descriptive.

**Left.** 0 lines.

## Landing
- Queue subject: `land: the C3DMesh2 bone-list vector family (0x00A8DDC0, 0x00A8D580, 0x00A8D5C0, 0x00A8DB30) moves onto the shared STLport headers as vector<CCountedPointer<C3DBone2> >, 4 rows, 4 tracker moves`
- Body: `Link-first group 2 (account B, B2): InitialiseBones 0x00A8B990 binds the bone-list destroy as __destroy_aux<CCountedPointer<C3DBone2>*> while the rows were stand-ins or CUnprovenPointee spellings. The four rows now explicitly instantiate the shared header templates (MATCH / RELOCATION_MATCH, leafeq with 3 hand callee pairs), comdat_cmp IDENTICAL to the 0x00A8B990 copies; no header, no new flag; descriptive one-source:caller-binding names, three catalog names respelt. Built at 4294e9d769.`
