# C_NR402_2: names of the combined order: string map tree functions, iterator steps, callers of CBasicString::Compare and other rows by their original names, 50 rows

Account C link-first kit, from the combined order (names and wrong copies), lane 2. No function changes: every row's own bytes are Fable.exe's before and after.

**On top: what needs reading**

- **Measured against Fable.exe, on the built objects:** `EXE C_NR402_2 rows 50 equal to Fable.exe 50 other bytes 0 other target 0`; `RETAIL rows 50 EQUAL 50` (exception tables, strings and unwind blocks too).
- **The pre-check ends with PRE6 STOP, and only at two places that main accepted beforehand:** step 5 lists the 7 unused copies named below, step 6b the 1 unused copy outside the kit. All other steps are clean.
- **1 unused copy outside the kit differs from its home: in 0x009D4E90 `~CDefStringTable`.** It stands there at HEAD already and is listed now because the home 0x004302CD, `~_Rb_tree` of `std::map<CCharString, long>`, gets its own name. Nothing refers to the copy but debug data, the home comes first in link_order.txt, and the copy does the same as the home (68 runs in the emulator, 9 of 9 planted mistakes found; DIFFCOPY_OK.txt, logs/control). The kit does not change that row.
  - Tried, to get rid of it (the row has 114 bytes): the destructor of the tree only declared gives a row of 73 bytes, `clear()` only declared one of 48; `__forceinline` on the destructor, or on it and the base destructor, keeps the row and the copy.
  - Not settled: one form on engine/CDefStringTable.h and stlport/fable_map.h did not compile (`StringMap` is not visible there). The row still writes out its classes itself; it is on the list for later.

- **7 unused copies in three rows differ from the function they are named after.** The rows 0x00431606, 0x004316CF and 0x004636CF each hold a copy of `CCharString::operator<` (home 0x0042A990) and of `std::less<CCharString>::operator()` (home 0x0042AAB3), 0x00431606 also one of `CBasicString<char>::operator<` (home 0x00429950). No code uses these copies: usedcopies.py on the 50 built objects finds these 7 differing copies and no other, USED 0. They differ because Fable.exe expands the comparison in these three rows down to the call of `CBasicString<char>::Compare` 0x00411570; the compiler then does the same in the copies, and the homes use 0x00429950. 0x004316CF and 0x004636CF have their two copies at HEAD as well, with other wrong bytes.

  | Row (its bytes) | Form tried | Bytes of the row | Copies that become right |
  |---|---|---|---|
  | 0x00431606 (201) | plain inline `CBasicString<char>::operator<` | 185 | `less` 1 of 3 |
  | 0x00431606 (201) | plain inline `less<CCharString>::operator()` | 153 | none |
  | 0x00431606 (201) | without the switch FABLE_RETAIL_CCHARSTRING_FORCEINLINE_LESS | 146 | none |
  | 0x00431606 (201) | body of `Compare` visible | 202 | `CBasicString<char>::operator<` 1 of 3 |
  | 0x004316CF (164) | plain inline `CBasicString<char>::operator<` | 156 | `less` 1 of 2 |
  | 0x004316CF (164) | plain inline `less<CCharString>::operator()` | 149 | none |
  | 0x004316CF (164) | without the switch FABLE_RETAIL_CCHARSTRING_FORCEINLINE_LESS | 146 | none |
  | 0x004636CF (99) | plain inline `CBasicString<char>::operator<` | 93 | `less` 1 of 2 |
  | 0x004636CF (99) | plain inline `less<CCharString>::operator()` | 74 | none |
  | 0x004636CF (99) | without the switch FABLE_RETAIL_CCHARSTRING_FORCEINLINE_LESS | 71 | none |

  The copies do the same as their homes (DIFFCOPY_OK.txt, logs/control): 88 to 90 runs each in the emulator, every block, every planted mistake found. For 0x00429950 the emulator alone never compared two texts with an equal first character; a second program runs home and copy on 400 pairs of real texts, equal beginnings included, and no result differs. 4 of its 25 one-bit changes in the copy are not found; the proof line says for each why it changes nothing.

Cures tried for 0x00431606 0x00429950: plain inline `CBasicString<char>::operator<` (row 185 bytes, not 201; one `less` copy becomes right); plain inline `less<CCharString>::operator()` (153); without the switch FABLE_RETAIL_CCHARSTRING_FORCEINLINE_LESS (146); the body of `Compare` visible (202; the copy of `CBasicString<char>::operator<` becomes right). No form keeps the bytes of the row.
Cures tried for 0x00431606 0x0042A990: plain inline `CBasicString<char>::operator<` (row 185 bytes, not 201; one `less` copy becomes right); plain inline `less<CCharString>::operator()` (153); without the switch FABLE_RETAIL_CCHARSTRING_FORCEINLINE_LESS (146); the body of `Compare` visible (202; the copy of `CBasicString<char>::operator<` becomes right). No form keeps the bytes of the row.
Cures tried for 0x00431606 0x0042AAB3: plain inline `CBasicString<char>::operator<` (row 185 bytes, not 201; one `less` copy becomes right); plain inline `less<CCharString>::operator()` (153); without the switch FABLE_RETAIL_CCHARSTRING_FORCEINLINE_LESS (146); the body of `Compare` visible (202; the copy of `CBasicString<char>::operator<` becomes right). No form keeps the bytes of the row.
Cures tried for 0x004316CF 0x0042A990: plain inline `CBasicString<char>::operator<` (row 156 bytes, not 164; the `less` copy becomes right); plain inline `less<CCharString>::operator()` (149); without the switch FABLE_RETAIL_CCHARSTRING_FORCEINLINE_LESS (146). No form keeps the bytes of the row.
Cures tried for 0x004316CF 0x0042AAB3: plain inline `CBasicString<char>::operator<` (row 156 bytes, not 164; the `less` copy becomes right); plain inline `less<CCharString>::operator()` (149); without the switch FABLE_RETAIL_CCHARSTRING_FORCEINLINE_LESS (146). No form keeps the bytes of the row.
Cures tried for 0x004636CF 0x0042A990: plain inline `CBasicString<char>::operator<` (row 93 bytes, not 99; the `less` copy becomes right); plain inline `less<CCharString>::operator()` (74); without the switch FABLE_RETAIL_CCHARSTRING_FORCEINLINE_LESS (71). No form keeps the bytes of the row.
Cures tried for 0x004636CF 0x0042AAB3: plain inline `CBasicString<char>::operator<` (row 93 bytes, not 99; the `less` copy becomes right); plain inline `less<CCharString>::operator()` (74); without the switch FABLE_RETAIL_CCHARSTRING_FORCEINLINE_LESS (71). No form keeps the bytes of the row.

- **All 50 rows have a new test that links the object of the row.** See Tests.
- **The 28 iterator steps keep the names they have at HEAD.** They are `operator--` of an STLport tree iterator, one for each element type, and the element types are not known. `Decrement_00cd2639`, `Decrement_00cd264a` and `Decrement_00cd265b` are among them, generated names with their lines in descriptive_names.tsv.
- **Rows that left the kit, 6:**
  - 0x005B198D 0x005B199E 0x005B19AF 0x005B19C0: landed with kit C_SHARED_3 under names of their own; nothing is left to do.
  - 0x006D41F0: on fable_string.h all three comparisons come out alike, Fable.exe expands only the first. The text of HEAD stays.
  - 0x00A16D50: the member string cannot be constructed in place without a null test (32 bytes for 28), and the class it is named after has another size. The text of HEAD stays.
- **Two rows keep local classes that have a shared header.** Each header was tried once:

  | Class | Row | Result with the shared header |
  |---|---|---|
  | CPersistContext | 0x00463334 | does not compile: engine/CPersistContext.h does not declare TransferMultiMap (C2039) |
  | CPersistTraits | 0x00463334 | engine/CPersistTraits.h brings engine/CPersistContext.h with it, so the class goes with the one above; its part CPersistTraitsSLONG is the shared one |
  | CSymbolMap (with CSymbolInfo) | 0x009E5290 | does not compile: engine/CSymbolMap.h does not declare GetSymbolsFromGroupName (C2039) |

  Local without a header of the name: `CPred_HasGroupName` in 0x009E7380, the records of the map in 0x009E5290.
- **0x00459E46 is the implicit destructor of CPlayerGuiDef** (written by the compiler in both PDBs) on the whole class of engine/CPlayerGuiDef.h. The row holds a helper that destroys an object by name, so that the compiler writes the function; the helper is not retail and is never called.
- **0x009E7380 joined the kit** (it stood in the plan of the later kit C_WCURE_13). It is `std::remove_if` with `CPred_HasGroupName`, and its file held a copy of `std::__find_if` 0x009E6A70 that is not the one of Fable.exe. With 0x009E6A70 under its right name the two would clash. 0x009E7380 stands on the shared headers now, its copy is right, and 0x009E6A70 includes its file and has no code of its own any more.
- **0x004302CD includes the file of 0x0045433F** and has no code of its own: that file uses this destructor, so its object holds it.
- **No shared header changes.**

## 1. What changes

50 rows. 9 functions take another name; the others keep theirs and only call by better names. No shared header is edited.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_NR402_2.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x004302CD | `std::list_T_004302cd::~list_T_004302cd(void)` | `std::_Rb_tree<CCharString, std::pair<CCharString const, long>, std::_Select1st<std::pair<CCharString const, long>>, std::less<CCharString>>::~_Rb_tree<CCharString, std...` | descriptive: one-source:caller-binding |
| 0x00431606 | `std::pair<std::_Rb_tree_iterator, bool> std::_Rb_tree::insert_unique(CBasicString<char>...` | `std::pair<std::_Rb_tree_iterator<std::pair<CCharString const, long>, std::_Nonconst_traits<std::pair<CCharString const, long>>>, bool> std::_Rb_tree<CCharString, std::...` | descriptive: one-source:caller-binding |
| 0x004316CF | `std::_Rb_tree_iterator<std::pair<CCharString const, long>> std::_Rb_tree<CCharString, s...` | `std::_Rb_tree_iterator<std::pair<CCharString const, long>, std::_Nonconst_traits<std::pair<CCharString const, long>>> std::_Rb_tree<CCharString, std::pair<CCharString ...` | descriptive: one-source:caller-binding |
| 0x004543C6 | `std::list_T_004543c6::~list_T_004543c6(void)` | `std::_Rb_tree<CCharString, std::pair<CCharString const, EGameAction>, std::_Select1st<std::pair<CCharString const, EGameAction>>, std::less<CCharString>>::~_Rb_tree<CC...` | descriptive: one-source:caller-binding |
| 0x004636CF | `std::_Rb_tree_iterator<std::pair<CCharString const, long>> std::_Rb_tree<CCharString, s...` | `std::_Rb_tree_iterator<std::pair<CCharString const, long>, std::_Nonconst_traits<std::pair<CCharString const, long>>> std::_Rb_tree<CCharString, std::pair<CCharString ...` | descriptive: one-source:caller-binding |
| 0x00463732 | `void GFSerialiseMultiMapBinaryIn<long, CCharString, std::less<CCharString>>(CMemoryData...` | `void GFSerialiseMultiMapBinaryIn<long, CCharString, std::less<CCharString>>(CMemoryDataInputStream &, std::multimap<CCharString, long, std::less<CCharString>> &)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x004FE630 | `X_004fe630::std::pair<CCharString, int> X_004fe630::CWorldMapMethods::GetNavigationSect...` | `std::pair<CCharString, long> CWorldMap::GetNavigationSectionOffsetInFile(CAFile &, std::set<CCharString, std::less<CCharString>> const &) const` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x009E6A70 | `std::pair<CCharString, CSymbolMap::CSymbolInfo> * std::__find_if<std::pair<CCharString,...` | `std::pair<CCharString, CSymbolMap::CSymbolInfo> * std::__find_if<std::pair<CCharString, CSymbolMap::CSymbolInfo> *, CPred_HasGroupName>(std::pair<CCharString, CSymbolM...` | descriptive: one-source:caller-binding |
| 0x009E76F0 | `void std::vector<CSymbolMap::CSymbolInfo>::_M_insert_overflow(CSymbolMap::CSymbolInfo *...` | `void std::vector<CSymbolMap::CSymbolInfo>::_M_insert_overflow(CSymbolMap::CSymbolInfo *, CSymbolMap::CSymbolInfo const &, std::__false_type const &, unsigned int, bool)` | descriptive: one-source:caller-binding |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x00411570 | `long CBasicString<char>::Compare(char const *, char const *)` | 11 rows |
| 0x004115A0 | `bool CBasicString<char>::operator==(char const *) const` | 0x004FE630 |
| 0x004294E2 | `std::_Rb_tree_node_base * std::_Rb_global<bool>::_M_decrement(std::_Rb_tree_node_base *)` | 29 rows |
| 0x0043027A | `void std::_Rb_tree<CCharString, std::pair<CCharString const, long>, std::_Select1st<std::pair<CCharString const, long...` | 0x004302CD, 0x00463334, 0x00463732 |
| 0x0046367A | `void GFSerialiseMultiMapBinaryOut<long, CCharString, std::less<CCharString>>(CDataOutputStream &, std::multimap<CChar...` | 0x00463334 |
| 0x004B9370 | `std::_Rb_tree_node<CCharString> * std::_Rb_tree<CCharString, CCharString, std::_Identity<CCharString>, std::less<CCha...` | 0x004FE630 |
| 0x00516180 | `void CAFile::ReadVar<int>(int &, CASuspendableProcess *)` | 0x004FE630 |
| 0x0099F2E0 | `void CCharString::LoadFromFile(CAFile &, CASuspendableProcess *, long)` | 0x004FE630 |

**Not a plain rename.** Rows were landed with helper names or with classes of their own, so that a caller and the function it calls did not have one name. The kit has 50 rows.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|

**Renamed homes.** 9 homes change their name. 2 of the new names are in the PDBs. Not in this spelling in a PDB: 0x004302CD 0x00431606 0x004316CF 0x004543C6 0x004636CF 0x009E6A70 0x009E76F0; the reason is given below.

| Row | Name before | Name now |
|---|---|---|
| 0x004302CD | `??1list_T_004302cd@std@@QAE@XZ` | `??1?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@J@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@J@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@QAE@XZ` |
| 0x004543C6 | `??1list_T_004543c6@std@@QAE@XZ` | `??1?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@W4EGameAction@@@std@@@3@@std@@QAE@XZ` |
| 0x004636CF | `?insert_equal@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@J@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@J@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@J@std@@@2@ABU?$pair@$$CBVCCharString@@J@2@@Z` | `?insert_equal@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@J@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@J@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@J@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@J@std@@@2@@2@ABU?$pair@$$CBVCCharString@@J@2@@Z` |
| 0x00463732 | `??$GFSerialiseMultiMapBinaryIn@JVCCharString@@U?$less@VCCharString@@@std@@@@YIXAAUCMemoryDataInputStreamReader@@AAV?$multimap@VCCharString@@JU?$less@VCCharString@@@std@@@std@@@Z` | `??$GFSerialiseMultiMapBinaryIn@JVCCharString@@U?$less@VCCharString@@@std@@@@YIXAAVCMemoryDataInputStream@@AAV?$multimap@VCCharString@@JU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@@Z` |
| 0x004FE630 | `?GetNavigationSectionOffsetInFile@CWorldMapMethods@X_004fe630@@QBE?AU?$pair@VCCharString@@H@std@2@AAUCAFile@2@ABU?$set@VCCharString@@@42@@Z` | `?GetNavigationSectionOffsetInFile@CWorldMap@@IBE?AU?$pair@VCCharString@@J@std@@AAVCAFile@@ABV?$set@VCCharString@@U?$less@VCCharString@@@std@@V?$allocator@VCCharString@@@3@@3@@Z` |
| 0x009E6A70 | `??$__find_if@PAU?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@std@@UCSymbolGroupEquals@@@std@@YIPAU?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@0@PAU10@0UCSymbolGroupEquals@@ABUrandom_access_iterator_tag@0@@Z` | `??$__find_if@PAU?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@std@@VCPred_HasGroupName@@@std@@YIPAU?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@0@PAU10@0VCPred_HasGroupName@@ABUrandom_access_iterator_tag@0@@Z` |
| 0x009E76F0 | `?_M_insert_overflow@?$vector@VCSymbolInfo@CSymbolMap@@V?$allocator@VCSymbolInfo@CSymbolMap@@@std@@@std@@QAEXPAVCSymbolInfo@CSymbolMap@@ABV34@ABU__false_type@2@I_N@Z` | `?_M_insert_overflow@?$vector@VCSymbolInfo@CSymbolMap@@V?$allocator@VCSymbolInfo@CSymbolMap@@@std@@@std@@IAEXPAVCSymbolInfo@CSymbolMap@@ABV34@ABU__false_type@2@I_N@Z` |
| 0x00431606 | `?insert_unique@_Rb_tree@std@@QAE?AU?$pair@U_Rb_tree_iterator@std@@_N@2@ABQAV?$CBasicString@D@@@Z` | `?insert_unique@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@J@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@J@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@J@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@J@std@@@2@@std@@_N@2@ABU?$pair@$$CBVCCharString@@J@2@@Z` |
| 0x004316CF | `?_M_insert@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@J@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@J@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@AAE?AU?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@J@std@@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@$$CBVCCharString@@J@2@0@Z` | `?_M_insert@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@J@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@J@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@AAE?AU?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@J@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@J@std@@@2@@2@PAU_Rb_tree_node_base@2@0ABU?$pair@$$CBVCCharString@@J@2@0@Z` |

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x004302CD | list_T_004302cd | none |
| 0x00431606 | CBasicString CComparePointer _Rb_global_inst _Rb_tree _Rb_tree_iterator _Rb_tree_node pair | none |
| 0x004316CF | CCharString CCharStringData _Rb_global _Rb_tree _Rb_tree_iterator _Rb_tree_node _Rb_tree_node_base _Select1st allocator less pair | none |
| 0x004543C6 | list_T_004543c6 | none |
| 0x00459E46 | C2DVector C2DVectorVector CCharString CFloatVector CLongVector CPlayerGuiDef CRGBColour CRGBColourVector CStringGameActionMap CStringLongMap | none |
| 0x00463334 | CBase CBasicString CBasicStringChar CCharString CCharStringData CCursorPos CStringLongIterator CStringLongMap CStringLongPair CStringParser CStringParserCommentList SMapNode | CPersistContext CPersistTraits |
| 0x004636CF | CCharString CCharStringData _Rb_tree _Rb_tree_base_iterator _Rb_tree_iterator _Rb_tree_node _Rb_tree_node_base _Select1st allocator less pair | none |
| 0x00463732 | CCharString CDataInputStream CDataInputStreamVirtuals CMemoryDataInputStreamReader CPersistTraits _Rb_tree_iterator less multimap pair | none |
| 0x004AF610 | CActiveQuest CCharString CCharStringData CQuestManager _List_const_iterator _List_node list | none |
| 0x004FE630 | CAFile CBasicString CCharString CCharStringData CWorldMapMethods Node pair set | none |
| 0x00516AF0 | CBasicString CCharString _Const_traits _Identity _Nonconst_traits _Rb_global _Rb_tree _Rb_tree_base_iterator _Rb_tree_iterator _Rb_tree_node _Rb_tree_node_base _STLP_alloc_proxy _Select1st allocator less pair | none |
| 0x008330D0 | CCharString CCharStringData CTCTalk CTCWife CThing CThingAICreature CThingCreatureBase CThingGameObject CThingPhysical | none |
| 0x0098DB20 | CArray CCharString CIndexedArray _Rb_tree_iterator _STLP_alloc_proxy _Vector_base __false_type allocator less map pair vector | none |
| 0x009E5290 | CArray CCharString CCharStringData __false_type vector | CSymbolInfo CSymbolMap CSymbolVectorMap SSymbolPair |
| 0x009E6A70 | CCharString CCharStringData CSymbolGroupEquals CSymbolInfo CSymbolMap bidirectional_iterator_tag forward_iterator_tag input_iterator_tag pair random_access_iterator_tag | none |
| 0x009E7380 | CCharString CSymbolInfo CSymbolMap bidirectional_iterator_tag forward_iterator_tag input_iterator_tag pair random_access_iterator_tag | CPred_HasGroupName |
| 0x009E76F0 | CCharString CSymbolInfo CSymbolMap _STLP_alloc_proxy _Vector_base __false_type allocator vector | none |
| 0x009E7A50 | CCharString CSymbolInfo CSymbolMap _STLP_alloc_proxy _Vector_base __false_type allocator vector | none |
| 0x00DCDF60 | CBasicStringChar CCharString CCharStringData CCrateTeamManager CQ_OrchardFarmRaidScript | none |
| 0x00DEF760 | CBasicStringChar CCharString CCharStringData CEntityScriptBase CGameScriptInterface CQ_SecretPassageScript CScriptBase CScriptThingVector | none |
| 0x00E3AC70 | CBasicString CCharString CCharStringData CV_BordelloScript | none |
| 0x00F058D0 | CBasicStringChar CCharString CCharStringData CQ_AmbushTradersScript CQuestScriptBase | none |

**The five new names that no PDB has in this spelling.** The PDBs belong to builds with another standard library, so they have no STLport names. 0x004302CD, 0x004543C6 and 0x004636CF have the names that stlport/fable_map.h makes for the maps of CCharString to long and to EGameAction, whose types the PDBs give. 0x009E6A70 is `std::__find_if` of STLport with `CPred_HasGroupName`, a class of Ego_r.pdb and FableWin.pdb. 0x009E76F0 only becomes a protected member, as `_M_insert_overflow` is in STLport 4.6.

**Tests.** 50 tests are new. They declare the function only and link the object of the row. Each was run again with one error at a time in the row or in the shared header it uses: 321 errors, 321 caught (ctl.out).

**Comments.** Head comments that named a helper or a local class name the original function now. Two wrong sentences are corrected: the byte numbers in 0x00463334 and the one on engine/CSymbolMap.h in 0x009E5290.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Descriptive names: 7, each with its basis in DESCRIPTIVE.tsv.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse.
- Slot names against the homes: all 86 slots of the 2 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- No used copy in the kit's objects differs from its home.
- Unused copies that differ from their home, the same as at HEAD: nothing in the object refers to them (open work):
  - `??M?$CBasicString@D@@QBE_NABV0@@Z` (home 0x00429950) in 0x00431606
  - `??MCCharString@@QBE_NABV0@@Z` (home 0x0042A990) in 0x00431606, 0x004316CF, 0x004636CF
  - `??R?$less@VCCharString@@@std@@QBE_NABVCCharString@@0@Z` (home 0x0042AAB3) in 0x00431606, 0x004316CF, 0x004636CF

## 3. Open work

- Rows outside the kit that still call one of these functions by another name (target: rows): 0x00411570: 0x006D41F0; 0x004115A0: 0x006D41F0.
- The 7 unused copies on top.
- 0x00463334 and 0x009E5290 could lose their local classes with one new declaration each in engine/CPersistContext.h and engine/CSymbolMap.h.
- The element types of the 28 iterator steps are not known.
- callkit.py counts 6 groups to look at. Five groups (six places) are calls in code without a row, behind the end of the row that the tool names, so no landed text names them: 0x0043035E and 0x00454358 (to 0x004302CD), 0x0067477B (to 0x00431606), 0x00454B08 (to 0x004543C6), 0x00517A64 (to 0x00516AF0), 0x009E6F4C (to 0x009E6A70). The sixth is the landed row 0x0098B390: it calls 0x0098DB20 `CIndexedArray<CCharString>::push_back` by the name `CIndexedCharStringArray::Add`; kit C_NR408_1 corrects it.
- stagecheck's "NEW 2" are the two copies in 0x00431606 that the row did not have at HEAD (homes 0x0042A990 and 0x0042AAB3); they are 2 of the 7 on top.
- 0x008330D0: the head comment gives the last parameter of `CThing::AddTC` 0x004C9D60 without its `const` (the PDBs and the declaration in the header have `const CTCParamsBase*`). It is so at HEAD; the code is right.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 50.
- Behaviour tests (`logs/kit_tests.log`): 50 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 50 rows pass, 0 stop.
- Call targets (step 4c): C_NR402_2: 383 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_NR402_2: 50 rows read, 68 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 50 row objects, 0 clashes; 16 new self names, 22 identical pick-any copies elsewhere, 1 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 2; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_NR402_2 renamed homes 15 call sites 61 groups to look at 6
- Local classes (`local_models.py`): 50 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 423 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): **stopped at step 5 and at step 6b.** Step 5 lists the 7 unused copies of DIFFCOPY_REF.tsv; harmless_copy.py of the gate allows each of them. Step 6b lists 1 unused outside copies (DIFFCOPY_OK.txt). Every other step is clean.
- **Selection change (step 7d).** 4 homes, 0x004302CD, 0x00431606, 0x004543C6, 0x00459E46, go from strong to pick-any: 3 template functions and members of class templates (0x004302CD, 0x00431606, 0x004543C6), 1 with the reason in HOME_CHANGE.tsv (0x00459E46).
- Full gate, all steps, on this stage: GATES_PASS on be03216f90 (`logs/land_check.log`).

## Landing

- Queue subject: land: 50 rows call and are called by their original names: the string to long map tree, 28 iterator steps, CWorldMap::GetNavigationSectionOffsetInFile and more, on shared headers and STLport templates (50 rows)
- Body: Work of the combined order (names and wrong copies). Rows with helper names or with classes of their own stand on the shared headers and on the shared STLport templates now, and callers use the name of the function that Fable.exe calls. The functions of the CCharString to long tree (insert_unique with and without a hint, _M_insert, insert_equal, the destructor) come from stlport/fable_map.h. 28 iterator steps call std::_Rb_global<bool>::_M_decrement 0x004294E2 and no longer a helper name. No function changes its bytes.
