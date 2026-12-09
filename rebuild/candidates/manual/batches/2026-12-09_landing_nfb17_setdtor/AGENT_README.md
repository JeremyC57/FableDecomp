# run setdtor (agent NFB17, 2026-12-09): 0x004AC8A0 gets its own name (F-NFB16-1, part 1; 0x00519F50 held)

1 row, ACCEPT. Self respelt, no table change, no header change.

| row | old self (made-up, shared with 0x00519F50) | new self |
|---|---|---|
| 0x004AC8A0 | ??1CRetailTree_erase004a9cb0@@QAE@XZ | ??1?$set@JU?$less@J@std@@V?$allocator@J@2@@std@@QAE@XZ (std::set<long>::~set, implicit STLport 4.6 container dtor) |

## Identity
1. FableWin.pdb names it (debug\definition_manager.obj, 0x0191F03E). This is one PDB name set: used as proven, no
   descriptive_names line; the tracker records it under ONE_PDB (`pdb_sets`).
2. Ego_r: release\world.obj emits std::set<long>::~set. That is the module of ~COpinionReactionManager (retail 0x004AC800,
   ??_G 0x004ACA70), the neighbour of 0x004AC8A0.
3. Shape: retail keeps every COMDAT and has no ICF, so each TU with a trivially destroyed tree shows a ~_Rb_tree + ~set/~map pair
   of identical 66-byte bodies. Here the pair is ~_Rb_tree<long> 0x004AC140 + ~set<long> 0x004AC8A0.

## Source form
- `rows/004ac8a0.cpp` includes stlport/fable_map.h and emits the dtor through a helper.
  - It uses `container->std::set<long>::~set()`.
  - The qualified call is deliberate. The unqualified `container->~set()` also emits an unbound
    `??_G?$set@...@QAEPAXI@Z`, so it was not used.
- The helper `?DestroySetOfLong@@YAXPAV?$set@...@@@Z` is NOADDR (expected for an emitter helper).
- The test is unchanged (orig/ = HEAD), so the run has no tests/ dir.

## 0x00519F50: held (HELD.tsv)
- Its compiland is the world_map TU. Its name must differ from ~set<long>, ~_Rb_tree<long> and ~CMapDesc, and no PDB obj map
  places it.
- It keeps ??1CRetailTree_erase004a9cb0@@QAE@XZ, which is now unique to it. The tracker moves it standin -> agree_unverified.

## Grades (evidence/GRADE_*.txt)
| grade | ns | st |
|---|---|---|
| HEAD | RELOCATION_MATCH PASS | LEAF_MISMATCH PASS |
| new | RELOCATION_MATCH PASS | RELOCATION_MATCH PASS |
| after tables | RELOCATION_MATCH | RELOCATION_MATCH |

- new also shows WARN STANDIN_LEAF: the catalog name is CRetailTree_erase004a9cb0::~CRetailTree_erase004a9cb0. relabel.tsv
  fixes it to `std::set<long, std::less<long>, std::allocator<long> >` / `~set`.
- relsym: 0 problems. ppcheck: same. vtgate2: OK. purity: genuine / genuine.
- pk (evidence/pk_new_004ac8a0.tsv):
  - HEAD: 2 EQ / 6 NOADDR. HEAD's strong made-up self matched 0x00519F50.
  - new: 2 EQ / 7 NOADDR. ~_Rb_tree<long> is EQ at 0x004AC140 (pick-any), _M_erase is EQ at 0x004A9CB0, and the helper adds 1 NOADDR.
- Witness (evidence/witness): 1 RELOCATION_MATCH, 0 rows missing a pair, 0 add lines.
- land_check pre (claim stage) is left to the coordinator. The rest passes (evidence/land_check_rest.txt); the row is named only by
  this agent's own claim. POST_SIM: holds 0.

## Tables
- TABLE_CHANGES / HAND_TABLE_CHANGES / T3_PULL / CATALOG_CHANGES: none (headers only).
- No reloc_bindings line is deleted or respelt.
- SELF_SYMBOLS: one line. relabel: one line.

## Expected moves
- 004ac8a0: standin -> agree_pdb.
- 00519f50: standin -> agree_unverified.
