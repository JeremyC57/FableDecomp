# B_PRIMHANDLE_3: twenty-two rows take ~CEnginePrimitiveHandle from the shared header, so their copies equal the home

Account B link-first kit (B6), sheets PRIMITIVEHANDLE_DTOR and PRIMITIVEHANDLE_LOCAL, after B_PRIMHANDLE_1 and _2. Built at 7b48d21c42. Gated at 22be66bc73. No header edit.

**Problem.** The objects of these rows hold a pick-any copy of `~CEnginePrimitiveHandle` (home 0x0041C4A0) and of its deleting destructor (home 0x0041C500) that differ from the homes.
The copies release the primitive directly, where the home expands Clear first and then the counted pointer's destructor. The effect is the same, the bytes are not. The rows' own functions were right.
This is a cure kit for the home 0x0041C4A0, which stays strong until B_PRIMHOMES_1. There 0x0041BE50 (the constructor) and 0x0041C4A0 become pick-any, and a home may do that only when every landed copy equals it. Of the 48 rows with a differing copy, this kit cures 22.

**Fix.**
- **Twenty rows** define the switches of engine/CEnginePrimitiveHandle.h that the homes use, as far as they were missing; nothing else in the row changes. The switches are FABLE_RETAIL_CENGINEPRIMITIVEHANDLE, its _DTOR, FABLE_RETAIL_CIVCOUNTEDPOINTER, FABLE_RETAIL_DEF_CLASS_BASE and FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE.
  Rows: 0x0041C680 0x0041C690 0x0041C6A0 0x0041C6B0 0x0041C6C0 0x0041C6D0 0x0041C6E0 0x0041C6F0 0x00443F90 0x00543B40 0x00543C70 0x0054EC50 0x0054EC60 0x0054EC70 0x00550010 0x00550020 0x00550C10 0x00550C20 0x005BB37D and 0x007464A0.
- **0x005ED940** and **0x00485D30** had their own model of the handle and its counted pointer. Both now include the shared header.
  0x00485D30 is a size unit that expands the destructor in place, so it also defines the header's forced forms (Clear, Release, the pointer's destructor and the constructor). The header stands under `#pragma optimize("t", on)`, because the copies of its inline functions are speed code in retail.

**Copies before and after** (bytes; every "after" equals its home in bytes and callees)

| Rows | Constructor 0x0041BE50 | Destructor 0x0041C4A0 | Deleting destructor 0x0041C500 |
|---|---|---|---|
| the twenty switch rows and 0x005ED940 | 25 or none, unchanged | 60 -> 93 | 81 -> 114 |
| 0x00485D30 | 22 -> 25 | 66 -> 93 | 85 -> 114 |

All rows also hold a copy of Clear, equal to its home 0x0041BE70.
0x00485D30's class table 0x0122F598 had two slots. It has one now, as in retail.

**Names.** No row changes its name, no caller edit, no home changes its kind. 0x0041BE50 and 0x0041C4A0 stay strong; every row that holds a copy of them held one before.
0x005ED940 gets a `// Leaf:` line with its full name, and its line in self_symbols.tsv takes the same name as leaf (was the short `AddPrimitive`).
The other twenty rows whose name stood only in their `// Leaf:` line get a line in self_symbols.tsv, and 0x00543C70, 0x0054EC70 and 0x005ED940 a line in reloc_bindings.tsv, as the builder writes them. Names and leaves are unchanged.

**Proof.** Every row grades as before, and its function equals HEAD's (LEAFEQ.tsv). The tests are unchanged.

**Copies.** Differing pick-any copies that stay in the kit rows, exactly as at HEAD and not judged in this kit:
- 0x00485D30: `std::__uninitialized_fill_n` of the handle (38 bytes, home 0x0043F6C0) and the `_Vector_base` constructor (52 bytes, home 0x00485779).
- 0x00550010 and 0x00550020: `CCountedPointer<CFontBank>` ReleaseData (53, home 0x004057A0), DeleteData (8, home 0x00419028) and Reset (103, home 0x0041947A).

**Debt.** None.

**Left.**
- B_PRIMHANDLE_4 cures nineteen more rows. The other seven of the 48 go with the kits B_MOVIE_1 (0x005482D0 0x00548530 0x00548540) and B_VTCURES_1 (0x004DC737 0x00AFB7C0 0x00B012E0 0x00B1DFD0).
- 0x005ED940 still stands under a stand-in class. It is a member function of vector<CEnginePrimitiveHandle>.

**Moves.** EXPECTED_MOVES.tsv (0).

## Landing
- Queue subject: `land: 22 rows, their copies of ~CEnginePrimitiveHandle equal the home 0x0041C4A0, 0 tracker moves`
- Body: `Link-first (account B, B6, kit B_PRIMHANDLE_3): twenty-two rows take the primitive handle from the shared header with the switches its homes use, so the copies of its destructor and deleting destructor in their objects are the homes' bytes. Leaves unchanged; no header edit, no name change. Built at 7b48d21c42.`
