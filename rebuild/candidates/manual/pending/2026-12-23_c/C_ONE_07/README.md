# C_ONE_07: 177 addresses get one name each

Account C kit. 158 rows (and 2 thin rows whose text does not change: 0x004EAD02 and 0x004E32A6), 1 new or respelled tests, 14 shared headers with new text behind switches that are off by default. No own function changes a byte. No new row, no new header, no flag change, no new `_<address>` name.

**On top: open work and what needs reading**

- **OPEN WORK, 109 rows keep their old test, which holds its own copy of the function** (MODEL_TESTS.tsv, reason "own function unchanged, classes replaced"). These are not evidence and not counted as passed: a test on the row's own object is still to be written for each. The conditions were measured by script for every one (logs/COPY_ROWS.tsv): own function equal to Fable.exe, bytes and every target, at HEAD and now; no flag change; every new or changed copy with a home equal to Fable.exe there; no copy without a home reached from the own function.
- **48 rows change in names only** (this also covers free stand-in functions that became members of their class) and keep the old test too (reason "names only"). One row has a test that links its object: 0x004BA590.
- **Copies without a home: 1,275 in 108 rows** (logs/COPY_NOHOME.tsv, with the addresses). Same bytes found in Fable.exe: 597 (no proof of the name); not found: 155; too short to search: 523.
- **113 of these copies in 36 rows stand with other bytes in at least one HEAD object as well** (last two columns of logs/COPY_NOHOME.tsv). For 35 of them, in 19 rows, no HEAD object has the bytes of this kit: 0x004E786C 0x004EAE1E 0x004EB1A8 0x004EB219 0x004EC4B0 0x004EC85A 0x005179C0 0x0053CAE8 0x00593CE4 0x00593D76 0x005E4430 0x0064B5C1 0x006C0FD0 0x009CC6C0 0x009CD3C0 0x009CD850 0x00B94A40 0x00B94BF0 0x00B98560. None is reached from an own function (condition of logs/COPY_ROWS.tsv). Why each differs was not looked at one by one, and no other variant was tried.
- **Five homes go from ordinary to pick-any, with a line in HOME_CHANGE.tsv and in the MAY list of home_change.py:** the destructors of `CMusicManager` 0x004AE3E0 and `CNavigationAreaUpdate` 0x0051D530 and `CCodeSectionManager` 0x009F1560, the constructor of `CTextureMorphs` 0x004E786C and the copy constructor of `CNavigationAreaUpdate::CSwitchableBlockage` 0x005199E0. All five are compiler-generated in the type records of Ego_r.pdb and FableWin.pdb.
- **Seven rows joined as cures for step 6b of the gate** (the reader found 63 clash lines; now 0): 0x0051C1F0 0x004E1722 0x00A8DF70 0x009E5200 0x00B94A40 0x00B94BF0 0x009CC6C0. See "Cures" below. Their own names do not change; they are on the builder's `--model` list and their own functions are proven by leafeq.py.
- **Inline control, 0x004EC85A:** forceinline on the specialisation `CPersistTraits<EObjectAugmentationType>::TransferBinaryOut`. Fable.exe expands it in the loop of the map writer; HEAD's text had the same statements written out in the loop.
- **New `#pragma optimize` lines, all between `#ifdef _MSC_VER` and `#endif`.** None changes the own function and none is an inline control.
  - optimize("s"), because Fable.exe's home of a copy that the file writes is a size function: 0x008018B0 (the two `_Rb_tree::clear` 0x004DBBED 0x004DBC3A), stlport/fable_map.h for 0x009CCC00 0x009CD850 0x009D3420 0x009D38D0 0x009F1560 (`_Rb_tree::clear` 0x005795C3; the mode goes back at once), 0x009D38D0 (the destructor `~_Rb_tree` 0x0057988C of the same tree; the mode goes back at once), 0x004E786C (the helper that makes VC7.1 write the constructor; the mode goes back at once), 0x0059ADFC 0x0057462C 0x005EDF1F 0x005829CD (row or its copies are size functions, and the text is an instance of a shared template or a member of the shared class now).
  - None in 0x0059ADF0: a draft of this kit had a size pragma there, the kit's text has none (nor has HEAD's); bytes and targets are equal.
  - optimize("s") and optimize("y") at the place of the flags, 0x004EAAD0 0x004EAE1E 0x004EC85A: the instances of the shared vector and map templates get the mode at the end of the file.
  - optimize("", on) as the last line, 0x0057B3E2 0x0064B5C1 0x004EB2B8: the copies of the templates are speed functions in Fable.exe, the own function is a size function (optimize("s") and optimize("y") before it, as at HEAD).
- **0x005E4430 keeps a visible body that stands in for `GetDef<CThingObjectDef>` 0x0042B040, as at HEAD.** A declaration alone changes the registers of the own function; the real body would be one more copy beside the ordinary ones of eight landed rows (0x00646DBD 0x00706B50 0x00846100 0x00846410 0x008946E0 0x00894820 0x00894950 0x008DA0F0).
- **Classes of the kit's names that stay local although a shared header exists** (one try): 0x0051D200 (`CRegion`: the compiler hangs with engine/CRegion.h and the shared vector). 0x004B4AA0 has no header.
- **0x009F1560 takes engine/CCodeSectionManager.h** (new switch `FABLE_RETAIL_CCODESECTIONMANAGER_IMPLICIT_DTOR`, off by default): `~CCodeSectionManager` is the compiler's own destructor, so it stores no table of its own class; HEAD's text reached that with `__declspec(novtable)`. 185 bytes, all targets proven. `EmitCCodeSectionManagerDestructor` in the unnamed namespace only makes the compiler write it.
- **Read, harmless:** `foreignsel.py` names 0x004EAD07 against the home 0x004EAD02: that row only includes the file of 0x004EAD07. `wrongclass.py` prints two lines for engine/CEngineSceneMap.h; the switch `FABLE_RETAIL_CENGINESCENEMAP_CTOR_DECL_ONE` stands in `CEngineSceneMap`, the right class. Its two lines for engine/CSmallVector.h name the template parameter; both switches stand in `CSmallVector`.
- **DATA_ADDEND.tsv, 4 lines, for 0x00581BDE and 0x00581BFE (staged by hand, step 7d).** HEAD names the begin and the end pointer of the item table apart (0x013B8B40 `g_itemButtonTable_first`, `g_itemButtonBegin`; 0x013B8B44 `g_itemButtonTable_last`, `g_itemButtonEnd`). Both are parts of the vector `CTCInventory::ContextSensitivePreferredItems` 0x013B8B40, so the end pointer is that name + 4. The packer has no rule for a name and an offset that change together; `leafeq.py --data-addend` proves that all other bytes are equal and that each place means the same address. Tried with a wrong letter in the list and with + 8 in the object: both stop.
- **For A: rebuild/oracles/data_vas.tsv has two lines that this kit makes old**, 0x013B8B40 (`g_itemButtonTable_first`) and 0x013B8B44 (`g_itemButtonTable_last`), witness 00581bde. No table of a kit reaches that file (build_data_vas.py writes it). After the kit the first is the vector above, the second is no name of its own.
- **0x009D3100 takes engine/CSmallVector.h** (new switch `FABLE_RETAIL_CSMALLVECTOR_CLEAR_OUTOFLINE_ONE`, off by default): the destructor calls `CSmallVector::Clear` 0x009D2110 out of line, a protected member in FableWin.pdb. 63 bytes, all targets proven. `CLandscapeBackgroundPatch` stays local as at HEAD.
- **engine/CSmallVector.h also holds three lines for C_ONE_02**, behind `FABLE_RETAIL_CSMALLVECTOR_ERASE_ONE` (off by default; its user, 0x008709F0, comes with that kit). No row of this kit sets that switch.
- **Five rows of the first draft left** (0x004E299B 0x004E29BA 0x004E2AEC 0x006D4D40 0x006DDA20): C_NHARD_4 makes the same name changes in them. Two of them (0x006D4D40, 0x006DDA20) call `_List_base<CIntelligentPointer<CThingAICreature> >::clear` 0x00510D40 by two more old names, so that address has one name only when both kits have landed; it is not counted here.
- **9 rows take their types from the shared headers** instead of local stand-ins that stood in two or more files (`std::_List_base`, `std::list`, `std::vector`, `std::pair`, `std::allocator`, `std::_Rb_tree`, `CMeshInfo`): 0x004AFF80 0x004B49E0 0x004B4AA0 0x004BE000 0x004BDE90 0x004BE2C0 0x004BE170 0x004EC46D (stlport/fable_containers.h, switches that HEAD has), 0x00529230 (stlport/fable_map.h and engine/NThingManager_CEntityRuntimePersistence.h). In 0x004EC46D the line optimize("s") stands behind the includes now; before them the compiler hangs.
- **0x004DD5AD and 0x004DD5EE are the destructors of the trees, not of the maps:** Fable.exe has 23 bytes there (clear the tree, free its head). HEAD's reloc_bindings.tsv gives them the names of `~map` as well, only for 0x004E32C2; the kit deletes these two lines (TABLE_CHANGES.tsv). The unused `~map` copies in 0x004E1722 and 0x004E32C2 (5 bytes, a jump to the tree's destructor) are held against the wrong home as long as HEAD's old lines are read; on the kit's tables they have no home.
- **Copies that differ from their home, all as at HEAD** (compared byte for byte, relocations too, with HEAD's object of the same row; logs/usedcopies.log). Used, three rows: 0x0057BB8D holds `CVectorMap<ETCInterfaceType,CTCBase*,...>::LowerBound` 0x0040F020 (64 bytes), 0x005812DF `std::less<CCharString>::operator()` 0x0042AAB3 (43 bytes), 0x005E4430 `GetDef<CThingObjectDef>` 0x0042B040 (15 bytes, see its own point). Unused, two rows: 0x0057B3E2 and 0x0057BB8D hold `CThing::HasTC(ETCInterfaceType)` 0x004118C0 (12 bytes). OPEN WORK, not made worse here.
- **Eleven more rows had a new full specialisation of a std template in place of a local class; each got one try on the shared headers with switches that HEAD or this kit has, and all eleven are right** (bytes and every target; no copy differs from its home that does not differ at HEAD as well). None keeps its old text: 0x004FF570 0x004BDD70 0x004EAD07 0x004EA6DD (`std::vector`), 0x004B4C50 0x0057BB8D (`std::list`), 0x005814E5 (`std::_List_base`) on stlport/fable_containers.h; 0x009D38D0 0x005192B0 0x0051ED80 0x0051F340 (`std::map`) on stlport/fable_map.h. 0x009D38D0 also gives `~_Rb_tree` 0x0057988C of its tree in its own file, with STLport's body as size code; without it the unused copy has 66 bytes, Fable.exe 23.
- **New switch `FABLE_RETAIL_STLP_TREE_CLONE_NODE_PLAIN` in stlport/fable_map.h, for 0x00529230:** `_Rb_tree::_M_clone_node` as a plain member, as in STLport. The form of the header is forced inline; Fable.exe calls the clone of the top node (0x00528930) and expands the one in the loop. With the forced form the function has 244 bytes, Fable.exe 180. The file writes a copy of `_M_clone_node`; it equals Fable.exe at its home 0x00528930 (81 bytes, its one call goes to `malloc` 0x00BFEA0E as there).
- **engine/CTCInventoryAbilities.h and engine/CQuestManager.h are changed by C_ONE_01 or C_NCURE_6 too.** C_NCURE_6 has landed; engine/CTCInventoryAbilities.h is its text plus one switch of this kit. engine/CQuestManager.h is the text of C_ONE_01 plus one switch of this kit. Every such line stands behind a switch that is off by default. No row of this kit calls an address that C_ONE_01 renames; C_ONE_01 calls three addresses of this kit, by the same names.
- **Declarations without layout and casts:** 1 row declares 1 class without layout (instead of a stand-in that stood at HEAD); 11 rows have 15 casts that HEAD's text does not have. 39 rows still define classes of their own that have a shared header (72 pairs); they stood there before. None of the eleven rows above kept its text.
- **15 of the 93 names of DESCRIPTIVE.tsv rest on one source**, the binding of a landed caller; all 15 are template instances whose types follow from their users. (0x0052A070 is not one of them: its line has the basis best-evidence:header-template-instance.)
- **0x0057F5E1 goes to pick-any and every copy of it stands after it:** its line in link_order.txt is 10041, those of the rows with a copy are 14542 (0x00682810), 14579 (0x00685BC0), 14588 (0x006860C0), 31041 (0x00985A60) and 31056 (0x00986510).

## What it does

- 177 addresses with more than one name, or with a stand-in, keep one: 14 of kind A, 46 of kind B, 109 of kind D (names1/PLAN.md), 8 data addresses.
- **0x004BE170 0x004BE2C0** load `CCharString::NullChar` (0x0129AAF4) where HEAD had an empty literal.
- **Cures for step 6b:**
  - Ordinary functions of the PDBs stand once, in the file that expands them; the other rows include that file and have no code of their own: 0x00B94BF0 (`CEngineScene::GetMapAt`) holds the constructor 0x00B94A40 and with it the deleting destructor 0x00B98560 of `CEngineSceneMap` (engine_scene_grid.cpp 1203-1205); 0x009CD850 holds `CBankFileEntryUpdateData::ClearInfo` 0x009CC6C0 and the destructor (lib_bank_file.cpp 2190-2192, 223-244), and `CBankFile::DeleteEntry` 0x009CD3C0 of the same file, which expands the private destructor too; 0x00A8DF70 (lib_3d_mesh_stripifier.cpp 14-21) and 0x009E5200 (lib_symbol_map.cpp 33-39) are constructors and hold the deleting destructors 0x00A8E040 and 0x009E7BD0.
  - 0x00B94BF0's copies of the two `map::operator[]` 0x00B988E0 and 0x00B97C10 differed from their homes at HEAD; they are equal now.
  - 0x0051C1F0 is an instance of the shared vector now, on engine/CNavigationAreaUpdate.h; its own model had another `__uninitialized_fill_n`.
  - 0x004E1722 (with 0x004E32A6): the destructor of `CRumbleDef` calls the tree destructors, as its home 0x004E32C2 does.

- **Helper functions that only make the compiler write a member** (0x004AE2F0 0x004AE3E0 0x004AE450 0x0051A3D0 0x0051D530 0x005812DF 0x0069E750 0x0069E770) stand in an unnamed namespace: two of them had one name in two files.

## Headers (all new text stands behind switches that are off by default)

| Header | Rows that read it, on any way |
|---|---|
| stlport/fable_map.h | 16,953 |
| engine/CSymbolMap.h | 8,344 |
| engine/CSmallVector.h | 2,511 |
| engine/NGraphicAppearance_CMeshInfo.h | 297 |
| engine/CQuestManager.h | 269 |
| engine/CTCHeroStats.h | 212 |
| engine/CTCInventoryAbilities.h | 116 |
| engine/CTCInventoryExperience.h | 107 |
| engine/CTCHeroMorph.h | 84 |
| engine/CTCHeroOnlineScoreboard.h | 60 |
| engine/CExplosionRing.h | 36 |
| engine/CExplosionDef.h | 32 |
| engine/CCodeSectionManager.h | 20 |
| engine/CEngineSceneMap.h | 7 |

## Evidence, on trial objects (not the built ones)

- Against Fable.exe alone: 160 of 160 rows EQUAL (`retail.sh`, the 2 thin rows with them); `exe.py` 160 of 160 equal, 0 other targets; section alignment as in Fable.exe: 158.
- Tests: 158 pass, 157 of them alone and 1 with the row's object.
- Reader of gate step 6b on the trial objects of 160 rows: 0 clashes; run again on the 11 rows that changed after it, with 0x004EAD02, which includes one of them: 0 clashes. 5 landed copies differ from a new own name; they are HEAD's, and each home stands before its copy in link_order.txt.
- Access letters of all names in the objects against the PDBs: 0 differ; class tables: 0 of 22 differ.
- New `#pragma` lines without an `_MSC_VER` block: 0 (`msvcguard.py`).
- Pre-check on an own tree (tables, census, tracker, no link): PASS. 172 tracker moves, each to an agreed or descriptive name, or (0x013B8B44) to no name; 0 to an open state; 0 addresses gain a name outside the list.
- Header proof at 2f4acdf685: all 17,232 rows that read one of the 14 headers, by source or by test: 0 preprocessed texts differ. Lines with an assertion that is tied to its line number: 0 moved. A control with one added declaration in CEngineSceneMap.h was found in all 7 rows that read it (90233ef748).

## Not checked

- Errors put into the built objects.

## Landing

- C_ONE_01 has landed; engine/CQuestManager.h is its text plus one switch of this kit.
- Old tests that stay (rule of 29 Dec 19:00 for the C_ONE kits): the old test of a row may stay when its own function equals Fable.exe, bytes and every target, at HEAD and now, no flag changes, and every new or changed copy with a home equals Fable.exe there. Each copy without a home must not be called by the row's own function, also not through another copy; its bytes are searched in Fable.exe (found, not found, too short); where HEAD's objects hold the same name with other bytes, the row uses the variant that Fable.exe has, else the variant of HEAD's object of the same row, else that of the most objects. What still differs is named on top with address and symbol. These rows are open work, not evidence and not passed tests.
- Homes that are pick-any now: the five of HOME_CHANGE.tsv (on top); 47 instances of templates: 0x004AE2F0 0x004B8C00 0x004B8C50 0x004B9AF0 0x004B9B60 0x004BA590 0x004BA620 0x004C1EC0 0x004C1F10 0x004C2070 0x004C5100 0x004C5190 0x004C5720 0x004C5770 0x004CD2D0 0x004CFE10 0x004D04F0 0x004D0590 0x004D0D60 0x004DBF08 0x004DD5AD 0x004DD5EE 0x004DD6D4 0x004DD860 0x004E6D8A 0x004E9CBA 0x004EB17A 0x0051BB80 0x0051CD80 0x0051D200 0x00529230 0x0052A070 0x0053CA7B 0x0053CAE8 0x0053CC90 0x005684A0 0x00568D40 0x0056A230 0x0057F525 0x0057FDBD 0x0057FE01 0x005805C9 0x0058117E 0x005938B1 0x0059ADF0 0x0059ADFC 0x009D3420; 8 deleting destructors, written by the compiler: 0x0051A3D0 0x0069E750 0x0069E770 0x00873B60 0x009E7BD0 0x00A399E0 0x00A8E040 0x00B98560.
- Queue subject: `land: 177 addresses that had several names, or a stand-in, keep one name each (C_ONE_07)`
- Body: `Homes take the names of the PDBs or of the templates that they are, and their callers use the same names. 22 rows take their types from the shared headers instead of local stand-ins. The headers only gain switches that are off by default. No own function changes a byte.`
