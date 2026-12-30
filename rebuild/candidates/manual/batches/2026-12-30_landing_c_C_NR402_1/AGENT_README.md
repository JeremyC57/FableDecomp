# C_NR402_1: names of the combined order: tree iterator steps, CWideString, GetPrerequisitesString, CTCVillage, hero clothing and CBankFile rows by their original names, 80 rows

Account C link-first kit, from the combined order (names and wrong copies), lane 2. No function changes: every row's own bytes are Fable.exe's before and after.

**On top: what needs reading**

- **Four rows outside the kit call 0x0099B720 by stand-in names, same at HEAD:** 0x0047B5C0, 0x005661C0, 0x005F80A1, 0x00493617. The kit does not rename 0x0099B720; C_ONE_06 cures them.
- **Three landed files outside the kit hold an unused copy of 0x0059299D that differs from its home.** 0x0059299D is `operator++` of the iterator of map<long, long>, 17 bytes. The copies in 0x00626110 (20 bytes), 0x006D1E30 and 0x006D2BD0 (62 bytes each) stand there at HEAD, nothing uses them, and this kit does not touch those files; the kit only gives the home its name. Each copy does the same as the home: 291 runs in the emulator on 60 trees, 0 differences, every block of both was run. One bit changed in the copy at a time: 126 of 128 found in the first, 481 of 496 in each of the others. The changes that are not found give an instruction with the same effect: a compare with its sides changed, eax for ecx where both hold the same address, a jump to a test that is made again, `jbe` for `je` after a test, `ret` with 0 bytes more, and in the first `or esp, 4` for `add esp, 4` at that place of the stack (logs/control/tree3.py, tree3.txt).
- **One landed file outside the kit, 0x00706B50, holds an unused copy of 0x00579A1C with other bytes, at HEAD too.** It is the copy constructor of `list<long>`, 63 bytes in its own model of the list against the 47 of the home: the list base constructor and the function `insert` are expanded in it. The test of 0x00579A1C passes with this copy in place of the row's function (lists of 0 to 5 elements; of 55 one-bit changes in the copy it finds 43, logs/control/copy_706b50.txt). That is a behaviour test passed, not a proof over all inputs. The cure is the shared list header in 0x00706B50, open work.
- **21 landed files outside the kit hold an unused copy of 0x0042AB58 with other bytes, as at HEAD.** 0x0042AB58 is the constructor of `_List_base<long>` that takes the allocator, 27 bytes. HEAD has an ordinary definition of it in 0x005B425B, 0x005B43A2 and 0x00579A1C; here these three hold a pick-any copy with the bytes of the home, so the check of outside copies now compares it with every other copy. 20 of the 21 copies have 32 bytes (`mov [esi], 0` where the home has `and [esi], 0`): 0x0053DCD0 0x00601310 0x006D1250 0x00706B50 0x00AC8170 0x00BB8690 0x00BB9960 0x00BBA140 0x00BBEA70 0x00BBF180 0x00BC1420 0x00BC2100 0x00BC2240 0x00BC3410 0x00BC3BE0 0x00BC4CD0 0x00BC5320 0x00BC53E0 0x00BE1A00 0x00BE1B30. One, 0x00AC8540, has 26: it leaves out the 0 before `malloc`, which the home writes over after `malloc`. All do the same as the home (one path without a branch, read instruction by instruction). The kit does not touch these files, and the home stands before the copies in link_order.txt (line 840). With the four copies above these are the 25 copies of DIFFCOPY_OK.txt; logs/OUTSIDE_COPIES.txt names them in 67 lines.
- **logs/precheck.log ends with CHAIN_STOP tracker, and that is no fault of the kit.** The short pre-check leaves out step 4w, which refreshes the hash of the datum witness of 0x0122A550 (DATUM_WITNESSES.tsv), so its step 8 reads that one row as open. The full gate (logs/land_check.log, ends with GATES_PASS) makes step 4w and step 8 itself: 0x0122A550 keeps its state and every move is an expected one.
- **No new unused copy differs from its home.** 0x004618C9 `GFSerialiseMapBinaryOut<float, EDamageAttribute>` in a file of its own would hold one (`operator++`, 17 bytes, home 0x006DA040 with 62 bytes). In the unit of its real caller it does not.
- **0x00458573 `CArmourDef::CArmourDef` is the file of a unit now, and five rows include it:** 0x004615FB `CArmourDef::Transfer`, 0x00461660 and 0x00461894 `CPersistContext::TransferMap`, 0x00461695 and 0x004618C9 `GFSerialiseMapBinaryOut`. In retail they come from one source file: the constructor names the class table, slot 18 of it is `Transfer`, whose body stands in the class (FableWin.pdb: tc_hit_locations_def.hpp, lines 129 to 140), and `Transfer` calls the rest. The body of `Transfer` stands once, in engine/CArmourDef.h behind a new switch. 0x00458573, 0x004615FB, 0x00461660, 0x00461695 and 0x00461894 join the kit for this. The texts of the five including rows (local classes in 0x004615FB and 0x004618C9, own specializations, an own instantiation) give way to the include. The binary readers 0x004616D6 and 0x0046190A stay declared only: with their bodies in the unit they have 180 bytes, not 176.
  What the unit adds, and what each is for: FABLE_RETAIL_CARMOURDEF_TRANSFER_BODY (new); FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERMAP_BINARY_BODY (without it 0x00461660, 0x00461695, 0x00461894 and 0x004618C9 are not in the object); FABLE_RETAIL_CPERSISTTRAITS_FLOAT_CLASS (without it 0x00461695 and 0x004618C9 have 67 bytes, not 65); FABLE_RETAIL_GFSERIALISEMAPBINARYOUT, FABLE_RETAIL_CPERSISTCONTEXT and FABLE_RETAIL_CDATAOUTPUTSTREAM (the shared classes and the template body). `#pragma optimize("s", on)` stands before engine/CArmourDef.h now, not behind it: behind it `Transfer` has 101 bytes but 8 of them differ from Fable.exe. The constructor's 42 bytes do not change.
  0x004585A1, the scalar deleting destructor, includes the file since before; its text does not change and its function is still equal to Fable.exe in the new object.
- **RemoveAllAppearanceModifiers 0x00706640 gets its right parameter type, with all its callers.** At HEAD the home had the parameter `long`; in all three PDBs (Ego_r.pdb, Ego_d.pdb, FableWin.pdb) it is the enum EHeroAttachableAppearanceModifierType. Its five callers in Fable.exe are 0x005B3D7A, 0x005B406D, 0x005B425B, 0x005B43A2 and 0x0089B4D0; the first four stand in this kit, the last has the enum at HEAD. The home, 0x005B406D, 0x005B425B and 0x005B43A2 come from other kits of the order (C_NTEXT_2, C_WSCRIPT_3, C_NCURE_2, C_NTEXT_7). All four stand on the shared headers now, without a local class.
- **26 of the 80 rows are here only because they are built from a file of the kit,** and their own text and name do not change: 0x004585A1 includes the file of 0x00458573 (it gets a test that links the object; the one at HEAD held a model), and 25 rows include the file of 0x0099AED0.
- **0x00579A1C, the copy constructor of `list<long>`, joins with the shared stlport/fable_containers.h in place of its own model of STLport's list.** Its file held one more ordinary definition of the `_List_base<long>` constructor 0x0042AB58, beside the ones of 0x005B425B and 0x005B43A2; the three are pick-any copies of the header's body now, the home stays the only ordinary one.
- **Every row has a test that links the object of the row.** 51 of them are new. 0x005B43A2 keeps its landed test with two names respelled, 0x0099AED0 and 25 rows of its file keep their landed tests, which link the object of the row. See Tests.
- **Two CWideString functions stand in their own source file now.** 0x0099B070 `FindCharPos` and 0x0099BDB0 `GetSubString` belong to lib_wide_string.cpp, whose functions stand in the file of 0x0099AED0. That file takes them in and the two rows include it, like 27 rows before them. In files of their own they would hold copies of five functions of that file, and the link would stop on those. So 0x0099AED0 joins the kit, with the 27 rows that include it. They do not change their text, and all 27 functions are still equal to Fable.exe in the new object.
- **CWideString::NullChar 0x0129A8E0 is defined now**, in the file of 0x0099AED0, beside NullString. At HEAD it is only declared, and no row defines it. It is a protected static const wchar_t (Ego_r.pdb, FableWin.pdb), 2 bytes of 0 in .rdata of Fable.exe; the object has it as an external symbol of 2 bytes of 0 in .rdata, no COMDAT. Its place after NullString: in FableWin.exe the read-only data of lib_wide_string.obj begin with the L"" of NullString, and NullChar follows at +4; VC7.1 writes that order only for a source with NullString first. The compiler does not read the 0 at compile time: all 97 functions of the object are the same as before, and all 30 rows of the file are equal to Fable.exe. All 30 objects define the datum, as they define NullString; they are one source file in the link.
  Its symbol: Ego_d.pdb has it as `?NullChar@CWideString@@1_WB`, protected static, `const wchar_t` with wchar_t as a type of its own (`_W`), the const (`B`) after the type. Ours ends in `1GB`: the rows are compiled without /Zc:wchar_t, where VC7.1 has wchar_t as `unsigned short` (`G`), as in every landed name of CWideString. The class, the name, the access and the const are the same. The tracker compares the whole symbol, so it moves from split_unknown to agree_unverified, not to agree_pdb.
  0x0099AF00 `operator const wchar_t*` and 0x0099AF10 `GetAsCharArray` join the kit for their tests; their texts do not change. Those tests compared the answer with a NullChar of their own, which the linker no longer takes; they ask for the symbol of the row's object now. The comment at the declaration in fable_string.h ("declaration only, no row defines it") is out of date with this kit; the kit does not change that header.
- **0x009CD140 `FindIndexByPathname` and 0x009CC1D0 `GetEntrySymbol` include the file of 0x009CCEF0 `FindIndicesByFilename`,** which holds all three functions now. The bytes of the first depend on the body of the third being seen (at HEAD a made-up body stood there), and the third expands the second. With a copy of `GetEntrySymbol` in each file the link would stop on its home, so 0x009CC1D0 joins the kit; its text does not change.
- **What the kit adds to a row beyond declarations, each with its measurement.** "Own" means the bytes of the row itself. The header texts of the two switches marked (*) say "Fidelity: scaffolding, not retail". Both were in shared headers before; the rows named here do not have them at HEAD.

  | Switch, pragma or line | Rows | Without it |
  |---|---|---|
  | (*) FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER | 0x005B3D7A 0x005B406D 0x005B425B 0x0065A28F 0x0065A686 | own bytes the same; the used copy of 0x0040F020 has 61 bytes, not 60 |
  | (*) FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27 | 0x009CCEF0 | own bytes the same; the copy of 0x004292C0 has 54 bytes, not 44 |
  | FABLE_RETAIL_CTHREADEDFILE_ULONG_OVERFLOW_PASS30 | 0x009CCEF0 | own bytes the same; the used copy of 0x00464ACE has 216 bytes, not 188 |
  | FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27 | 0x009CCEF0 | own bytes the same; the used copy of 0x00464ACE has 180 bytes, not 188 |
  | FABLE_RETAIL_INVENTORY_ITER_CALL_PASS29 | 0x005BE3B1 0x005BE62C | own 637 bytes, not 635; own 527 bytes, not 525 |
  | FABLE_RETAIL_CTHING_GETTC_EXPANDED | 0x005BE3B1 0x005BE62C 0x0065A28F 0x0065A686 | own 617, not 635; 509, not 525; 381, not 397; 276, not 291 |
  | the same | 0x005B3D7A 0x005B43A2 | 0x005B3D7A does not compile; in 0x005B43A2 it takes the place of a local GetInterface |
  | FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY | 0x005B3D7A | own 230 bytes, not 212 |
  | FABLE_RETAIL_STLP_LIST_CTORS_PASS22, FABLE_RETAIL_STLP_LIST_BASE_DTOR_DECL_ONLY and, for the word FABLE_STLP_NOINLINE only, FABLE_RETAIL_STLP_LIST_CREATE_NODE_NOINLINE | 0x005B425B 0x005B43A2 | they take the place of FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE and of the row's own full specialization of the `_List_base<long>` constructor, which was a second ordinary definition of 0x0042AB58; the copy is a pick-any one now, with the 27 bytes of the home |
  | FABLE_RETAIL_STLP_LIST_BASE_VISIBLE_NOINLINE | 0x00579A1C | takes the place of the row's own `_List_base` |
  | FABLE_RETAIL_STLP_VECTOR_ERASE_OUTOFLINE | 0x005B43A2 | own bytes the same; one more copy, `erase` of the menu entries (44 bytes), which Fable.exe calls at 0x005BAAE3. At HEAD the row declared this one `erase` itself, as a full specialization without a body |
  | FABLE_RETAIL_TRADE_COMPONENT_QUERY_PASS33 | 0x005B3D7A 0x005B406D 0x005B425B 0x005B43A2 0x005BE3B1 0x005BE62C 0x0065A28F 0x0065A686 | own bytes the same; one more copy, CThing::HasTC (8 bytes) |
  | FABLE_RETAIL_GFINTTOWIDESTRING_DECL_ONLY_PASS29 | 0x005BE3B1 0x005BE62C | own bytes the same; one more copy, GFIntToWideString (62 bytes) |
  | `#pragma optimize("", on)` at the end of the file | 0x005BE3B1 0x005BE62C | own bytes the same; the copies of 0x004B6B30 and 0x004B7D40 are not those of Fable.exe |
  | `extern template` for 0x0059299D | 0x006E75C0 | Fable.exe calls it; the copy would differ from its home |

  FABLE_RETAIL_CTHREADEDFILE_ULONG_OVERFLOW_PASS30 and FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27 force `__copy_trivial`, `fill_n` and `allocate` inline and keep `_M_insert_overflow` out of line; they serve the copy of 0x00464ACE only. What was tried instead: `extern template` for 0x0040F020 changes the own bytes (0x005B406D 124, not 121); `#pragma optimize("", on)` at the end of those five files changes other copies; in 0x009CCEF0 the size mode at the end of the file changes 16 copies.
  0x0099BDB0 needs `__forceinline` on `CWideString::SetString(const wchar_t*, long)` (without it 162 bytes, not 179). The file of 0x0099AED0 has it already; nothing is added.
- **The 27 iterator steps need no switch of the STLport headers.** Their files are `#pragma optimize("s", on)`, stlport/fable_map.h and the function (three also take engine/CRegion.h, see below), as in the file of 0x004292C0 itself. The copy of 0x004292C0 in each equals its home.
- **Five new switches in four shared headers, off by default.** Four are declarations only: two in engine/CTCVillage.h, one in engine/CTCHeroAttachableAppearanceModifiers.h, one in engine/CTCInventoryClothing.h. The fifth, in engine/CArmourDef.h, is the body of `Transfer`. Three switches that this kit had at first (`AddAppearanceModifier` and its neighbours, `AddClothingToThing`, `SetThingAsWearingClothingSuit`) landed with C_NTEXT_7; the rows set the landed ones.
- **0x0057F564, 0x005BA723 and 0x005D81B9 have no local class CRegion any more.** The class is only the parameter type of a generated link-only name; what stands there is a tree iterator. The rows take engine/CRegion.h (FABLE_RETAIL_CREGION, with FABLE_RETAIL_DEF_CLASS_BASE that the header needs) and reach the node by a cast; the made-up member `field0` is gone.
- **The 24 other iterator steps keep a class `T` or `S` of their own with the node as its one member.** It is the class in their generated link-only names. No shared header has a class of that name (localdefs.tsv).
- **Selection change (step 7d).** 6 homes go from strong to pick-any: 0x00461660, 0x00461894, 0x004618C9, 0x0059299D and 0x00CD2410 are template functions or members of class templates, 0x004615FB is an inline member written in the class (FableWin.pdb: tc_hit_locations_def.hpp, lines 129 to 140; HOME_CHANGE.tsv). 0x00461695 is pick-any at HEAD already.
- Full gate, all steps, on this stage: GATES_PASS on e0bec8c4f5 (`logs/land_check.log`).
- **27 iterator steps keep the names they have at HEAD.** They are steps of STLport tree iterators, and the element types are not known.
- **Rows that left the kit, 8:** 0x00429CFB waits: under its right name, `operator++` of the iterator of the CUIState map, it clashes with copies in seven landed files built for speed (0x005331A0 0x005FF190 0x0060C900 0x0060EEB0 0x0061B610 0x0061E6D0 0x00622A00), where `insert_unique` uses the copy. It can be renamed when kits C_WSCRIPT_1, C_NCURE_17 and C_NCURE_18 have made those files size code. The text of HEAD stays. The other seven: 0x005B167F 0x005B16E8 0x005B172E (landed with C_SHARED_3 under their own names) and 0x0099AF00 0x0099AF10 0x0099AF20 0x0099AF70 (landed with C_ONEFILE_2). Nothing is left to do in the texts of those; 0x0099AF00 and 0x0099AF10 are back for their tests only (see above).
- **0x0099B070 and 0x0099BDB0 are written from the shared class CWideString.** 0x0099BDB0 is `GetSubString`, which returns the string by value (name in the PDBs; FableWin.pdb has it in lib_wide_string.cpp, lines 630 to 636); at HEAD it had the made-up name `SetSubstring`.

## 1. What changes

80 rows. 6 functions take another name; the others keep theirs and only call by better names. Shared headers: 4 edited, 0 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_NR402_1.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x004618C9 | `void WriteState_004618c9(CDataOutputStream *, STree *)` | `void GFSerialiseMapBinaryOut<float, EDamageAttribute, std::less<EDamageAttribute>>(CDataOutputStream &, std::map<EDamageAttribute, float, std::less<EDamageAttribute>> ...` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0059299D | `S * S::M(void)` | `std::_Rb_tree_iterator<std::pair<long const, long>, std::_Nonconst_traits<std::pair<long const, long>>> & std::_Rb_tree_iterator<std::pair<long const, long>, std::_Non...` | descriptive: one-source:caller-binding |
| 0x005BE62C | `CWideString NInventory::CTCInventoryBase::GetPrerequisitesString(CDefPointer<CQuestCard...` | `CWideString NInventory::CTCInventoryBase::GetPrerequisitesString(CDefPointer<CQuestCardDef const>)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00706640 | `void CTCHeroAttachableAppearanceModifiers::RemoveAllAppearanceModifiers(long)` | `void CTCHeroAttachableAppearanceModifiers::RemoveAllAppearanceModifiers(EHeroAttachableAppearanceModifierType)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0099BDB0 | `CWideString * CWideString::SetSubstring(CWideString *, unsigned long, unsigned long)` | `CWideString CWideString::GetSubString(unsigned long, unsigned long) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00CD2410 | `CRegion * SetMiniMapRegionExitTextOffsetX(CRegion *)` | `std::_Rb_tree_iterator<std::pair<CCharString const, CScriptGameResourceObjectScriptedThingBase>, std::_Nonconst_traits<std::pair<CCharString const, CScriptGameResource...` | descriptive: one-source:caller-binding |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x004292C0 | `std::_Rb_tree_node_base * std::_Rb_global<bool>::_M_increment(std::_Rb_tree_node_base *)` | 34 rows |
| 0x005BAAE3 | `std::pair<EClothingSuitPart, NUISystem::CComponent *> * std::vector<std::pair<EClothingSuitPart, NUISystem::CComponen...` | 0x005B43A2 |
| 0x0129A8E0 | `unsigned short const CWideString::NullChar` | 0x0099B070, 0x0099BDB0 |
| 0x0129AAF4 | `char const CCharString::NullChar` | 0x009CD140 |

**Flags.** CompilerFlags of the catalog (CATALOG_EDITS.tsv): 0x0099B070 - -> /O2 /Oy /W3 /Gr, 0x0099BDB0 - -> /O2 /Oy /W3 /Gr, 0x0099BDB0 SETSUBSTRING_OK -> 0099bdb0_TEST PASS.

**Not a plain rename.** Rows were landed with helper names or with classes of their own, so that a caller and the function it calls did not have one name. The kit has 80 rows.

**Renamed homes.** 6 homes change their name. 4 of the new names are in the PDBs. Not in this spelling in a PDB: 0x0059299D 0x00CD2410; the reason is given below.

| Row | Name before | Name now |
|---|---|---|
| 0x004618C9 | `?WriteState_004618c9@@YIXPAVCDataOutputStream@@PAUSTree@@@Z` | `??$GFSerialiseMapBinaryOut@MW4EDamageAttribute@@U?$less@W4EDamageAttribute@@@std@@@@YIXAAVCDataOutputStream@@ABV?$map@W4EDamageAttribute@@MU?$less@W4EDamageAttribute@@@std@@V?$allocator@U?$pair@$$CBW4EDamageAttribute@@M@std@@@3@@std@@@Z` |
| 0x0059299D | `?M@S@@QAEPAU1@XZ` | `??E?$_Rb_tree_iterator@U?$pair@$$CBJJ@std@@U?$_Nonconst_traits@U?$pair@$$CBJJ@std@@@2@@std@@QAEAAU01@XZ` |
| 0x005BE62C | `?GetPrerequisitesString@CTCInventoryBase@NInventory@@QAE?AVCWideString@@V?$CDefPointer@$$CBVCQuestCardDef@@@@@Z` | `?GetPrerequisitesString@CTCInventoryBase@NInventory@@IAE?AVCWideString@@V?$CDefPointer@$$CBVCQuestCardDef@@@@@Z` |
| 0x00706640 | `?RemoveAllAppearanceModifiers@CTCHeroAttachableAppearanceModifiers@@QAEXJ@Z` | `?RemoveAllAppearanceModifiers@CTCHeroAttachableAppearanceModifiers@@QAEXW4EHeroAttachableAppearanceModifierType@@@Z` |
| 0x0099BDB0 | `?SetSubstring@CWideString@@QAEPAV1@PAV1@KK@Z` | `?GetSubString@CWideString@@QBE?AV1@KK@Z` |
| 0x00CD2410 | `?SetMiniMapRegionExitTextOffsetX@@YIPAVCRegion@@PAV1@@Z` | `??E?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@2@@std@@QAEAAU01@XZ` |

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x004615FB | CArmourDef CPersistContext _Rb_tree _Rb_tree_base _Rb_tree_node _Rb_tree_node_base _STLP_alloc_proxy _Select1st allocator less map pair | none |
| 0x004618C9 | CDataOutputStream SHead SNode STree | none |
| 0x00579A1C | _Const_traits _List_base _List_iterator _List_iterator_base _List_node _List_node_base _Nonconst_traits _STLP_alloc_proxy allocator list | none |
| 0x0057F564 | CRegion | none |
| 0x0059299D | S | none |
| 0x005B3D7A | CTCBase CTCHeroAttachableAppearanceModifiers CTCInventoryBase CTCInventoryClothing CThing | none |
| 0x005B406D | CTCHeroAttachableAppearanceModifiers | none |
| 0x005B425B | CTCHeroAttachableAppearanceModifiers CTCInventoryClothing | none |
| 0x005B43A2 | CClothingEntryVector CTCBase CTCHeroAttachableAppearanceModifiers CTCInventoryBase CTCInventoryClothing CThing SClothingEntry | none |
| 0x005BA723 | CRegion | none |
| 0x005BE3B1 | CCharString CDataBank CDefPointeeBase CDefPointer CMainGameComponent CPrerequisiteMap CQuestCardDef CTCHeroStats CTCInventoryBase CThing CWideString SNode bitset pair | none |
| 0x005BE62C | CCharString CDataBank CDefPointeeBase CDefPointer CMainGameComponent CPrerequisiteMap CQuestCardDef CTCHeroStats CTCInventoryBase CThing CWideString SNode bitset pair | none |
| 0x005D81B9 | CRegion | none |
| 0x0065A28F | CDefBase CDefPointer CDefVirtual CMainGameComponent COpinionDeed COpinionDeedEffectsDef CPlayer CRefCounted CRegion CRegionDef CTCBase CTCHeroOpinionDeedLog CTCVillage CThing CThingPlayerCreature CWorld CWorldMap SNode | none |
| 0x0065A686 | CDefPointer CDefVirtual CMainGameComponent COpinionDeed COpinionDeedEffectsDef CPlayer CRefCounted CTCBase CTCHeroOpinionDeedLog CTCVillage CThing CThingPlayerCreature CWorld SNode | none |
| 0x006E75C0 | CGameScriptInterface CMainGameComponent CScriptTimerMap CWorld STimerNode STimerPair _Rb_tree_iterator _Rb_tree_node_base | none |
| 0x00706640 | CModifierEntry CModifierVector CModifierVectorVector CTCBase CTCHeroAttachableAppearanceModifiers CWorld | none |
| 0x0099B070 | CWideString CWideStringData | none |
| 0x0099BDB0 | CWideString CWideStringData | none |
| 0x009CD140 | CAFile CArray CBankFile CBankFileEntry CCharString CCharStringData _STLP_alloc_proxy _Vector_base allocator | none |
| 0x00CD2410 | CRegion | none |

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CArmourDef.h | FABLE_RETAIL_CARMOURDEF_TRANSFER_BODY | engine/CArmourDef.h: the body of CArmourDef::Transfer 0x004615FB, written in the class in retail | 0x00458573 |
| engine/CTCHeroAttachableAppearanceModifiers.h | FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_REMOVEALL | engine/CTCHeroAttachableAppearanceModifiers.h: declares RemoveAllAppearanceModifiers 0x00706640 | 0x005B3D7A 0x005B406D 0x005B425B 0x005B43A2 0x00706640 |
| engine/CTCInventoryClothing.h | FABLE_RETAIL_CTCINVENTORYCLOTHING_RESETMANNEQUIN | engine/CTCInventoryClothing.h: declares ResetMannequin 0x005B425B | 0x005B425B |
| engine/CTCVillage.h | FABLE_RETAIL_CTCVILLAGE_CANAPOLOGISE | engine/CTCVillage.h: declares PlayerCanApologiseForCurrentCrimes 0x0065A686 | 0x0065A686 |
| engine/CTCVillage.h | FABLE_RETAIL_CTCVILLAGE_TIMELEFTONFINES | engine/CTCVillage.h: declares GetNormalisedTimeLeftOnFines 0x0065A28F | 0x0065A28F |

**The two names of iterator steps that no PDB has in this spelling.** The PDBs belong to builds with another standard library. 0x0059299D and 0x00CD2410 have the names that stlport/fable_map.h makes for the maps of their callers, whose types the PDBs give (lines in descriptive_names.tsv).

**Tests.** 51 tests are new, one landed test (0x005B43A2) is respelled, and two landed tests (0x0099AF00, 0x0099AF10) ask for CWideString::NullChar of the row's object. They declare the function only and link the object of the row. Each was run again with one error at a time in the row or in the shared header it uses: 344 errors, 344 caught (logs/control/ctl.out). A change that stops the program counts as caught. The PASS line of the test of 0x0099BDB0 is 0099bdb0_TEST PASS now; it held the made-up name.

**Comments.** Head comments that named a helper or a local class name the original function now, in the 18 iterator steps too.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Descriptive names: 2, each with its basis in DESCRIPTIVE.tsv.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse.
- Slot names against the homes: all 175 slots of the 1 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- No used copy in the kit's objects differs from its home.

## 3. Open work

- Rows outside the kit that still call one of these functions by another name (target: rows): 0x004292C0: 0x00429CFB.
- 0x005B43A2 keeps its two ordinary definitions of `GetSubDef<CHeroSuitDef>` (home 0x005935C4) and `GetSubDef<CAppearanceModifierDef>` (home 0x0057FF92), as at HEAD. Eleven more landed files define one or both themselves (0x005B4EBA 0x005B4A95 0x005B5BE6 0x00706B50 0x007070D0 0x00706510 0x00706040 0x00846410 0x00846100 0x00869020 0x00868E50); the cure is the shared body for all of them in one kit.
- The element types of the 27 iterator steps are not known.
- 0x00429CFB (see on top).
- The 25 unused copies on top (four and 21).
- `g_emptyWideString`, `_g_emptyWideStringData` and `_helper_4292c0` in the tables have no user after this kit.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 80.
- Behaviour tests (`logs/kit_tests.log`): 80 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 7 rows pass, 0 stop.
- Call targets (step 4c): C_NR402_1: 418 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 2 funclet rows left out
- Row data (step 4d): C_NR402_1: 80 rows read, 40 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 80 row objects, 0 clashes; 20 new self names, 134 identical pick-any copies elsewhere, 67 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_NR402_1 renamed homes 15 call sites 55 groups to look at 0
- Local classes (`local_models.py`): 52 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 525 names, 0 wrong.
- The full gate (`land_check.sh`, all steps) passed on this stage on FullDecomp-C e0bec8c4f5 (`logs/land_check.log`, last line GATES_PASS); step 6b lists the 67 unused outside copies of DIFFCOPY_OK.txt. The builder's check (`LAND_BUILDER=1`) passed on the same stage on 38271aea9d before it.

## Landing

- Queue subject: land: 80 rows call and are called by their original names: 29 tree iterator steps, CWideString::GetSubString, two GetPrerequisitesString, two CTCVillage, four clothing and three CBankFile functions, the unit of CArmourDef and more, on shared headers and STLport templates (80 rows)
- Body: Work of the combined order (names and wrong copies). Rows with helper names or with classes of their own stand on the shared headers and on the shared STLport templates now, and callers use the name of the function that Fable.exe calls. 27 iterator steps call std::_Rb_global<bool>::_M_increment 0x004292C0 and no longer a helper name; two more are std::_Rb_tree_iterator<..>::operator++ itself. CTCHeroAttachableAppearanceModifiers::RemoveAllAppearanceModifiers 0x00706640 and its four callers in the kit use the enum of the PDBs for its parameter. The two CWideString functions read CWideString::NullChar 0x0129A8E0, which is defined now, in the file of lib_wide_string.cpp. The constructor of CArmourDef 0x00458573 is the unit of its Transfer 0x004615FB and of the four template functions below it, as in FableWin.pdb. No function changes its bytes.
