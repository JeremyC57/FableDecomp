# C_SHARED_1C: Sort and Update of ten CVectorMaps, and the parts of std::sort behind them, get their own names

Account C kit (second builder machine). 33 changed rows, one changed header, no new header, no new row. Built with `respell_batch.py prep / build` at BASESHA, gated at GATEDSHA. Third part of the list `SHARED_NAMES.tsv` (one name on several functions with different code), after C_SHARED_1 and C_SHARED_1B.

**On top: what needs reading**

- **32 functions change their name,** 0x00743B70 keeps its own. `HAND.tsv` in `logs/` has old and new; section 2 has the evidence of each. `CGuiVarTransferBool::TransferToGui` stood on `Sort` of six maps and `CTCVillage::OnInitialActivate` on `Update` of eight.
- **18 names, `Sort` and `Update`, stand in FableWin.pdb and Ego_d.pdb;** `Sort` of the map of CTCBase 0x004EBACE is in Ego_r.pdb too.
- **15 names are descriptive (`DESCRIPTIVE.tsv`; 0x00743B70 has its name at HEAD already): `std::sort` and four of its parts.** No PDB lists them, because the PDB builds use another STL. The spelling is that of the landed neighbours of the same maps.
- **Every row is one explicit instantiation of the shared text** (`engine/CVectorMap.h`, `stlport/fable_containers.h`). No local map, pair or comparator is left.
- **Two rows take a budget flag:** 0x007441D0 and 0x00AF3B70 expand the final insertion sort. STLport has it as plain `inline`, the shared header had only `__forceinline`.

  | Form | 0x007441D0 | 0x00AF3B70 |
  |---|---|---|
  | plain `inline`, no flag | 70 bytes, not equal | 70, not equal |
  | `/d2inlS61` | 70, not equal | 70, not equal |
  | `/d2inlS62` (taken) | 115, equal | 115, equal |
  | `/d2inlT75` | not equal | not equal |
  | `/d2inlT76` | 115, equal | 115, equal |

- **One changed header, by a switch that is off by default:** `stlport/fable_containers.h`, `FABLE_RETAIL_STLP_SORT_FINAL_INSERTION_INLINE`: the same body of `__final_insertion_sort` without the keyword.
- **ANYCOUNT homes turn from strong to pick-any:** ANYLIST. All are members of templates or functions made from templates.

## 1. What changes, and why

**Problem.** `TransferToGui`, `OnInitialActivate` and names such as `Sort_SElement8_007441d0` stood on functions of different maps, so a link would have joined them, and no caller named its callee as the callee names itself.

**Change.** Each function has its own name and comes from the shared headers. No row's own function changes a byte.

## 2. Evidence of the names

"Three PDBs" are Ego_r.pdb, FableWin.pdb and Ego_d.pdb; "two PDBs" are FableWin.pdb and Ego_d.pdb.

| Function | Name | Evidence |
|---|---|---|
NAMETABLE

- All 33 rows are equal to Fable.exe.
- Slots and lengths were read from Fable.exe by the builder's table check and by gate step 6 on the finished objects: STEP6.
- Access letters (`access_def.py`): 33 of 33 objects, no name with another letter.
- Copies: every function that the objects reach was compared with Fable.exe by the addresses in its own code: REACHED functions, none differs. Used copies that differ from their home: 0 in total, 0 new.
- Header readers with the switch off, sources and tests: READERS
- Checks before the gate, with the kit applied at PREBASE: STEPS
- Behaviour tests, `logs/kit_tests.log`: TESTLINE. Each row has a new test that links the row's own object.
  - 99 deliberate errors, each in a copy of an object: 94 tests failed. The other five (0x006A3D30, 0x00743B70, 0x00743EC0, 0x0086CFF0, 0x0086DA30) change how a length is rounded that is negative or no whole number of elements; no range has such a length.
  - All tests were run once more with every freed block filled with 0xDD: all pass.
  - The callees are stand-ins, so the tests say nothing about them.

## 3. Not checked, and open work

- 0x0081B300 `CTextureMorphs::TransferBinaryIn` calls 0x0081E090 as 0x0081B510 `CParticleMorphs::TransferBinaryIn` does. The row stands under the map of `CParticleMorphs`; whether the linker joined two equal functions here was not looked into.
- The order of functions in a linked image.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

NEQOLD

## Landing
- Queue subject: `land: Sort and Update of ten maps and the parts of std::sort get their own names (C_SHARED_1C)`
- Body: `TransferToGui stood on Sort of six CVectorMaps, OnInitialActivate on Update of eight. The 33 rows are instantiations of the shared map and of STLport's sort now, each under its own name. No row's own function changes a byte.`
