# quad (NFB10) -- account B's acctB_b12ab8 Quadric name requests: six respells, the binders, and the R3-debt rows

Serves B's NAME_FIXES_QUEUE lines `acctB_b12ab8` 0x00AC7FC0 / 0x00AD4A00 / 0x00AD3900 / 0x00AD1FC0 / 0x00AD64C0 / 0x00AC6F50 (the
0x00AD2580 SPLIT line is run find2580) and B's R3 debt note on 0x00ACCBF0 (same-TU strong copies of 0x00AC6E80 / 0x00AC6F50 "until those
rows move onto the shared Quadric headers"). No B address touched (UNMATCHED_ROWS: 0 hits for all 11; control 0x0040A7F0 = 1).
FABLE_ROOT wt_T1B2 (read-only); every orig/ file equals the main checkout's current file (rechecked at hand-back).

| address | old self | new self | role |
|---|---|---|---|
| 0x00AC7FC0 | ?Contains@CResourceIndex_00ac7fc0@@QBE_NK@Z (made-up) | ?HasPairContraction@COptimisedVertex@QuadricOptimiserInternals@@QBE_NK@Z (Ego_r + FableWin) | B line 1 |
| 0x00AD25D0 | ?find@CRetailTree_ulongkey@@... (made-up) | STLport map<ul,CCR> tree const find (QBE, _Const_traits) | callee of 0x00AC7FC0 |
| 0x00AD4A00 | ??1CRetailTree_erase004cf810@@QAE@XZ (made-up) | ??1CIndexList@QuadricOptimiserInternals@@QAE@XZ (one PDB, FableWin) | B line 2 |
| 0x00AD3900 | ?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z (made-up) | ?Clear@CIndexList@QuadricOptimiserInternals@@QAEXXZ (one PDB, FableWin) | B line 3 |
| 0x00AD1FC0 | unchanged | ??4CContractionReference@QuadricOptimiserInternals@@QAEAAV01@ABV01@@Z | B line 4 (binder side) |
| 0x00AD64C0 | 3-arg local ??A?$map@...U?$less@K@std@@@std@@... | 4-arg STLport ??A?$map@...V?$allocator@...@Z (Ego_r + FableWin ??A) | B line 5 |
| 0x00AC6F50 | ?RemapIndex@COptimisedFace@@QAEXJJ@Z (global local model) | ?RemapIndex@COptimisedFace@QuadricOptimiserInternals@@QAEXKK@Z (Ego_r + FableWin) | B line 6 + R3 debt |
| 0x00ACA450 | ...X_00aca450@@... local-model spelling | ?UpdatePairContractions@COptimisedVertex@QuadricOptimiserInternals@@QAEXKAAVCOptimisedPrimitive@2@@Z (Ego_r + FableWin) | binder of 0x00AD1FC0 / 0x00AD64C0 |
| 0x00AC7940 | ?RemapIndex@CVertexPairContraction@@QAEXKK@Z (global local model) | ?RemapIndex@CVertexPairContraction@QuadricOptimiserInternals@@QAEXKK@Z (Ego_r + FableWin) | bound by B's 0x00ACCBF0 |
| 0x00AD4CA0 | float-multimap tree erase (wrong map; the twin 0x00AD3C30) | STLport map<ul,CCR> tree erase(iterator) | bound by B's 0x00ACCBF0 |
| 0x00AC6E80 | unchanged ??YCQuadric@QuadricOptimiserInternals@@QAEXABV01@@Z | same (local CQuadric -> shared header; Leaf widened) | R3 debt |

All 11 on engine/QuadricOptimiserTypes.h (+ stlport/fable_map.h for the tree / map rows) with existing macros only: B's
FABLE_RETAIL_QUADRIC_PERFORMSUBCONTRACTION family and the Quadric / STLport opt-ins listed per row (FABLE_RETAIL_STLP_TREE_CONSTFIND,
FABLE_RETAIL_STLP_TREE_ERASE_BODY, FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY, FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY,
FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27, FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY). No header file changed (no HEADERS/).
Emission helpers where the PDB function is an inline / implicit member: qualified dtor call (0x00AD4A00, precedent 0x006F2FD0), address of
the member (0x00AD3900), assignment helper for the implicit op= (0x00AD1FC0, precedents 0x00AD7050 / 0x0075BA30); explicit member
instantiation for the STL rows (0x00AD25D0, 0x00AD64C0, 0x00AD4CA0).

## Grades (evidence/GRADE_after_*.txt; runwork grades in NOTES)
New, strict + non-strict: MATCH x4 (0x00AD25D0, 0x00AC6F50, 0x00AC7940, 0x00AC6E80), RELOCATION_MATCH PASS x7. HEAD strict was
LEAF_MISMATCH / HEADER_POLICY (0x00AD3900). Tests: the HEAD tests (standalone models), all PASS.
- pk_all (evidence/pk_new_*.tsv) v HEAD: no new NEQ; HEAD's two NEQ (0x00AD64C0's 3-arg insert_unique, 0x00ACA450's X_00aca450 op=) gone.
  0x00AD64C0: 9 EQ (operator[]'s callees insert_unique 518 / _M_insert / iterator ++ -- / _Rb_global _M_increment 44 / _M_decrement 57).
  0x00ACA450: 14 EQ (operator[] 158, CCR op= 80, _M_erase 92, insert_unique 518, _M_decrement 57, ...).
- relsym: 0 problems except the tree operator= this run's TABLE_CHANGES adds (FLAGS F-NFB10-2). ppcheck all same; vtgate2 / vtmi OK; purity
  genuine / genuine x11.
- Census (evidence/CENSUS_quad.txt): 387 landed sources; no object references any old spelling but the run rows' HEAD objects; the new
  strong selves (HasPairContraction, UpdatePairContractions, CVertexPairContraction::RemapIndex) are defined only by their rows and
  referenced by B's 0x00ACCBF0; COptimisedFace::RemapIndex KK and ??YCQuadric are also defined (strong) by B's 0x00ACCBF0 = the R3 debt
  (RULINGS_NEEDED R-NFB10-1). The other new spellings are COMDAT (inline / implicit / template members), EQ where pk_all binds them.

## Binding table (TABLE_CHANGES.tsv): 6 deletes, 3 adds
- delete `?FindGreaterEqual@CRetailTree_00ac7fc0@@QBE?AUCRetailTreeIterator@@ABK@Z 00ad25d0` (w 00ac7fc0) -> add the STLport const find 00ad25d0 (w 00ac7fc0)
- delete the four X_00aca450 lines (map op= 00ad6140, CCR op= 00ad1fc0, map ??A 00ad64c0, map _M_erase 00ad5240; all w 00aca450)
- delete the 3-arg `?insert_unique@?$_Rb_tree@KU?$pair@$$CBKVCContractionReference...U?$less@K@2@@std@@...` 00ad52a0 (w 00ad64c0): the TU now
  compiles the 5-arg hint insert_unique (EQ 0x00AD52A0) -> add that 5-arg STLport spelling (= 0x00AD52A0's Leaf) 00ad52a0 (w 00ad64c0),
  the line the witness stage's derive asks for (first pass: 1 missing pair)
- add `??4?$_Rb_tree@KU?$pair@$$CBKVCContractionReference...` 00ad6140 (w 00aca450): retail call 0x00ACA59B -> 0x00AD6140, the tree
  assignment (map::operator= is the forwarder 0x00AD64A0). 0x00AD6140's own self is the map spelling: NAME_FIXES.tsv.
  Object gate (evidence/OBJGATE_00ad6140.txt): the landed 0x00AD6140 object already defines this spelling as a COMDAT; with the add,
  pk_all resolves it only to the row's own address (SELF), and it is byte- and relocation-identical to the object's map::operator= leaf
  (RELOCATION_MATCH): no NEQ. 0x00AD6140 stays split_fixable (R499-2's agree_pdb check does not apply).
  The census symbol list predates the 5-arg insert_unique add; pk_all already resolved that spelling to 0x00AD52A0 before the add (EQ 518
  in 0x00AD64C0's and 0x00ACA450's objects), so the add creates no new comparison.
No HAND_TABLE_CHANGES. Tracker: 11 moves (EXPECTED_MOVES.tsv). Witness stage / land_check: evidence/WITNESS_*, land_check_*.
The after-sandbox grade keeps three non-blocking WARN STANDIN_LEAF (0x00AC7FC0 / 0x00AD25D0 / 0x00AD4A00): the catalog name there is the
head payload's old label; relabel.tsv carries the new ones.

## T3 (T3_PULL.tsv) and land_check
land_check pre stops only at the claim (NFB10 still active). lcrest first held 0x00AD3900 (T3 flatten2: the shared made-up
?CTCCarryable_OnKill cluster) and 0x00AD64C0 / 0x00ACA450 (T3 nf291 entry 73: 0x00ACA450 binds operator[] over X_00aca450 stand-in types,
"a port onto the shared header" needed). This run resolves both for these addresses (0x00AD3900 gets its own PDB identity; 0x00ACA450 is
ported onto the shared header and binds operator[] by 0x00AD64C0's self), so the two exact lines are in T3_PULL.tsv; lcrest with
REL=nf291,flatten2: PASS (after the claim check). The nf291 line names only 0x00AD64C0 / 0x00ACA450; the flatten2 line only 0x00AD3900
(the other 160 rows of that cluster stay as they are, so the coordinator may prefer to keep the flatten2 line and drop just this address).
T3 nf313 (0x00AD6140, 0x00AD7050's local map model) is not resolved: NAME_FIXES.tsv / DEBT D-NFB10-2/3.
