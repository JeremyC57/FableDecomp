# B_FILLINSERT_1: vector<CCountedPointer<C3DGroup2> >::_M_fill_insert and its __uninitialized_copy move onto the shared STLport header; resize binder ported

Account B link-first kit (B2, group 2: wrong binding, split_unknown). Built with `respell_batch.py prep / build --headers` (hand row
edits; `logs/B_FILLINSERT_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`). Built at ad98352e96. Gated at ad98352e96: `KIT_B_FILLINSERT_1_GATES_PASS` (`logs/land_check.log`).

**Problem.** 0x00A97F70 (vector::_M_fill_insert for N3DPrimitive::CDeviceIndependent::Groups' element CCountedPointer<C3DGroup2>) was a
row-local `N00a97f70` model: it defined `?_M_fill_insert@?$vector@UElement@N00a97f70@@...` and called its five callees through local
spellings (`N00a97f70::__uninitialized_copy`, `__uninitialized_fill_n`, `fill`, `__copy_backward`, `vector<Element>::_M_insert_overflow`).
Its two callers disagreed: 0x00A90D60 RemapBoneIndices binds the protected `...IAEX...` spelling (and emits it pick-any), while binder
0x00A985A0 vector::resize, a row-local `namespace std` vector model, bound a public `...QAEX...` spelling nobody defines. So the address
stayed split, and so did the four callees whose only other binder was the local spelling. 0x00A95820 (__uninitialized_copy for the same
element) defined a global stand-in `?Uninit_copy@@YIPAUElem@@PAU1@00UTag@@@Z` (shared by several other rows) while its callers bind the
STLport spelling.

**Rows (3).**
- 0x00A97F70 self respell `?_M_fill_insert@?$vector@V?$CCountedPointer@VC3DGroup2@@@@V?$allocator@V?$CCountedPointer@VC3DGroup2@@@@@std@@@std@@IAEXPAV?$CCountedPointer@VC3DGroup2@@@@IABV3@@Z`:
  engine/CCountedPointer.h + stlport/fable_containers.h under 0x00A90D60's STLport opt-ins (FABLE_RETAIL_GROUP_REMAP_PASS29 gives
  `_M_fill_insert` the protected access Ego_r / FableWin give it and the __fastcall uninitialized helpers; the existing fastcall fill /
  copy_backward / destroy_aux opt-ins), one explicit instantiation. RELOCATION_MATCH (as at HEAD). Its 30 pick-any COMDATs shared with
  0x00A90D60 are all comdat_cmp IDENTICAL. leafeq with five HAND.tsv callee pairs (each old local spelling -> the spelling the callee row
  already defines or its other binder binds: 0x00A95820, 0x00A95890, 0x00A95B00, 0x00A95E10, 0x00A97CE0).
- 0x00A985A0 binder port (vector<CCountedPointer<C3DGroup2> >::resize; in band, not on B_LIST, in no pause file): its local
  `namespace std` vector / _Vector_base / allocator model is gone; stlport/fable_containers.h under the same opt-ins plus the existing
  FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY (retail calls _M_fill_insert out of line). It now binds the IAEX spelling = 0x00A97F70.
  RELOCATION_MATCH before and after; leafeq (only the _M_fill_insert relocation changes). It now emits __copy and __destroy_aux as
  pick-any COMDATs from the header bodies: 20 / 20 shared COMDATs IDENTICAL to 0x00A90D60's, 14 / 14 to 0x00A97F70's. No row-local
  class model left. Its own spelling (?resize@...QAEXIABV...) is unchanged (not respelt).
- 0x00A95820 self respell `??$__uninitialized_copy@PAV?$CCountedPointer@VC3DGroup2@@@@PAV1@@std@@YIPAV?$CCountedPointer@VC3DGroup2@@@@PAV1@00ABU__false_type@0@@Z`
  (B_LIST group 1 row, in no pause file; carried because 0x00A97F70's callee pair needs its spelling): explicit instantiation on the same
  headers (UNINIT_COPY_FALSE_FASTCALL_PASS26: the __fastcall form). MATCH. 4 / 4 shared COMDATs IDENTICAL to 0x00A97F70 and 0x00A90D60.
  Its old spelling `?Uninit_copy@@YIPAUElem@@PAU1@00UTag@@@Z` has no binder; other rows still define it (definers reduced by one;
  RESIDUAL_OK line from the build).

**Names.** Neither new self spelling is in a PDB name set (egor / fablewin / egod_carved, grep -F on the full mangled name: 0 each).
DESCRIPTIVE.tsv adds both with basis `one-source:caller-binding` (STLport 4.6 stl/_vector.c / _uninitialized.h; callers named). Old self
spellings: no binder outside the kit (A rule 2657; the local N00a97f70 callee spellings had only this self as binder).

**Headers.** None changed. **Flags.** None changed.

**Link items cleared.** Group 2 wrong binding: 0x00A97F70 (split_unknown), and through the callee pairs 0x00A95890, 0x00A95E10, 0x00A97CE0
(split_unknown, their only other binder was the self's local spelling; rows not edited) and 0x00A95B00 (split_fixable; on B3a's list,
row NOT edited: its only stand-in binder was this self's local `fill`). Group 1 collision: 0x00A95820 (self now on its own STLport
spelling; the shared stand-in `?Uninit_copy@@...` loses one definer).

**Home changes.** 0x00A97F70 and 0x00A95820 become the pick-any homes of their instances (callers' copies stay, IDENTICAL). No copy
retired, no strong home added.

**Rows touched that are in band, not on B_LIST.** 0x00A985A0 (binder port; reason above). Out of band: none.

**Moves.** EXPECTED_MOVES.tsv (6): 0x00A97F70, 0x00A95820 split_unknown -> agree_descriptive; 0x00A95890, 0x00A95E10, 0x00A97CE0
split_unknown -> agree_std; 0x00A95B00 split_fixable -> agree_pdb.

**Left.** 0 lines.

## Landing
- Queue subject: `land: vector<CCountedPointer<C3DGroup2> >::_M_fill_insert 0x00A97F70 and __uninitialized_copy 0x00A95820 move onto the shared STLport header; resize 0x00A985A0 binder ported off its local std model, 3 rows, 6 tracker moves`
- Body: `Link-first group 2 (account B, B2): 0x00A97F70 was a row-local N00a97f70 model calling its five callees through local spellings, and binder 0x00A985A0 bound a public _M_fill_insert spelling nobody defines. The self now explicitly instantiates the shared header under its other caller's opt-ins (RELOCATION_MATCH, leafeq with five callee pairs, 30/30 shared COMDATs IDENTICAL); 0x00A985A0 drops its local std model for fable_containers.h (RELOCATION_MATCH, leafeq) and binds the protected spelling; 0x00A95820 leaves the shared Uninit_copy stand-in for its STLport spelling (MATCH). No header, no flag; two descriptive one-source:caller-binding names. Built at ad98352e96.`
