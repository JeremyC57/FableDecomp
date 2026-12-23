# B_MORPHSORT_1: the sort chain of the hero's texture morphs uses its real pair type, and CTextureMorphs::Add gets its name

Account B link-first kit (B7), from sheet SORT_MORPHENTRY. Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/B_MORPHSORT_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at __BASE__, on one throwaway commit that held only the CompilerFlags entry of 0x00819670 (`CATALOG_EDITS.tsv`; never pushed, dropped after the build). Gated at __GATED__.

**Problem.** `CTextureMorphs::Morphs` is a CVectorMap<EHeroMorphType, CTextureMorphEntry>. The landed members of its sort (0x0081D340, 0x0081DB70) and of its vector (0x0081C890, 0x0081CBB0, 0x0081D920) already bind the real pair; the rows below defined or called the same functions with stand-in records, so the names never met.

**Rows (12)**

| Row | Now | Source |
|---|---|---|
| 0x0081E030 | `std::sort` of the pair | its callees 0x0081DB70 and 0x0081D340 |
| 0x0081C490, 0x0081BDA0, 0x0081A8B0, 0x00819940 | `__insertion_sort`, `__linear_insert`, `__unguarded_insertion_sort_aux`, `__unguarded_linear_insert` | 0x0081D340 binds two of them; the other two are called from this chain only |
| 0x00819670 | `__copy_backward`, name unchanged, explicit instantiation | 0x0081CBB0 |
| 0x0081E150 | `CVectorMap<EHeroMorphType, CTextureMorphEntry>::Sort` (was a made-up map type) | FableWin.pdb; it calls 0x0081E030 |
| 0x0081E1B0 | `CVectorMap<EHeroMorphType, CTextureMorphEntry>::Update` (was `OnInitialActivate(CTCVillage*)`, a manifest label) | FableWin.pdb 0x027B9180; it calls 0x0081E030 when Dirty is set |
| 0x0081D7D0 | `CVectorMap<EHeroMorphType, CTextureMorphEntry>::Insert` (was `CVectorMap_Morph20::Add`) | FableWin.pdb 0x027B91B0; it calls 0x0081D620 |
| 0x0081D620 | `push_back` of the vector (was `CRetailVector_SPair24::PushBack_SPair24_0081d620`) | its callee 0x0081C890 |
| 0x0081B2A0 | `CTextureMorphs::Add` (was `CVectorMap_Morph20::AddEntry`) | Ego_r.pdb and FableWin.pdb, where it stands before TransferBinaryIn, as here |
| 0x0081B300 | `CTextureMorphs::TransferBinaryIn`, name unchanged; `resize` and `sort` bound by their real names | |

**Headers.** engine/CTCHeroMorph.h, two add-only opt-ins, off by default, one declaration each, no layout change:
- `FABLE_RETAIL_CTEXTUREMORPHS_ADD`: used by 0x0081B2A0.
- `FABLE_RETAIL_CTEXTUREMORPHS_TRANSFERBINARYIN`: used by 0x0081B300.

**Flag.** 0x00819670 gets `/Gr` in the catalog: the function is `__fastcall` in retail and its name says so.

**Home changes, strong -> pick-any (rule 3).** Seven template instances. Every landed copy of these names outside the kit is identical to its home. Homes: 0x0081BDA0, 0x0081C490, 0x0081D620, 0x0081E030, 0x0081E150, 0x0081E1B0, 0x0081D7D0 (7).

**Copies.** `logs/ALLCOPIES.txt`: 3 of 3 compared copies are identical. No copy of the twelve objects differs from its home (one.py's NEQ lines). No PK_DEBT line. __OUTSIDE__

**Names.** 0x0081B2A0 is in both PDBs, 0x0081E150, 0x0081D7D0 and 0x0081E1B0 in one (FableWin.pdb). 0x00819670 has its DESCRIPTIVE line at HEAD. The others get one (one source, the landed callers and callees): the PDB builds use another STL.

No landed row calls 0x0081E030, 0x0081D620 or 0x00819940 by a private name any more. 0x0081E150, 0x0081D7D0 and 0x0081E1B0 have no caller in the image.

**EXPECTED_MOVES (__NM__).** __MOVES__

**Tests.** Unchanged.

**Local classes.** `logs/LOCAL_MODELS.tsv` lists every class model that a row of the kit writes itself: __LOCALCOUNT__. 

## Landing

- Queue subject: land: B_MORPHSORT_1, the sort of the hero's texture morphs uses its real pair, and CTextureMorphs::Add has its name, 12 rows
- Body: 12 rows, two declaration-only header opt-ins, /Gr for one row.
