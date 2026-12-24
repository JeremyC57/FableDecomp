# C_MORPHSORT_1: the sort of the hero's texture morphs uses its real pair type, and CTextureMorphs::Add has its name

Account C kit (builder CB2), 12 rows, 1 shared header. Built from B's hand-over (draft B_MORPHSORT_1). Built with `respell_batch.py prep / build` (names in `logs/HAND.tsv`, edits in `logs/edits.patch`). Built at 0c1669b496. It waits for no other kit.

**What differs from B's draft.** The texts of the rows are B's. Two comments of 0x0081E150 are corrected: the function has 25 bytes, not 28, and the PDB that lists this instance of Sort is FableWin.pdb. Every row was compiled, compared and tested again on the newest text, and all checks in section 2 are new.

## 1. What changes, and why

**Problem.** `CTextureMorphs::Morphs` is a CVectorMap<EHeroMorphType, CTextureMorphEntry>. The landed members of its sort (0x0081D340, 0x0081DB70) and of its vector (0x0081C890, 0x0081CBB0, 0x0081D920) use the real pair. The rows below defined or called the same functions with records of their own, so the names never met.

**Cure.** The rows use the shared headers' pair, vector and map. The template functions are explicit instantiations of the shared STLport and CVectorMap text.

| Row | Function now | Name from |
|---|---|---|
| 0x0081E030 | `std::sort` of the pair | its callees 0x0081DB70 and 0x0081D340 |
| 0x0081C490 | `__insertion_sort` | the landed caller 0x0081D340 |
| 0x0081A8B0 | `__unguarded_insertion_sort_aux` | the landed caller 0x0081D340 |
| 0x0081BDA0 | `__linear_insert` | its caller 0x0081C490 |
| 0x00819940 | `__unguarded_linear_insert` | its callers 0x0081BDA0 and 0x0081A8B0 |
| 0x00819670 | `__copy_backward`, name as at HEAD | the landed caller 0x0081CBB0 |
| 0x0081D620 | `push_back` of the vector | its callee 0x0081C890 |
| 0x0081E150 | `CVectorMap::Sort` | FableWin.pdb 0x027BBA10; it calls 0x0081E030 |
| 0x0081E1B0 | `CVectorMap::Update` (HEAD: `OnInitialActivate(CTCVillage*)`, a wrong label) | FableWin.pdb 0x027B9180; it calls 0x0081E030 when Dirty is set |
| 0x0081D7D0 | `CVectorMap::Insert` | FableWin.pdb 0x027B91B0; it calls 0x0081D620 |
| 0x0081B2A0 | `CTextureMorphs::Add` | Ego_r.pdb 0x007F9F70 and FableWin.pdb 0x027B8A80 |
| 0x0081B300 | `CTextureMorphs::TransferBinaryIn`, name as at HEAD; it calls `resize` and `sort` by their real names | |

The names of 0x0081E150, 0x0081E1B0 and 0x0081D7D0 stand in one PDB. Six STLport instances (0x00819940, 0x0081A8B0, 0x0081BDA0, 0x0081C490, 0x0081D620, 0x0081E030) are in no PDB, because the PDB builds use another STL. They get a line in descriptive_names.tsv (`DESCRIPTIVE.tsv`); 0x00819670 has one already.

**Header.** engine/CTCHeroMorph.h gets two opt-ins, off by default, one declaration each, no layout change: `FABLE_RETAIL_CTEXTUREMORPHS_ADD` (used by 0x0081B2A0) and `FABLE_RETAIL_CTEXTUREMORPHS_TRANSFERBINARYIN` (used by 0x0081B300).

**Flag.** 0x00819670 gets `/Gr` in the catalog (`CATALOG_EDITS.tsv`): the function is `__fastcall`, and its name says so.

**Old label.** 0x0081E150 had the placeholder `CVectorMap<T_0081e150>` in the catalog's Module and in rebuild/oracles/auto-re-candidates.tsv. Both get the class's name (`CATALOG_EDITS.tsv`, `ORACLE_EDITS.tsv`); without that the tracker counts the row as a stand-in.

**Homes that turn pick-any.** Seven, all template functions or members of a class template: 0x0081BDA0, 0x0081C490, 0x0081D620, 0x0081D7D0, 0x0081E030, 0x0081E150, 0x0081E1B0. No MAY-list line is needed.

**Keywords.** No new FORCEINLINE, noinline, pragma or volatile. 0x0081B300 keeps the reinterpret_cast that it had at HEAD in `GetData` (the address of an empty vector); only its type changed to the real pair.

**Rows (12).** 0x00819670 0x00819940 0x0081A8B0 0x0081B2A0 0x0081B300 0x0081BDA0 0x0081C490 0x0081D620 0x0081D7D0 0x0081E030 0x0081E150 0x0081E1B0

## 2. Copies, tests, checks

**Copies that differ from retail.** None in the kit's 12 objects (`pk_all.py`). At HEAD: none either.

**Outside copies.** None: no landed object outside the kit defines one of the ten names that the kit gives (step 6b of the pre-check, census of all landed objects). Inside the kit eight objects hold a copy; all eight are identical to their home.

**Class tables.** The 12 objects hold no class table.

**Checks.**

- Each row was compiled at HEAD and with the kit. The row's own function is byte-equal in all three, and the targets of its calls and data were compared with Fable.exe (`4c`, `4d` of the pre-check).
- Names against the PDBs' signatures (`pdb_sig_check.py`): one line, `resize` of the vector (0x0081D920, landed; the kit only calls it). The PDB builds use another STL, whose `resize` takes one argument; STLport's takes two. All other names agree or are in no PDB (see above).
- The 67 landed rows that include engine/CTCHeroMorph.h read the same preprocessed text with the headers of HEAD and with those of the kit (`equiv_check.py`): 0 differing lines.
- Local classes (`local_models.py`): 12 row sources, no new local class.
- Build (`respell_batch.py build`): 12 rows proven, 12 self names, 22 table lines, 14 predicted moves. All 12 behaviour tests pass; they are unchanged.
- Pre-check with LAND_PRE=1 (`logs/precheck.log`): passed. Full gate: `logs/land_check.log`.

## Landing

- Queue subject: land: the sort of the hero's texture morphs uses its real pair type, and CTextureMorphs::Add has its name
- Body: 12 rows. The sort chain, the vector's push_back and three CVectorMap members of CTextureMorphs::Morphs take their real names, so callers and homes meet. 0x0081E1B0 is CVectorMap::Update, not OnInitialActivate. Two declaration-only header opt-ins, /Gr for one row.
