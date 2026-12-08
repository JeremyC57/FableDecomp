# shape (NFB11) -- account B's acctB_b12b11 lines: AddNewShape with its binders, and `anonymous namespace'::LEGACY_SHAPE_TYPE

Rows: 0x00762580 AddNewShape, its in-TU binders 0x00762D80 EditUpdateDelete / 0x00762F50 EditUpdateSplit / 0x00762FD0
EditUpdateSnapPointToPos, and the static-init row 0x0121EE70. None is in UNMATCHED_ROWS; no B row edited. FABLE_ROOT wt_BEH69 (read-only);
orig/ equals HEAD (land_check stale stage, 10 files).

| address | self (unchanged) | change |
|---|---|---|
| 0x00762580 | ?AddNewShape@CTCShapeManager@@QAEXV?$CCountedPointer@VCShape@NShape@@@@@Z (Ego_r 0x00773620 + FableWin 0x025D7FD0) | local CShapePointer / CShapeVector model -> engine/CTCShapeManager.h + shared STLport vector |
| 0x00762D80 | ?EditUpdateDelete@CTCShapeManager@@QAEXXZ | binder: calls AddNewShape / GetInstantiationFromEnum / STLport erase by PDB / STLport spellings |
| 0x00762F50 | ?EditUpdateSplit@CTCShapeManager@@QAEXXZ | same |
| 0x00762FD0 | ?EditUpdateSnapPointToPos@CTCShapeManager@@QAEXABVC3DVector@@@Z | same |
| 0x0121EE70 | _$E1 | defines `anonymous namespace'::LEGACY_SHAPE_TYPE (0x013BAD94) from CLOSED_STRING_NAME (0x013BAD8C) |

Names: LEGACY_SHAPE_TYPE / CLOSED_STRING_NAME from the dynamic-initializer / atexit names in Ego_r (0x01011830, 0x0101C8C0) and FableWin
(0x03FF3FC0, 0x0400FAE0). EShape enumerators SHAPE_CLOSED = 0 / SHAPE_LINE = 1 from Ego_r TPI 0x299E2.

## leaf_given before / after (self_symbols status unchanged: RELOCATION_MATCH)
- 00762580: `// Leaf: AddNewShape` -> `// Leaf: ?AddNewShape@CTCShapeManager@@QAEXV?$CCountedPointer@VCShape@NShape@@@@@Z`
- 00762d80: `// Leaf: EditUpdateDelete` -> `// Leaf: ?EditUpdateDelete@CTCShapeManager@@QAEXXZ`
- 00762f50: `// Leaf: EditUpdateSplit` -> `// Leaf: ?EditUpdateSplit@CTCShapeManager@@QAEXXZ`
- 00762fd0: `// Leaf: EditUpdateSnapPointToPos` -> `// Leaf: ?EditUpdateSnapPointToPos@CTCShapeManager@@QAEXABVC3DVector@@@Z`
- 0121ee70: `// Leaf: _$E1` unchanged; manifest label g_CStatic_0099ec30_013bad94 -> LEGACY_SHAPE_TYPE (relabel.tsv).
  data_vas 0x013BAD94: `?g_CStatic_0099ec30_013bad94@@3UCStatic_0099ec30@@A` -> `?LEGACY_SHAPE_TYPE@?A0x<hash>@@3VCCharString@@A`.

## Header opt-ins (HEADERS/, add-only; hdrcheck2 default=same for all three files, evidence/HDRCHECK2.txt)
- stlport/fable_containers.h: FABLE_RETAIL_STLP_VECTOR_INSERT_NOINLINE -- `__declspec(noinline)` on the in-class insert(iterator,const T&)
  body. Retail 0x00762580 keeps the shape pointer / this in registers across the out-of-line insert and _M_insert_overflow calls; measured
  69 instructions with both declaration-only, 67 with overflow visible only, 62 (= retail) with both bodies visible but out of line.
- engine/CTCShapeManager.h: FABLE_RETAIL_CTCSHAPEMANAGER_EDITUPDATE -- declarations EditUpdateDelete / EditUpdateSplit /
  EditUpdateSnapPointToPos / EditUpdateDisplacement(const C3DVector&) / InitialiseFrom(CTCShapeManager&) (PDB members). Size asserts unchanged.
- engine/NShape_CClosedShapeBase.h: FABLE_RETAIL_NSHAPE_CSHAPE_EDITUPDATES -- declarations UpdateDeletePoint / UpdateSplit /
  UpdateDisplacePoints(const C3DVector&). B's opt-ins untouched.

## Table lines (reloc_bindings)
TABLE_CHANGES.tsv (run witnesses):
- delete `?_M_insert_overflow@CShapeVector@@...` 007656d0 and `?insert@CShapeVector@@...` 007658b0 (witness 00762580: now the STLport selves, pk EQ)
- delete `??0CStatic_0099ec30@@QAE@K@Z` 0099ec30 and `?g_CStatic_0099ec30_013bad94@@3UCStatic_0099ec30@@A` 013bad94 (witness 0121ee70)
- add STLport `?erase@?$vector@V?$CCountedPointer@VCShape@NShape@@@@...` 00764d10 (witness 00762d80; also used by f50 / fd0)
- add `?CLOSED_STRING_NAME@?A0x0168d899@@3VCCharString@@A` 013bad8c and `?LEGACY_SHAPE_TYPE@?A0x0168d899@@3VCCharString@@A` 013bad94
  (witness 0121ee70). The ?A0x hash hashes the build path: lane non-strict 0168d899, strict f16f69bb; the landing recheck records its own.
- kept: `??0CCharString@@QAE@ABV0@@Z 0099ec30` is already in the table (not re-added); `?UpdateDeletePoint@CShape@NShape@@QAE_NXZ 00762010`
  and `?UpdateSplit@CShape@NShape@@QAE_NXZ 007622c0` stay.
HAND_TABLE_CHANGES.tsv: four `rewitness 00762d80 -> 00762e10` lines (AddNewShape UCShapePointer 00762580, ??0CPointVector 006f0810,
CreateShape 007624e0, erase@CShapeVector 00764d10). 0x00762D80 no longer uses them, but the unported 0x00762E10 EditUpdateDisplacement
and 0x00762AB0 InitialiseFrom still do (HELD.tsv H-NFB11-1, DEBT D-NFB11-1): they are deleted when those two are ported.

## Gates
- grades: runwork non-strict + strict RELOCATION_MATCH PASS x5; after-landing sandbox (evidence/GRADE_after_{ns,st}.txt) the same.
  WARN on 0x0121EE70: `_$E2 -> 01229aa0` RELOC_CONFLICT / RELOC_NAME (the atexit thunk label
  `_global::AtexitDtor_CCharString_at_013bad94_01229aa0`, same as HEAD; thunk name left as is).
- pk_all: 00762580 9 EQ, 00762d80 / f50 / fd0 3 EQ each, 0121ee70 1 EQ; no NEQ (evidence/pk_new_*.tsv).
- relsym: 4 lines, all the two TABLE_CHANGES adds (STLport erase x3 objects, CLOSED_STRING_NAME).
- ppcheck 10 same; vtgate2 / vtmi OK new + HEAD; purity genuine/genuine x5; tests PASS x5 (tests/).
- land_check pre: stops only at the NFB11 claim; lcrest (REL=nf374) PASS. nf374 is released: its reason is the stand-in class in binder
  0x00762D80, which this run ports.
- tracker (EXPECTED_MOVES.tsv): 007656d0 / 007658b0 split_unknown -> agree_std, 013bad94 split_unknown -> agree_unverified.
