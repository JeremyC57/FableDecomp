[title]
names of the combined order: tree iterator steps, CWideString, GetPrerequisitesString, CTCVillage, hero clothing and CBankFile rows by their original names, 79 rows
[intro]
Account C link-first kit, from the combined order (names and wrong copies), lane 2. No function changes: every row's own bytes are Fable.exe's before and after.

**On top: what needs reading**

- **Four rows outside the kit call 0x0099B720 by stand-in names, same at HEAD:** 0x0047B5C0, 0x005661C0, 0x005F80A1, 0x00493617. The kit does not rename 0x0099B720; C_ONE_06 cures them.
- **engine/CTCVillage.h: the kit lands after C_NTEXT_8 and C_NCURE_6** and adds its two switches to their text.
- **Three landed files outside the kit hold an unused copy of 0x0059299D that differs from its home.** 0x0059299D is `operator++` of the iterator of map<long, long>, 17 bytes. The copies in 0x00626110 (20 bytes), 0x006D1E30 and 0x006D2BD0 (62 bytes each) stand there at HEAD, nothing uses them, and this kit does not touch those files; the kit only gives the home its name. Each copy does the same as the home: 291 runs in the emulator on 60 trees, 0 differences, every block of both was run. One bit changed in the copy at a time: 126 of 128 found in the first, 481 of 496 in each of the others. The changes that are not found give an instruction with the same effect: a compare with its sides changed, eax for ecx where both hold the same address, a jump to a test that is made again, `jbe` for `je` after a test, `ret` with 0 bytes more, and in the first `or esp, 4` for `add esp, 4` at that place of the stack (logs/control/tree3.py, tree3.txt).
- **No new unused copy differs from its home.** 0x004618C9 `GFSerialiseMapBinaryOut<float, EDamageAttribute>` in a file of its own would hold one (`operator++`, 17 bytes, home 0x006DA040 with 62 bytes). In the unit of its real caller it does not.
- **0x00458573 `CArmourDef::CArmourDef` is the file of a unit now, and five rows include it:** 0x004615FB `CArmourDef::Transfer`, 0x00461660 and 0x00461894 `CPersistContext::TransferMap`, 0x00461695 and 0x004618C9 `GFSerialiseMapBinaryOut`. In retail they come from one source file: the constructor names the class table, slot 18 of it is `Transfer`, whose body stands in the class (FableWin.pdb: tc_hit_locations_def.hpp, lines 129 to 140), and `Transfer` calls the rest. The body of `Transfer` stands once, in engine/CArmourDef.h behind a new switch. 0x00458573, 0x004615FB, 0x00461660, 0x00461695 and 0x00461894 join the kit for this. The texts of the five including rows (local classes in 0x004615FB and 0x004618C9, own specializations, an own instantiation) give way to the include. The binary readers 0x004616D6 and 0x0046190A stay declared only: with their bodies in the unit they have 180 bytes, not 176.
  What the unit adds, and what each is for: FABLE_RETAIL_CARMOURDEF_TRANSFER_BODY (new); FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERMAP_BINARY_BODY (without it 0x00461660, 0x00461695, 0x00461894 and 0x004618C9 are not in the object); FABLE_RETAIL_CPERSISTTRAITS_FLOAT_CLASS (without it 0x00461695 and 0x004618C9 have 67 bytes, not 65); FABLE_RETAIL_GFSERIALISEMAPBINARYOUT, FABLE_RETAIL_CPERSISTCONTEXT and FABLE_RETAIL_CDATAOUTPUTSTREAM (the shared classes and the template body). `#pragma optimize("s", on)` stands before engine/CArmourDef.h now, not behind it: behind it `Transfer` has 101 bytes but 8 of them differ from Fable.exe. The constructor's 42 bytes do not change.
  0x004585A1, the scalar deleting destructor, includes the file since before; its text does not change and its function is still equal to Fable.exe in the new object.
- **RemoveAllAppearanceModifiers 0x00706640 gets its right parameter type, with all its callers.** At HEAD the home had the parameter `long`; in all three PDBs (Ego_r.pdb, Ego_d.pdb, FableWin.pdb) it is the enum EHeroAttachableAppearanceModifierType. Its five callers in Fable.exe are 0x005B3D7A, 0x005B406D, 0x005B425B, 0x005B43A2 and 0x0089B4D0; the first four stand in this kit, the last has the enum at HEAD. The home, 0x005B406D, 0x005B425B and 0x005B43A2 come from other kits of the order (C_NTEXT_2, C_WSCRIPT_3, C_NCURE_2, C_NTEXT_7). All four stand on the shared headers now, without a local class.
- **26 of the 79 rows are here only because they are built from a file of the kit,** and their own text and name do not change: 0x004585A1 includes the file of 0x00458573 (it gets a test that links the object; the one at HEAD held a model), and 25 rows include the file of 0x0099AED0.
- **Every row has a test that links the object of the row.** 50 of them are new. 0x005B43A2 keeps its landed test with two names respelled, 0x0099AED0 and 25 rows of its file keep their landed tests, which link the object of the row. See Tests.
- **Two CWideString functions stand in their own source file now.** 0x0099B070 `FindCharPos` and 0x0099BDB0 `GetSubString` belong to lib_wide_string.cpp, whose functions stand in the file of 0x0099AED0. That file takes them in and the two rows include it, like 27 rows before them. In files of their own they would hold copies of five functions of that file, and the link would stop on those. So 0x0099AED0 joins the kit, with the 27 rows that include it. They do not change their text, and all 27 functions are still equal to Fable.exe in the new object.
- **CWideString::NullChar 0x0129A8E0 is defined now**, in the file of 0x0099AED0, beside NullString. At HEAD it is only declared, and no row defines it. It is a protected static const wchar_t (Ego_r.pdb, FableWin.pdb), 2 bytes of 0 in .rdata of Fable.exe; the object has it as an external symbol of 2 bytes of 0 in .rdata, no COMDAT. Its place after NullString: in FableWin.exe the read-only data of lib_wide_string.obj begin with the L"" of NullString, and NullChar follows at +4; VC7.1 writes that order only for a source with NullString first. The compiler does not read the 0 at compile time: all 97 functions of the object are the same as before, and all 30 rows of the file are equal to Fable.exe. All 30 objects define the datum, as they define NullString; they are one source file in the link.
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
  | FABLE_RETAIL_TRADE_COMPONENT_QUERY_PASS33 | 0x005B3D7A 0x005B406D 0x005B425B 0x005B43A2 0x005BE3B1 0x005BE62C 0x0065A28F 0x0065A686 | own bytes the same; one more copy, CThing::HasTC (8 bytes) |
  | FABLE_RETAIL_GFINTTOWIDESTRING_DECL_ONLY_PASS29 | 0x005BE3B1 0x005BE62C | own bytes the same; one more copy, GFIntToWideString (62 bytes) |
  | `#pragma optimize("", on)` at the end of the file | 0x005BE3B1 0x005BE62C | own bytes the same; the copies of 0x004B6B30 and 0x004B7D40 are not those of Fable.exe |
  | `extern template` for 0x0059299D | 0x006E75C0 | Fable.exe calls it; the copy would differ from its home |

  FABLE_RETAIL_CTHREADEDFILE_ULONG_OVERFLOW_PASS30 and FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27 force `__copy_trivial`, `fill_n` and `allocate` inline and keep `_M_insert_overflow` out of line; they serve the copy of 0x00464ACE only. What was tried instead: `extern template` for 0x0040F020 changes the own bytes (0x005B406D 124, not 121); `#pragma optimize("", on)` at the end of those five files changes other copies; in 0x009CCEF0 the size mode at the end of the file changes 16 copies.
  0x0099BDB0 needs `__forceinline` on `CWideString::SetString(const wchar_t*, long)` (without it 162 bytes, not 179). The file of 0x0099AED0 has it already; nothing is added.
- **The 27 iterator steps need no switch of the STLport headers.** Their files are `#pragma optimize("s", on)`, stlport/fable_map.h and the function (three also take engine/CRegion.h, see below), as in the file of 0x004292C0 itself. The copy of 0x004292C0 in each equals its home.
- **Five new switches in four shared headers, off by default.** Four are declarations only: two in engine/CTCVillage.h, one in engine/CTCHeroAttachableAppearanceModifiers.h, one in engine/CTCInventoryClothing.h. The fifth, in engine/CArmourDef.h, is the body of `Transfer`. Kit C_NCURE_8 changes the first two headers as well; the changes lie side by side. Three switches that this kit had at first (`AddAppearanceModifier` and its neighbours, `AddClothingToThing`, `SetThingAsWearingClothingSuit`) landed with C_NTEXT_7; the rows set the landed ones.
- **0x0057F564, 0x005BA723 and 0x005D81B9 have no local class CRegion any more.** The class is only the parameter type of a generated link-only name; what stands there is a tree iterator. The rows take engine/CRegion.h (FABLE_RETAIL_CREGION, with FABLE_RETAIL_DEF_CLASS_BASE that the header needs) and reach the node by a cast; the made-up member `field0` is gone.
- **The 24 other iterator steps keep a class `T` or `S` of their own with the node as its one member.** It is the class in their generated link-only names. No shared header has a class of that name (localdefs.tsv).
- **Selection change (step 7d).** 6 homes go from strong to pick-any: 0x00461660, 0x00461894, 0x004618C9, 0x0059299D and 0x00CD2410 are template functions or members of class templates, 0x004615FB is an inline member written in the class (HOME_CHANGE.tsv). 0x00461695 is pick-any at HEAD already.
- **27 iterator steps keep the names they have at HEAD.** They are steps of STLport tree iterators, and the element types are not known.
- **Rows that left the kit, 8:** 0x00429CFB waits: under its right name, `operator++` of the iterator of the CUIState map, it clashes with copies in seven landed files built for speed (0x005331A0 0x005FF190 0x0060C900 0x0060EEB0 0x0061B610 0x0061E6D0 0x00622A00), where `insert_unique` uses the copy. It can be renamed when kits C_WSCRIPT_1, C_NCURE_17 and C_NCURE_18 have made those files size code. The text of HEAD stays. The other seven: 0x005B167F 0x005B16E8 0x005B172E (landed with C_SHARED_3 under their own names) and 0x0099AF00 0x0099AF10 0x0099AF20 0x0099AF70 (landed with C_ONEFILE_2). Nothing is left to do in the texts of those; 0x0099AF00 and 0x0099AF10 are back for their tests only (see above).
- **0x0099B070 and 0x0099BDB0 are written from the shared class CWideString.** 0x0099BDB0 is `GetSubString`, which returns the string by value (name in the PDBs; FableWin.pdb has it in lib_wide_string.cpp, lines 630 to 636); at HEAD it had the made-up name `SetSubstring`.
[more]
**Not a plain rename.** Rows were landed with helper names or with classes of their own, so that a caller and the function it calls did not have one name. The kit has 79 rows.

**Renamed homes.** 6 homes change their name. 4 of the new names are in the PDBs. Not in this spelling in a PDB: 0x0059299D 0x00CD2410; the reason is given below.

| Row | Name before | Name now |
|---|---|---|
| 0x004618C9 | `?WriteState_004618c9@@YIXPAVCDataOutputStream@@PAUSTree@@@Z` | `??$GFSerialiseMapBinaryOut@MW4EDamageAttribute@@U?$less@W4EDamageAttribute@@@std@@@@YIXAAVCDataOutputStream@@ABV?$map@W4EDamageAttribute@@MU?$less@W4EDamageAttribute@@@std@@V?$allocator@U?$pair@$$CBW4EDamageAttribute@@M@std@@@3@@std@@@Z` |
| 0x0059299D | `?M@S@@QAEPAU1@XZ` | `??E?$_Rb_tree_iterator@U?$pair@$$CBJJ@std@@U?$_Nonconst_traits@U?$pair@$$CBJJ@std@@@2@@std@@QAEAAU01@XZ` |
| 0x005BE62C | `?GetPrerequisitesString@CTCInventoryBase@NInventory@@QAE?AVCWideString@@V?$CDefPointer@$$CBVCQuestCardDef@@@@@Z` | `?GetPrerequisitesString@CTCInventoryBase@NInventory@@IAE?AVCWideString@@V?$CDefPointer@$$CBVCQuestCardDef@@@@@Z` |
| 0x00706640 | `?RemoveAllAppearanceModifiers@CTCHeroAttachableAppearanceModifiers@@QAEXJ@Z` | `?RemoveAllAppearanceModifiers@CTCHeroAttachableAppearanceModifiers@@QAEXW4EHeroAttachableAppearanceModifierType@@@Z` |
| 0x0099BDB0 | `?SetSubstring@CWideString@@QAEPAV1@PAV1@KK@Z` | `?GetSubString@CWideString@@QBE?AV1@KK@Z` |
| 0x00CD2410 | `?SetMiniMapRegionExitTextOffsetX@@YIPAVCRegion@@PAV1@@Z` | `??E?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@2@@std@@QAEAAU01@XZ` |

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CArmourDef.h | FABLE_RETAIL_CARMOURDEF_TRANSFER_BODY | engine/CArmourDef.h: the body of CArmourDef::Transfer 0x004615FB, written in the class in retail | 0x00458573 |
| engine/CTCHeroAttachableAppearanceModifiers.h | FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_REMOVEALL | engine/CTCHeroAttachableAppearanceModifiers.h: declares RemoveAllAppearanceModifiers 0x00706640 | 0x005B3D7A 0x005B406D 0x005B425B 0x005B43A2 0x00706640 |
| engine/CTCInventoryClothing.h | FABLE_RETAIL_CTCINVENTORYCLOTHING_RESETMANNEQUIN | engine/CTCInventoryClothing.h: declares ResetMannequin 0x005B425B | 0x005B425B |
| engine/CTCVillage.h | FABLE_RETAIL_CTCVILLAGE_CANAPOLOGISE | engine/CTCVillage.h: declares PlayerCanApologiseForCurrentCrimes 0x0065A686 | 0x0065A686 |
| engine/CTCVillage.h | FABLE_RETAIL_CTCVILLAGE_DTOR_CLASS | WHAT? | none by itself: another switch or header sets it |
| engine/CTCVillage.h | FABLE_RETAIL_CTCVILLAGE_ONSERIALISE_DECL | WHAT? | none by itself: another switch or header sets it |
| engine/CTCVillage.h | FABLE_RETAIL_CTCVILLAGE_PEOPLE_LIST_DTORS_SPEED_BODY | WHAT? | none by itself: another switch or header sets it |
| engine/CTCVillage.h | FABLE_RETAIL_CTCVILLAGE_TIMELEFTONFINES | engine/CTCVillage.h: declares GetNormalisedTimeLeftOnFines 0x0065A28F | 0x0065A28F |
| engine/CTCVillage.h | FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE | WHAT? | none by itself: another switch or header sets it |

**The two names of iterator steps that no PDB has in this spelling.** The PDBs belong to builds with another standard library. 0x0059299D and 0x00CD2410 have the names that stlport/fable_map.h makes for the maps of their callers, whose types the PDBs give (lines in descriptive_names.tsv).

**Tests.** 50 tests are new, one landed test (0x005B43A2) is respelled, and two landed tests (0x0099AF00, 0x0099AF10) ask for CWideString::NullChar of the row's object. They declare the function only and link the object of the row. Each was run again with one error at a time in the row or in the shared header it uses: 339 errors, 339 caught (logs/control/ctl.out). A change that stops the program counts as caught. The PASS line of the test of 0x0099BDB0 is 0099bdb0_TEST PASS now; it held the made-up name.

**Comments.** Head comments that named a helper or a local class name the original function now, in the 18 iterator steps too.
[open]
- The element types of the 27 iterator steps are not known.
- 0x00429CFB (see on top).
- The three unused copies on top.
- `g_emptyWideString`, `_g_emptyWideStringData` and `_helper_4292c0` in the tables have no user after this kit.
[subject]
79 rows call and are called by their original names: 29 tree iterator steps, CWideString::GetSubString, two GetPrerequisitesString, two CTCVillage, four clothing and three CBankFile functions, the unit of CArmourDef and more, on shared headers and STLport templates (79 rows)
[body]
Work of the combined order (names and wrong copies). Rows with helper names or with classes of their own stand on the shared headers and on the shared STLport templates now, and callers use the name of the function that Fable.exe calls. 27 iterator steps call std::_Rb_global<bool>::_M_increment 0x004292C0 and no longer a helper name; two more are std::_Rb_tree_iterator<..>::operator++ itself. CTCHeroAttachableAppearanceModifiers::RemoveAllAppearanceModifiers 0x00706640 and its four callers in the kit use the enum of the PDBs for its parameter. The two CWideString functions read CWideString::NullChar 0x0129A8E0, which is defined now, in the file of lib_wide_string.cpp. The constructor of CArmourDef 0x00458573 is the unit of its Transfer 0x004615FB and of the four template functions below it, as in FableWin.pdb. No function changes its bytes.
[checks]
