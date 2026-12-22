# HEAP_DUMMY: the heap helpers of CPhysicsMesh::DummyObjects (pair<CCharString,C3DDummyObject>)
Nothing was compiled. 6 rows edited, one home (00A6FB40); no binder outside the unit.
Element `U?$pair@VCCharString@@VC3DDummyObject@@@std@@` (56 bytes), order `CCompareString<C3DDummyObject>`, distance `int`. Sources: the member type in engine/CPhysicsMesh.h (Ego_r.pdb), and the landed 00A730E0 and 00A73600 which already bind `__partial_sort` / `__introsort_loop` in this spelling. The helper names are STLport 4.6's (shared header).
| row | becomes | retail callers |
|---|---|---|
| 00A6F1D0 | std::__push_heap | 00A6FB40 |
| 00A6FB40 | std::__adjust_heap (home) | 00A70280, 00A706B0, 00A71A40 |
| 00A70280 | std::__pop_heap | 00A72380 |
| 00A706B0 | std::__make_heap | 00A72380 |
| 00A71A40 | std::sort_heap | 00A72380 |
| 00A72380 | std::__partial_sort | 00A730E0 (right at HEAD) |
## Edits
- 00A706B0, 00A72380: only `class pair` -> `struct pair` (V -> U in every name). Smallest edit, no port needed.
- 00A6F1D0, 00A6FB40, 00A70280: explicit instantiation of the shared body (opt-ins in rows.tsv; landed twins of the same family: 00A708E0, 00A71BE0, 00A72B10 with C3DMeshVolume). `long` -> `int` changes only the name.
- 00A71A40: the row's own AdjustHeap / PopHeap / PushHeap over invented Pair_/Payload_/Compare_ types go away. Retail copies the last entry, assigns the first, and calls 00A6FB40 directly, so __pop_heap is inline and __adjust_heap is only declared: SORT_HEAP_BODY without _HEAP, as 009B8170.
- Compare: the class is CCompareString<V> calling `a.first < b.first` out of line (009E6530, `??MCCharString@@QBE_NABV0@@Z`). engine/CSymbolMap.h carries CCompareString only behind the opt-ins LAYERED_NAVIGATION_LINES_PASS32 + STRING_PAIR_ORDER_PASS33 and spells the call FastCompare; keep the four-line functor of 00A730E0 in the rows instead (it is empty and its calls are inline), and make 00A706B0 use operator< like the others.
## Decisions
- If a shared-body instantiation does not give the bytes for a row, keep that row's present body and only move it into std with the types of 00A730E0; the names are the same either way.
- C3DDummyObject: engine/C3DDummyObject.h (PDB layout, implicit copy); the pair copy must stay 13 dwords `rep movsd`.

STATUS: READY TO TRY (compile the 6 rows; 00A71A40 is the only one whose code shape is new)
