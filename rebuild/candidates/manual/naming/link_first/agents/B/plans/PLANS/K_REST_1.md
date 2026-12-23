# K_REST_1 engine range leftovers and their two callers: READY, 5 rows; graded and tested 2026-12-23 (SR29)

Three names of the engine range. No header edit. Rows are B's by claim.

- **00a6b000** = `std::fill<CIVCountedPointer<CManagedTextureData>*>`: its caller 00a6bcd0 (vector of managed texture data) binds this name today; the row had CLocalDetailPlacementGrid as element.
- **00a82ac0** = `std::__copy_ptrs<const list<C2DLineF>*, list<C2DLineF>*>`: `__false_type` is a struct (it was a class: V instead of U in the name).
- **00f37d30** = `std::__copy_backward_ptrs<CResourceEntry*, CResourceEntry*>`: two parameters, as STLport 4.6 has it and as the caller 00f381f0 binds it. The row keeps its own small `std` with a force-inlined __copy_backward, as at HEAD: with the shared header VC7.1 calls that helper instead of expanding it (25 bytes against 62).

Two callers are in the kit because their used copies of the new names differ at HEAD:
- **00a83d70** `vector<list<C2DLineF> >::operator=`: at HEAD its stand-ins copied and cleared the list pointers. Now on stlport/fable_containers.h with the landed opt-ins, the three helpers 00a82730 00a827d0 00a82ac0 only declared; no used copy is left.
- **00f381f0** `vector<CResourceEntry>::_M_fill_insert`: the text of plan K3_7 (memberwise _Construct) with __copy_backward force-inlined. Its used copies of 00f37cc0 00f37ad0 00f37d30 are EQUAL.
  ORDER: K3_7 is merged into B7's kit kfl with an older text of this row. SR30 has the new text in src3/SCRIPTHEAPS/src/00f381f0.cpp. Until kfl has it: if kfl lands after this kit, it must not put the older text back.

No implicit member function has a row here.
Copies: 00a6a670 and 00a6bcd0 hold 00a6b000, EQUAL.
Closes by OPEN.tsv: 00a6b000 00a82ac0 00f37d30. (00abeb40 and 00ada7e0 with their callers 00abcc20 00ac4150 00adb960 are in K3_5.)

Rows (5):

- 00a6b000 `<plans>/src4/K_REST_1/00a6b000.cpp`: MATCH; test PASS; new self ??$fill@PAV?$CIVCountedPointer@VCManagedTextureData@@@@V1@@std@@YIXPAV?$CIVCountedPointer@VCManagedTextureData@@@@0ABV1@@Z
- 00a82ac0 `<plans>/src4/K_REST_1/00a82ac0.cpp`: RELOCATION_MATCH; test PASS; new self ??$__copy_ptrs@PBV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@PAV12@@std@@YIPAV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@0@PBV10@0PAV10@ABU__false_type@0@@Z
- 00f37d30 `<plans>/src4/K_REST_1/00f37d30.cpp`: MATCH; test PASS; new self ??$__copy_backward_ptrs@PAUCResourceEntry@CGPUScratchBufferTextureManager@@PAU12@@std@@YIPAUCResourceEntry@CGPUScratchBufferTextureManager@@PAU12@00ABU__false_type@0@@Z
- 00a83d70 `<plans>/src4/K_REST_1/00a83d70.cpp`: RELOCATION_MATCH; test PASS; self stays
- 00f381f0 `<plans>/src4/K_REST_1/00f381f0.cpp`: RELOCATION_MATCH; test PASS; self stays

Names that become equal to the original (3): 00a6b000 00a82ac0 00f37d30.

Lines table: `<plans>/K_REST_1_lines.tsv` (5 self, 5 source, 5 test, 3 move, 1 stays_open). lmpre.sh: 0 new models, OK. closes.py: no name that is right today becomes split.
