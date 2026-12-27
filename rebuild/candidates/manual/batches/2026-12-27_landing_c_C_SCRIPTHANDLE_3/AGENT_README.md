# C_SCRIPTHANDLE_3: five quest scripts and the resize of four script vectors on the shared headers, whole tables 0x0126008C, 0x01230BA0 and 0x01301C40, 17 rows

Account C link-first kit, from A's list of wrong and short class tables. No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

17 rows. 6 functions take another name; the others keep theirs and only call by better names. Shared headers: 2 edited, 0 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_SCRIPTHANDLE_3.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x00CDBF70 | `std::_Rb_tree_T_node0x24_00cdbf70::_Rb_tree_T_node0x24_00cdbf70(void)` | `std::map<CCharString, CScriptGameResourceObjectScriptedThingBase, std::less<CCharString>>::map<CCharString, CScriptGameResourceObjectScriptedThingBase, std::less<CChar...` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00F33D00 | `long CPersistContext_TransferableVectorOfSubComponents<CFireHeartPatternDef>::Size(void)` | `long CPersistContext_TransferableVectorOfSubComponents<CFireHeartPatternDef>::Size(void)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00F33D20 | `bool CPersistContext_TransferableVectorOfSubComponents<CFireHeartPatternDef>::AreDefaul...` | `bool CPersistContext_TransferableVectorOfSubComponents<CFireHeartPatternDef>::AreDefaultValsApplied(long)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00F33D40 | `void CPersistContext_TransferableVectorOfSubComponents<CFireHeartPatternDef>::SetDefaul...` | `void CPersistContext_TransferableVectorOfSubComponents<CFireHeartPatternDef>::SetDefaultValsApplied(long, bool)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00F33D70 | `void CPersistContext_TransferableVectorOfSubComponents<CFireHeartPatternDef>::Transfer(...` | `void CPersistContext_TransferableVectorOfSubComponents<CFireHeartPatternDef>::Transfer(CPersistContext &, long)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00F342B0 | `void CPersistContext_TransferableVectorOfSubComponents<CFireHeartPatternDef>::Resize(long)` | `void CPersistContext_TransferableVectorOfSubComponents<CFireHeartPatternDef>::Resize(long)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x0042D9E0 | `CDefClassBase::CDefClassBase(void)` | 0x00F342B0 |
| 0x006E7B80 | `CScriptGameResourceObjectMovieBase::~CScriptGameResourceObjectMovieBase(void)` | 0x00DDD030 |
| 0x007E72A0 | `CScriptGameResourceObjectScriptedThingBase::CScriptGameResourceObjectScriptedThingBase(void)` | 0x00DDD030 |
| 0x007E74D0 | `CScriptGameResourceObjectScriptedThingBase::~CScriptGameResourceObjectScriptedThingBase(void)` | 0x00DDD030, 0x00F14770 |
| 0x0099A430 | `CBaseObject::~CBaseObject(void)` | 0x00DDD030, 0x00F14770 |
| 0x00CD3D2E | `CScriptGameResourceObjectScriptedThingBase & std::map<CCharString, CScriptGameResourceObjectScriptedThingBase, std::l...` | 0x00DDD030 |
| 0x00CDBFB0 | `std::map<CCharString, CScriptGameResourceObjectScriptedThingBase, std::less<CCharString>>::~map<CCharString, CScriptG...` | 0x00DDD030 |
| 0x0126008C | `const CScriptGameResourceObjectBase::`vftable'` | 0x00DDD030, 0x00F14770 |

**Not a plain rename.** The rows had local models of CScriptGameResourceObjectScriptedThingBase, CScriptThing, CEntityScriptBase, CResource, CDefPointeeBase and CDefClassBase. From these came class tables with one slot (0x0126008C, 0x01230BA0), a made-up table name (`??_7CScriptGameResourceObjectBaseDtor@@6B@`) and public names for five functions that are private in the PDBs. A call through a missing slot would read the bytes behind the table. The kit has 17 rows.

**Class tables, slots before and after.** The length was read in Fable.exe. "Wrong slots" are the ones whose function has no home under the name in the table, or another home than Fable.exe's.

| Table | Class | Slots in Fable.exe | Slots at HEAD | Wrong slots at HEAD | Slots now | Wrong slots now | Rows |
|---|---|---|---|---|---|---|---|
| 0x01230BA0 | `CDefPointeeBase` | 10 | 1, 10 | 0 | 10 | 0 | 0x00F280A0 0x00F28810 0x00F2D6E0 0x00F342B0 0x00F34BF0 0x00F353F0 |
| 0x01238C8C | `CScriptThing` | 79 | 79 | 0 | 79 | 0 | 0x00F045E0 0x00F14770 |
| 0x0126008C | `CScriptGameResourceObjectBase` | 2 | 1, 2 | 0, 1 | 2 | 0 | 0x00DDD030 0x00E3E720 0x00E68B20 0x00F045E0 0x00F14770 |
| 0x01260EF4 | `CScriptGameResourceObjectMovieBase` | 2 | - | - | 2 | 0 | 0x00DDD030 |
| 0x0127094C | `CScriptGameResourceObjectScriptedThingBase` | 30 | 2, 27, 30 | 0 to 25 | 30 | 0 | 0x00DDD030 0x00E3E720 0x00E68B20 0x00F045E0 0x00F14770 |
| 0x012CCC50 | `CFireHeartPatternDef` | 25 | 1 | 0 | 25 | 0 | 0x00F342B0 |
| 0x01301C1C | `CPersistContext_TransferableVector<CDefString>` | 4 | 4 | 3 | 4 | 3 | 0x00F2D6E0 |
| 0x01301C40 | `CPersistContext_TransferableVectorOfSubComponents<CFireHeartPatternDef>` | 5 | 5 | 0 | 5 | 0 | 0x00F2D6E0 0x00F33B90 0x00F33D00 0x00F33D20 0x00F33D40 0x00F33D70 0x00F342B0 |
| 0x01301C54 | `CPersistContext_TransferableVectorOfSubComponents<CFeatDef>` | 5 | 5 | 1 | 5 | 1 | 0x00F2D6E0 |

**Renamed homes.** 6 homes change their name. All new names are in the PDBs.

| Row | Name before | Name now |
|---|---|---|
| 0x00F342B0 | `?Resize@?$CPersistContext_TransferableVectorOfSubComponents@VCFireHeartPatternDef@@@@UAEXJ@Z` | `?Resize@?$CPersistContext_TransferableVectorOfSubComponents@VCFireHeartPatternDef@@@@EAEXJ@Z` |
| 0x00F33D00 | `?Size@?$CPersistContext_TransferableVectorOfSubComponents@VCFireHeartPatternDef@@@@UAEJXZ` | `?Size@?$CPersistContext_TransferableVectorOfSubComponents@VCFireHeartPatternDef@@@@EAEJXZ` |
| 0x00F33D20 | `?AreDefaultValsApplied@?$CPersistContext_TransferableVectorOfSubComponents@VCFireHeartPatternDef@@@@UAE_NJ@Z` | `?AreDefaultValsApplied@?$CPersistContext_TransferableVectorOfSubComponents@VCFireHeartPatternDef@@@@EAE_NJ@Z` |
| 0x00F33D40 | `?SetDefaultValsApplied@?$CPersistContext_TransferableVectorOfSubComponents@VCFireHeartPatternDef@@@@UAEXJ_N@Z` | `?SetDefaultValsApplied@?$CPersistContext_TransferableVectorOfSubComponents@VCFireHeartPatternDef@@@@EAEXJ_N@Z` |
| 0x00F33D70 | `?Transfer@?$CPersistContext_TransferableVectorOfSubComponents@VCFireHeartPatternDef@@@@UAEXAAVCPersistContext@@J@Z` | `?Transfer@?$CPersistContext_TransferableVectorOfSubComponents@VCFireHeartPatternDef@@@@EAEXAAVCPersistContext@@J@Z` |
| 0x00CDBF70 | `??0_Rb_tree_T_node0x24_00cdbf70@std@@QAE@XZ` | `??0?$map@VCCharString@@VCScriptGameResourceObjectScriptedThingBase@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@4@@std@@QAE@XZ` |

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x00CDBF70 | CRetailAllocator CRetailCompare _Rb_tree_T_node0x24_00cdbf70 node | none |
| 0x00DDD030 | CBaseObject CBaseObjectDtor CCPPointerInfo CCharString CCountedPointerWords CCutsceneCastMap CEntityScriptBase CQ_PrisonRaceScript CQ_SunnyvaleMasterData CScriptGameResourceObjectBaseDtor CScriptGameResourceObjectMovieBase CScriptGameResourceObjectScriptedThingBase CScriptThing CScriptedThingStorage | none |
| 0x00E3E720 | CCharString CScriptBase CScriptGameResourceObjectBase CScriptGameResourceObjectScriptedThingBase CV_BordelloScript GameCalls | none |
| 0x00E68B20 | CBaseObject CCharString CScriptGameResourceObjectBase CScriptGameResourceObjectMovieBase CScriptGameResourceObjectScriptedThingBase CV_ChickenKickingScript _Rb_tree _Rb_tree_base _Rb_tree_node _Rb_tree_node_base _STLP_alloc_proxy _Select1st allocator less map pair | none |
| 0x00F045E0 | CArenaConvoyScript CBaseClass CBaseObject CCountBlock CCountedPointer CEntityScriptBase CGameScriptInterface CQ_AmbushTradersScript CScriptGameResourceObjectBase CScriptGameResourceObjectScriptedThingBase CScriptThing CScriptThingImp CScriptThingVector InlineCopy | none |
| 0x00F14770 | CBaseObject CBaseObjectDtor CCPPointerInfo CCharString CCountedPointer CQ_ArenaScript CScriptGameResourceObjectBaseDtor CScriptGameResourceObjectScriptedThingBase | none |
| 0x00F280A0 | CArenaWaveDef CDefClassBase CDefPointeeBase CResource allocator vector | none |
| 0x00F28810 | CDefClassBase CDefPointeeBase CHeroSoulsWaveDef CResource allocator vector | none |
| 0x00F33D00 | CFireHeartPatternDef CPersistContext_TransferableVectorOfSubComponents CPersistContext_TransferableVectorOfSubComponentsGenericType vector | none |
| 0x00F33D20 | CFireHeartPatternDef CPersistContext_TransferableVectorOfSubComponents CPersistContext_TransferableVectorOfSubComponentsGenericType vector | none |
| 0x00F33D40 | CFireHeartPatternDef CPersistContext_TransferableVectorOfSubComponents CPersistContext_TransferableVectorOfSubComponentsGenericType vector | none |
| 0x00F33D70 | CFireHeartPatternDef CPersistContext_TransferableVectorOfSubComponents CPersistContext_TransferableVectorOfSubComponentsGenericType vector | none |
| 0x00F342B0 | CDefClassBase CDefPointeeBase CFireHeartPatternDef CPersistContext_TransferableVectorOfSubComponents CPersistContext_TransferableVectorOfSubComponentsGenericType CResource _STLP_alloc_proxy _Vector_base allocator vector | none |
| 0x00F34BF0 | CArenaRoundDef CDefClassBase CDefPointeeBase CResource allocator vector | none |
| 0x00F353F0 | CDefClassBase CDefPointeeBase CHeroSoulsRoundDef CResource allocator vector | none |

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CFireHeartPatternDef.h | FABLE_RETAIL_CFIREHEARTPATTERNDEF_IMPLICIT_DTOR | leaves the destructor to the compiler. The class records of Ego_r.pdb and FableWin.pdb mark it as compiler-generated, and Fable.exe stores only the table of CDefPointeeBase before `~CResource` | 0x00F342B0 |
| engine/CQ_AmbushTradersScript.h | FABLE_RETAIL_CQ_AMBUSHTRADERSSCRIPT_SENTRY_CLASS | adds the nested class `CAT_Sentry` (Ego_r.pdb: 32 bytes), class table 0x012F7E30 | 0x00F045E0 |

**Five script rows.** 0x00DDD030, 0x00E3E720, 0x00E68B20, 0x00F045E0 and 0x00F14770 use engine/CScriptGameResourceObjectScriptedThingBase.h, engine/CGameScriptInterfaceBase.h and the headers of their script classes; no local class is left. No row has a compiler flag that it did not have at HEAD. The table 0x0126008C (CScriptGameResourceObjectBase) had one slot or a made-up name at HEAD and is whole now. The file of 0x00F045E0 has no `#pragma inline_depth` any more, so its "Revisit: inline-depth" line is gone. docs/pipeline/INLINE_DEPTH_REVISIT.md still lists the row.

**CAT_Sentry.** The member names and access letters come from Ego_r.pdb and FableWin.pdb: `?Main@...@@EAEXXZ`, `?Init@...@@EAEXXZ`, `?OnPersist@...@@EAEXAAVCPersistContext@@@Z` (private), `?GetParentScript@...@@UBEPAVCScriptBase@@XZ` (public const) and the static `Alloc`.

**Four vector resizes.** 0x00F28810, 0x00F280A0, 0x00F34BF0 and 0x00F353F0 are STLport's one-argument `resize` of stlport/fable_containers.h for the four classes; at HEAD each had a vector and four classes of its own. The table 0x01230BA0 (CDefPointeeBase) has its ten slots now, one at HEAD.

**The wrapper of CFireHeartPatternDef: five names change.** 0x00F342B0 `Resize`, 0x00F33D00 `Size`, 0x00F33D20 `AreDefaultValsApplied`, 0x00F33D40 `SetDefaultValsApplied` and 0x00F33D70 `Transfer` of `CPersistContext_TransferableVectorOfSubComponents<CFireHeartPatternDef>` are private in Ego_r.pdb, FableWin.pdb and Ego_d.pdb (`EAE`); the landed rows had them public (`UAE`). self_symbols.tsv, reloc_bindings.tsv and data_vas.tsv hold old spellings of this family. The file of 0x00F33D00 writes the class table 0x01301C40 and with it four of the functions; 0x00F33D20, 0x00F33D40 and 0x00F33D70 are rows that include it. `Resize` has a file of its own.

**Two rows more for the same name.** 0x00F33B90 (`CPersistContext::TransferVectorOfSubComponents<CFireHeartPatternDef>`) and 0x00F2D6E0 (`CScriptDef::Transfer`) wrote a copy of the wrapper's `Resize` into its class table, with other bytes than 0x00F342B0. At HEAD this was not seen, because the home had the public name. The other four functions of the wrapper have no such copy in any landed object. Each row gets one line that declares the function; 0x00F2D6E0 had such lines for CArenaRoundDef and CHeroSoulsRoundDef already.

**The constructor of the cast map.** 0x00DDD030 declares `std::map<CCharString, CScriptGameResourceObjectScriptedThingBase>::map()` and calls it at 0x00CDBF70, under the name that reloc_bindings.tsv has for that address (witness 0x00E0A820). At HEAD the row called it `?Construct@CCutsceneCastMap@@QAEXXZ`, and the destructor 0x00CDBFB0 `?Destroy@CCutsceneCastMap@@QAEXXZ`. No other landed source has these two names, so their lines in reloc_bindings.tsv (witness 0x00DDD030) have no user after the kit. The home row 0x00CDBF70 joins: it had a local tree class with a made-up name (`_Rb_tree_T_node0x24_00cdbf70`) and is now the default constructor of the shared map, in the form of the landed destructor 0x00CDBFB0. 0x00CDBF70 changes from a strong function to pick-any, as a member of a class template. 114 landed objects bring a copy of it: all 114 are equal to the home, 76 of them are used. The check of the call sites names 0x00D2988B as a caller without a landed row; it is the assigned tail of the landed row 0x00D29880, which calls 0x00CDBF70 at 0x00D29BDE under the same name.

**A fitted text in 0x00F342B0.** The row has its own specialization of `~_Vector_base` for `bool`, with the text of `allocator::deallocate` written in place: the same test and the same call, but not STLport's two steps. It is marked FITTED. Cures tried, own function in bytes of 114: the two-step body of the header 82; HEAD's one-step body (`deallocate(...)` without the first test) 82; the default constructor left to the compiler, as the class records have it, 45, and 68 together with the fitted body. In the short forms VC7.1 calls `~CFireHeartPatternDef` or the constructor where Fable.exe expands them.

**A table that is not right yet.** 0x012CCC50 (CFireHeartPatternDef) in the object of 0x00F342B0: slot 0 has the right name, but the copy of `??_GCFireHeartPatternDef` that it uses has 54 bytes and its home 0x00D34F60 has 30, because our copy expands the destructor that Fable.exe calls. It was the same at HEAD. The other rows do not have this copy.

**An unused copy.** With the shared header alone the object of 0x00E3E720 would have had a copy of `CCountedPointer<CScriptGameResourceObjectScriptedThingBase>::ReleaseData` in another order than its home 0x007E70E0. The row sets FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA, as the home does, and the copy is equal.

**Tests.** The test of 0x00F2D6E0 gets one more linker line: it gives the linker a stand-in for `Resize` of CFireHeartPatternDef. The row object no longer holds a copy of that function, only a reference from the class table, so without the line the test does not link; the function is not called in the test. 0x00CDBF70 has a new test that links the row object and checks the two words of the map and the head node; the old one tested a copy of the text. The other tests are as at HEAD.

**Comments.** The head comments of the changed rows name the shared headers now; lines about local models are gone.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse; better in 0x00DDD030, 0x00E3E720, 0x00E68B20, 0x00F045E0, 0x00F14770, 0x00F280A0, 0x00F28810, 0x00F342B0, 0x00F34BF0, 0x00F353F0; wrong as at HEAD in 0x00F2D6E0, 0x00F33B90.
- Slot names against the homes: all 506 slots of the 18 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (4 others, 0 slots without a row).
- Used copies that differ from their home, the same as at HEAD (open work):
  - 0x00F2D6E0: `?erase@?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@QAEPAVCCharString@@PAV3@0@Z` (home 0x0043336A, 104 bytes)
  - 0x00F2D6E0: `??$TransferVector@M@CPersistContext@@QAEXPBDAAV?$vector@MV?$allocator@M@std@@@std@@@Z` (home 0x00569FE0, 188 bytes)
  - 0x00F2D6E0: `??$TransferVector@J@CPersistContext@@QAEXPBDAAV?$vector@JV?$allocator@J@std@@@std@@@Z` (home 0x005815D6, 188 bytes)
  - 0x00F2D6E0: `?erase@?$vector@VCDefString@@V?$allocator@VCDefString@@@std@@@std@@QAEPAVCDefString@@PAV3@0@Z` (home 0x0046591D, 52 bytes)
  - 0x00F2D6E0: `??$TransferVectorOfSubComponents@VCFireHeartPatternDef@@@CPersistContext@@QAEXPBDAAV?$vector@VCFireHeartPatternDef@@V?$allocator@VCFireHeart` (home 0x00F33B90, 380 bytes)
  - 0x00F2D6E0: `?erase@?$vector@VCFireHeartPatternDef@@V?$allocator@VCFireHeartPatternDef@@@std@@@std@@QAEPAVCFireHeartPatternDef@@PAV3@0@Z` (home 0x00F33E50, 109 bytes)
  - 0x00F2D6E0: `??$TransferVectorOfSubComponents@VCFeatDef@@@CPersistContext@@QAEXPBDAAV?$vector@VCFeatDef@@V?$allocator@VCFeatDef@@@std@@@std@@@Z` (home 0x00F34330, 396 bytes)
  - 0x00F2D6E0: `?Resize@?$CPersistContext_TransferableVectorOfSubComponents@VCFeatDef@@@@EAEXJ@Z` (home 0x00F349B0, 45 bytes)
  - 0x00F2D6E0: `??$TransferVectorOfSubComponents@VCArenaRoundDef@@@CPersistContext@@QAEXPBDAAV?$vector@VCArenaRoundDef@@V?$allocator@VCArenaRoundDef@@@std@@` (home 0x00F349F0, 380 bytes)
  - 0x00F2D6E0: `??$TransferVectorOfSubComponents@VCHeroSoulsRoundDef@@@CPersistContext@@QAEXPBDAAV?$vector@VCHeroSoulsRoundDef@@V?$allocator@VCHeroSoulsRoun` (home 0x00F351F0, 380 bytes)
  - 0x00F342B0: `??_GCFireHeartPatternDef@@UAEPAXI@Z` (home 0x00D34F60, 54 bytes)
- Unused copies that differ from their home, the same as at HEAD: nothing in the object refers to them (open work):
  - `?clear@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@U?$_Select1st@U?$pair@$$CBVCCha` (home 0x00CD3699) in 0x00E3E720, 0x00E68B20
  - `?ReleaseData@?$CCountedPointer@VCScriptGameResourceObjectScriptedThingBase@@@@QAEXXZ` (home 0x007E70E0) in 0x00E68B20
  - `?clear@?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@QAEXXZ` (home 0x00485FE8) in 0x00F2D6E0
  - `??0CScriptDef@@QAE@XZ` (home 0x00F28F90) in 0x00F2D6E0

## 3. Open work

- Rows outside the kit that still call one of these functions by another name (target: rows): 0x006E7B80: 11 rows; 0x007E74D0: 0x00DC8C80, 0x00E0AD40, 0x00E1CFD0, 0x00EF3F00, 0x00EFC500, 0x00EFEB60; 0x0099A430: 19 rows; 0x00CD3D2E: 0x00E12F20, 0x00E1CD40, 0x00E292C0, 0x00F01480, 0x00F02210, 0x00F0BB10; 0x00CDBFB0: 0x00D0F640, 0x00D45060, 0x00E12F20, 0x00E1CD40, 0x00E292C0; 0x0126008C: 18 rows.
- Four slots of the object of 0x00F2D6E0 have another name than the home row, the same as at HEAD. The names in the tables have the private access of the PDBs. The homes are the ones to correct: 0x00F33470 and 0x00F334A0 are public in self_symbols.tsv, 0x00F334C0 is landed as `?_Umove_EWeaponClass@@...` where the table 0x01301C1C has `Resize` of `CPersistContext_TransferableVector<CDefString>`. 0x00F344F0 is landed as `Size` of `CPersistContext_TransferableVector<CFeatDef>`, the table 0x01301C54 of the sub-component wrapper has its own `Size` there.
- The class table 0x0126008C keeps two names in reloc_bindings.tsv: `??_7CScriptGameResourceObjectBase@@6B@` (witness 0x006E70A0, and two rows of this kit) and `??_7CScriptGameResourceObjectBaseDtor@@6B@` (witness 0x00CE15E0). Both stand at HEAD; the kit adds none and uses the first. The second comes from a local class in 0x00CE15E0, which is not in this kit. The naming tracker has the address as `split_fixable` before and after the kit.
- 0x012CCC50, slot 0, in the object of 0x00F342B0 (see "A table that is not right yet").
- 0x00F342B0 has a fitted text (see "A fitted text").
- Eighteen more script rows with the short tables 0x0126008C and 0x0127094C wait. Their own functions are equal on the shared headers, but each would bring at least one used copy that is wrong and that HEAD does not have, in fifteen of them the movie handle's `??_G` 0x006E7BD0.
- 0x00D29DB0, 0x00D2A180 and 0x00EF3F00 are equal on the shared headers only with a hidden inliner flag, and 0x00EFF930 was not solved in this kit. These four and 0x00CE15E0 are worked on elsewhere.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 17.
- Behaviour tests (`logs/kit_tests.log`): 17 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 17 rows pass, 0 stop.
- Call targets (step 4c): C_SCRIPTHANDLE_3: 2563 references, 0 BAD, 0 BAD VALUE, 6 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_SCRIPTHANDLE_3: 17 rows read, 968 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 17 row objects, 0 clashes; 12 new self names, 128 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_SCRIPTHANDLE_3 renamed homes 12 call sites 209 groups to look at 1
- Local classes (`local_models.py`): 17 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 1505 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** 1 homes, 0x00CDBF70, go from strong to pick-any: 1 template function or member of a class template (0x00CDBF70).
- Full gate, all steps, on this stage: GATES_PASS on 8dcdab5639 (`logs/land_check.log`).

## Landing

- Queue subject: land: five NScript rows, four vector resizes and the sub-component wrapper of CFireHeartPatternDef use the shared headers and write whole class tables (17 rows)
- Body: CPrisonRaceWarden::Main (0x00DDD030), CV_BordelloScript::PlayCutscene (0x00E3E720), CV_ChickenKickingScript::PlayCutscene (0x00E68B20), CAT_Sentry::Main (0x00F045E0) and CCham::Main (0x00F14770) had local models of the script handles, the game interface and the script classes. The resizes of vector<CHeroSoulsWaveDef>, vector<CArenaWaveDef>, vector<CArenaRoundDef> and vector<CHeroSoulsRoundDef> and the wrapper of vector<CFireHeartPatternDef> had local models of the definition classes. All use the shared headers now. The five wrapper functions take the private names of the PDBs.
