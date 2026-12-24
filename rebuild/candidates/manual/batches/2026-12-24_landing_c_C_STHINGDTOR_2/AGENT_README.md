# C_STHINGDTOR_2: 130 rows get retail's deleting destructor of `CScriptThing` (second of two kits)

Account C kit (builder CB3), from the list of reader R5 for home 0x004AB170 (24 December). 130 landed rows, one `#define` more in each, and one test. No shared header, no compiler flag and no name changes.
Built with `respell_batch.py prep / build` (`--model`) at a375e809ec, gated at e98db457e6.

**Rows that are not the plain pattern.** 113 of the 130 rows get one line and nothing else: `#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31`, before the header. These 17 differ:

| Rows | What changes in the source |
|---|---|
| 0x00D6D670 0x00D706E0 0x00D732F0 0x00D76030 0x00E2EAC0 0x00E6AF20 0x00E8A2B0 0x00E9AEB0 0x00E9E420 0x00EC5010 0x00ED7320 0x00ED9790 0x00EDCB80 0x00EE1500 0x00F0C140 | `#define FABLE_RETAIL_CSCRIPTTHING_INLINE_ISALIVE` in place of the row's own body of `IsAlive` (one line goes). The first line is not needed here: their copy of the deleting destructor was right. 0x00D732F0 also gets a `// Leaf:` comment |
| 0x00E81D10 0x00EB1EC0 | the one line, and the full name in the `// Leaf:` comment |

One test changes: 0x00E25F70 (section 1, "Tests").

## 1. What changes, and why

**The deleting destructor (115 rows).** Fable.exe has one `??_GCScriptThing@@UAEPAXI@Z`, at 0x004AB170, 87 bytes long, with `~CScriptThing` written out in it. These rows only declared `~CScriptThing`, so the compiler gave their copy a call instead (30 bytes). The class table of `CScriptThing` in the same object refers to the copy, so it is used: a link that takes it gets a form that Fable.exe does not have for this function.
Each row sets `FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31`, a switch that `engine/CScriptThing.h` has already (46 landed rows used it before C_STHINGDTOR_1). It gives the destructor its empty body, `inline CScriptThing::~CScriptThing() {}`; the compiler adds the release of the counted pointer and the call of `~CBaseClass`.
All rows of both kits were compiled with this switch in the real build; the numbers below come from those objects. The other switch, `FABLE_RETAIL_CSCRIPTTHING_INLINE_DTOR`, also brings a copy constructor and an assignment, which these rows do not have in their text.

**`IsAlive` (15 rows: 0x00D6D670 0x00D706E0 0x00D732F0 0x00D76030 0x00E2EAC0 0x00E6AF20 0x00E8A2B0 0x00E9AEB0 0x00E9E420 0x00EC5010 0x00ED7320 0x00ED9790 0x00EDCB80 0x00EE1500 0x00F0C140).** These rows had a body of `CScriptThing::IsAlive` of their own. Its copy had other bytes than the landed function 0x004AB130. The body is gone, and `FABLE_RETAIL_CSCRIPTTHING_INLINE_ISALIVE` takes it from the shared header (landed with E2_STHINGBODY_1).

**Effect, measured on the objects before and after** (every section except debug data; `logs/*_COPIES.tsv` have one line per row, made by `logs/hdrcmp.py`):
- The copy of `??_GCScriptThing@@UAEPAXI@Z` equals Fable.exe at 0x004AB170 in all 115 rows; before, in none.
- `IsAlive`: 15 rows hold a copy equal to 0x004AB130.
- The row's own function: no difference in any row.
- The 115 objects also hold a copy of `??1CScriptThing@@UAE@XZ` now, because the destructor has a body. It is 66 bytes long and equals the landed function 0x004AA840.
- 0x00D76030 and 0x00E8A2B0 no longer hold copies of `CCountedPointer<CScriptThing>::operator->` and `IsNull`; only their own body of `IsAlive` used them.
- Nothing else differs.

**Tests.** These tests link the row's object and bound `~CScriptThing` to a stub. The object has its own copy of that destructor now, so the stub sits at `~CBaseClass`, which the copy calls, and checks that the handle was released first. What the tests check stays; each still fails when the reference count is broken on purpose.
- 0x00E25F70: "every CScriptThing temporary destroyed" and "Me's reference count balanced" stay as they were.

**Comments.** 3 rows also get a `// Leaf:` comment with the full name of their function. 0x00D732F0 0x00EB1EC0 had none. 0x00E81D10 had `// Leaf: ?Initialize@CFishCompOrganiser@@`. The names are the ones these functions are landed under; only a comment changes.

## 2. Evidence

- **Form of the function**: read from Fable.exe at 0x004AB170 (87 bytes) and 0x004AB130 (`IsAlive`); the landed rows and the copies in this kit equal it.
- **Checks before the gate**, with the kit applied at 69dd12de87: pre-check PASS; step 4: 130 of 130 rows; step 4c: 4,501 references, 0 BAD, 14 stand-in names as at HEAD; step 4d: 130 rows, 0 differ; step 6b: exit code 0, 0 clashes, 4 strong copies as at HEAD; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
- **Class tables**: gate step 6: 117 OK, 13 BETTER. BETTER means more slots right than before; what is still wrong was wrong before.
- **Behaviour tests**: `logs/kit_tests.log`: 130 rows, 0 not PASS.

## 3. Counts by list entry

- Full scan of used copies (reader R5, 24 December): home 0x004AB170: **115** of 328 used copies that differ from Fable.exe; home 0x004AB130: **15**.

## 4. Not checked, and left out

- The other copies of these objects that differ from their landed function are not part of this kit (section below).
- The order of functions in a linked image was not looked at.

## Copies that differ from their landed function at HEAD already

The kit changes none of these 91 copies. They come from classes in the rows that this kit does not touch; what they do differently was not run. 57 of them are used: a class table or a function of the same object refers to them, so they remain open work (last column). Nothing refers to the other 34.

| Copy | Landed function | Rows | Used (open work) in |
|---|---|---|---|
| `??0?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@QAE@ABVCCharString@@ABVCScriptGameResourceObjectScriptedThingBase@@@Z` | 0x00CD27C7 | 3: 0x00D6D670 0x00E25F70 0x00E9E420 | none |
| `??1?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@QAE@XZ` | 0x00CD27B4 | 4: 0x00D6D670 0x00E25F70 0x00E8A2B0 0x00E9E420 | 0x00D6D670 0x00E25F70 0x00E8A2B0 0x00E9E420 |
| `??1CScriptGameResourceObjectMovieBase@@UAE@XZ` | 0x006E7B80 | 9: 0x00D6D670 0x00D706E0 0x00E3BB70 0x00E3EB10 0x00E58D40 0x00E5B3B0 0x00E8A2B0 0x00E9AEB0 0x00ED5830 | 0x00D6D670 0x00D706E0 0x00E3BB70 0x00E3EB10 0x00E58D40 0x00E5B3B0 0x00ED5830 |
| `??4?$CCountedPointer@VCScriptThing@@@@QAEAAV0@ABV0@@Z` | 0x00704580 | 1: 0x00D6D670 | none |
| `??4CScriptThing@@QAEAAV0@ABV0@@Z` | 0x008AB980 | 1: 0x00D6D670 | none |
| `??A?$map@VCCharString@@VCScriptGameResourceObjectScriptedThingBase@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@4@@std@@QAEAAVCScriptGameResourceObjectScriptedThingBase@@ABVCCharString@@@Z` | 0x00CD3D2E | 3: 0x00D6D670 0x00E25F70 0x00E9E420 | 0x00D6D670 0x00E25F70 0x00E9E420 |
| `??R?$less@VCCharString@@@std@@QBE_NABVCCharString@@0@Z` | 0x0042AAB3 | 3: 0x00D6D670 0x00E25F70 0x00E9E420 | none |
| `??_GCScriptGameResourceObjectMovieBase@@UAEPAXI@Z` | 0x006E7BD0 | 9: 0x00D6D670 0x00D706E0 0x00E3BB70 0x00E3EB10 0x00E58D40 0x00E5B3B0 0x00E8A2B0 0x00E9AEB0 0x00ED5830 | 0x00D6D670 0x00D706E0 0x00E3BB70 0x00E3EB10 0x00E58D40 0x00E5B3B0 0x00E8A2B0 0x00E9AEB0 0x00ED5830 |
| `?ReleaseData@?$CCountedPointer@VCScriptGameResourceObjectScriptedThingBase@@@@QAEXXZ` | 0x007E70E0 | 5: 0x00D6D670 0x00E25F70 0x00E8A2B0 0x00E9E420 0x00ED5830 | none |
| `?_M_erase@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@3@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@2@@Z` | 0x00CD344A | 6: 0x00D6D670 0x00E25F70 0x00E27E90 0x00E8A2B0 0x00E9E420 0x00ED5830 | 0x00D6D670 0x00E25F70 0x00E27E90 0x00E8A2B0 0x00E9E420 0x00ED5830 |
| `?clear@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@3@@std@@QAEXXZ` | 0x00CD3699 | 6: 0x00D6D670 0x00E25F70 0x00E27E90 0x00E8A2B0 0x00E9E420 0x00ED5830 | none |
| `?insert@?$map@VCCharString@@VCScriptGameResourceObjectScriptedThingBase@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@4@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@2@@2@U32@ABU?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@2@@Z` | 0x00CD3CAE | 3: 0x00D6D670 0x00E25F70 0x00E9E420 | none |
| `??1CIsThingAlive@NScript@@UAE@XZ` | 0x00E241B0 | 1: 0x00D706E0 | 0x00D706E0 |
| `??_GCIsThingAlive@NScript@@UAEPAXI@Z` | 0x00CDF160 | 17: 0x00D706E0 0x00E25F70 0x00E27E90 0x00E3BB70 0x00E3EB10 0x00E58D40 0x00E5B3B0 0x00E6AF20 0x00E9E420 0x00EC5010 0x00EC8300 0x00ECF7F0 0x00ED7320 0x00ED9790 0x00EDCB80 0x00EE1500 0x00EE3140 | 0x00D706E0 0x00E25F70 0x00E27E90 0x00E3BB70 0x00E3EB10 0x00E58D40 0x00E5B3B0 0x00E6AF20 0x00E9E420 0x00EC5010 0x00EC8300 0x00ECF7F0 0x00ED7320 0x00ED9790 0x00EDCB80 0x00EE1500 0x00EE3140 |
| `??0CScriptGameResourceObjectMovieBase@@QAE@XZ` | 0x006E7B60 | 1: 0x00D732F0 | none |
| `??_GCScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z` | 0x007E7520 | 4: 0x00E27E90 0x00E3BB70 0x00E621F0 0x00ED5830 | 0x00E27E90 0x00E3BB70 0x00E621F0 0x00ED5830 |
| `??8?$CBasicString@D@@QBE_NPBD@Z` | 0x004115A0 | 6: 0x00E3BB70 0x00E3EB10 0x00E58D40 0x00E5B3B0 0x00ECF7F0 0x00F0C140 | none |
| `?_M_insert_overflow@?$vector@VCScriptThing@@V?$allocator@VCScriptThing@@@std@@@std@@IAEXPAVCScriptThing@@ABV3@ABU__false_type@2@I_N@Z` | 0x008AD5F0 | 1: 0x00E621F0 | 0x00E621F0 |
| `?erase@?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@QAEPAVCCharString@@PAV3@0@Z` | 0x0043336A | 1: 0x00E81D10 | 0x00E81D10 |
| `?resize@?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@QAEXI@Z` | 0x0049B760 | 1: 0x00E81D10 | none |
| `?resize@?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@QAEXIABVCCharString@@@Z` | 0x0043332C | 1: 0x00E81D10 | 0x00E81D10 |
| `?IsValid@CScriptGameResourceObjectScriptedThingBase@@QBE_NXZ` | 0x00CD23B9 | 1: 0x00EB3BA0 | 0x00EB3BA0 |
| `??BCDefString@@QBE?AVCCharString@@XZ` | 0x00415DD0 | 1: 0x00EC8300 | none |
| `??0?$CLevelScriptBase@VCQ_SunnyvaleMasterData@NScript@@@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z` | 0x00CDD160 | 1: 0x00EE41F0 | none |
| `??_GCV_TourGuideScript@NScript@@UAEPAXI@Z` | 0x00EE6C30 | 1: 0x00EE41F0 | 0x00EE41F0 |
| `??1?$vector@UTeleportData@CQ_AmbushTradersScript@NScript@@V?$allocator@UTeleportData@CQ_AmbushTradersScript@NScript@@@std@@@std@@QAE@XZ` | 0x00CDD0D0 | 1: 0x00F0C140 | 0x00F0C140 |

## Landing
- Queue subject: `land: 130 rows make retail's own deleting destructor of CScriptThing (C_STHINGDTOR_2)`
- Body: `Fable.exe has one deleting destructor of CScriptThing, with the destructor written out; the copies in our rows called it. 115 rows set a switch that engine/CScriptThing.h has already, and their copies equal 0x004AB170. 15 rows take IsAlive from the header in place of a body of their own. No own function changes a byte.`
