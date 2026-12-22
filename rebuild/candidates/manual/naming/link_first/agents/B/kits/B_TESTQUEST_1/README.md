# B_TESTQUEST_1: CTestQuest's copy constructor takes its compiler-generated form, and vector<CTestQuest>::push_back its PDB name

Account B link-first kit (B7). Built with `respell_batch.py prep / build --headers` (`logs/B_TESTQUEST_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`). Built at 4ab317973c. Gated at 8448921fe0.
Account A's LF22_TINST_B1 waits for the first row.

**Rows (2). No header edit.**

| Row | HEAD | Now |
|---|---|---|
| 0x004A89D0 | `CTestQuest(const CTestQuest&)` written out by hand on a local class, strong | the implicit constructor of engine/CTestQuest.h, pick-any. Same 87 bytes and relocations |
| 0x004ADF40 | `CRetailVector_CElement28_004a89d0::PushBack_..`, a made-up class | `std::vector<CTestQuest>::push_back(const CTestQuest&)` from the shared STLport header. Same 59 bytes |

Both grade RELOCATION_MATCH.

**Home change (1): 0x004A89D0, strong -> pick-any.** Owner decision of 2026-12-22, EXTRA_RULES "Extended to copy constructors". The four conditions:
1. PDB flag: Ego_r.pdb and FableWin.pdb both list CTestQuest's `(const CTestQuest&)` constructor as compiler-generated (`tpi_flags.py '^CTestQuest$' <pdb>`: COMPGEN; the default constructor, the destructor and operator= too).
2. Retail bytes: a memberwise copy, six CCharString copy constructors and one dword. The class has no vtable, so there is no vftable store.
3. Match: the implicit form is RELOCATION_MATCH.
4. Name: `??0CTestQuest@@QAE@ABV0@@Z` is in both PDBs (world.obj).

**Every landed copy was compared before the build** (`logs/COPIES.txt`). The objects of all 72 landed rows that name CTestQuest in their source or in the symbol cache were compiled: 13 define the constructor, all pick-any, 87 bytes and
IDENTICAL (comdat_cmp) to the new home. At HEAD they clash with the strong home (LNK2005 class); after this kit the linker keeps one of 14 equal copies.

**Names.** push_back: Ego_r.pdb 0x004B3B00 and FableWin.pdb 0x01B54590 (world.obj); its caller is CWorld::LoadQuestsFromFile 0x004A0D90. The overflow member it calls, 0x004ADB50, is now bound under the spelling landed 0x004A0D90 already uses.
The self name of 0x004ADB50 is still made up; that row belongs to the TESTQUEST group of wave 2 and is not touched.

**Catalog, manifest, label.** 0x004ADF40 was listed as `_global::PushBack_CElement28_004a89d0_004adf40`; it is now `std::vector<CTestQuest>::push_back` there too. The file name stays.

**RENAMED.tsv.** 0x004A89D0 keeps its name, only its body and selection change. `??0CTestQuest@@QAE@ABV0@@Z` is therefore not a retired name, and the identity line that respell_batch wrote for it was taken out of RENAMED.tsv and RENAME.tsv by hand; 0x00624800 binds that name correctly and stays as it is.

**Tests.** The test of 0x004A89D0 no longer declares a copy constructor, so it checks the generated one. The test of 0x004ADF40 is unchanged. Both PASS (`logs/kit_tests.log`).

**Moves.** EXPECTED_MOVES.tsv (2): 0x004A89D0 split_fixable -> agree_pdb, 0x004ADF40 standin -> agree_pdb.

**Left.** 0 lines.

## Landing
- Queue subject: `land: CTestQuest's copy constructor takes its compiler-generated form and vector<CTestQuest>::push_back its PDB name, 2 rows, 2 tracker moves`
