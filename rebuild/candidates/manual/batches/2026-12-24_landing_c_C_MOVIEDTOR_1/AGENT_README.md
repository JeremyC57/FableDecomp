# C_MOVIEDTOR_1: 22 script rows no longer hide the destructor of the movie pointer

Account C kit (builder CB3). 22 landed rows, one line less in each; no shared header, no switch, no compiler flag and no name changes.
Built with `respell_batch.py prep / build` (`--model`) at 95938bfc1c, gated at 246123ec6f.

## 1. What changes, and why

Each row had the line `template<> CCountedPointer<CScriptGameResourceObjectMovieBase>::~CCountedPointer();`. It declares the pointer's destructor (0x006E7AB0) without a body, so that the compiler has to call it. The line goes.
In 0x00D52E90, 0x00E2FF00, 0x00E6BC50, 0x00E84B80 and 0x00EB7B00 the forward declaration `class CScriptGameResourceObjectMovieBase;` directly above it goes too; it was there for that line only, and the header after it declares the class.

**Why the line was there.** Retail's quest scripts destroy a movie object in three ways: the whole destructor written out in place, written out with a call to the pointer's destructor 0x006E7AB0, or a call to the movie destructor 0x006E7B80. The line forces the
second form where VC7.1 would choose the first. It is needed in the rows whose own function has that form.

**Why these 22 rows do not need it.** Their own functions only call the movie destructor 0x006E7B80 (read from Fable.exe through the call census: each calls 0x006E7B80, none calls 0x006E7AB0). VC7.1 makes the same choice without the line.

**What was wrong with it.** The object of each row also holds copies of the class's other functions, and with the line these came out in a form that Fable.exe does not have:

| Function | Home | With the line | Without |
|---|---|---|---|
| `??1CScriptGameResourceObjectMovieBase@@UAE@XZ` | 0x006E7B80 | 25 bytes, calls 0x006E7AB0 | equals Fable.exe (66 bytes, the pointer's release in place) |
| `??_GCScriptGameResourceObjectMovieBase@@UAEPAXI@Z` | 0x006E7BD0 | 46 bytes, calls 0x006E7AB0 | equals Fable.exe |
| `??1?$CCountedPointer@VCScriptGameResourceObjectMovieBase@@@@QAE@XZ` | 0x006E7AB0 | no copy | a copy that equals Fable.exe |

The first two are used in the object: the row's own function calls the first, and the second stands in slot 0 of the class table. (0x00EB7B00 has no class table and no copy of the second.)

**Effect, measured on the objects before and after** (every section except debug data):
- `??1CScriptGameResourceObjectMovieBase@@UAE@XZ` changed in 22 rows, `??_GCScriptGameResourceObjectMovieBase@@UAEPAXI@Z` in 21 (0x00EB7B00 has none), both as in the table above.
- `??1?$CCountedPointer@VCScriptGameResourceObjectMovieBase@@@@QAE@XZ` came in 22 rows; `?ReleaseData@?$CCountedPointer@VCScriptGameResourceObjectMovieBase@@@@QAEXXZ` in one (0x00EC68A0; nothing refers to it, and it has no function of its own in Fable.exe).
- Nothing else changed: the rows' own functions, class tables and constants are the same bytes with the same names. Changed lines, all of them: 22 lines with the declaration and 5 forward declarations removed.

## 2. Evidence

- **Copies**: gate step 5 (`pk_all`) compares every copy with its home; run before the gate: 22 rows, 0 findings. Trial on all rows before the build: own function the same in 22 of 22, all copies in the table equal in 22 of 22.
- **Gate steps run before the gate**, with the kit applied at 3566f47b8c: pre-check PASS; step 4: 22 of 22 rows; step 4c: 4,886 references, 0 BAD; step 4d: 22 rows, 0 differ; step 6b: exit code 0, 0 clashes; no selection changes.
- **Class tables**: gate step 6: 20 OK, 2 BETTER. BETTER means that a slot was wrong before and still is: slot 0 of `CScriptThing` in 0x00DB2B10 (`??_GCScriptThing`, open work, C_STHINGDTOR_1) and slot 0 of `CScriptGameResourceObjectScriptedThingBase` in 0x00EA0090
- **Behaviour tests**: `logs/kit_tests.log`: 22 rows, 0 not PASS.

## 3. Counts by list entry

- `name_risk/research/used_copies/USED_COPIES.tsv`, home 0x006E7B80: **22** of 111 used copies that Fable.exe does not have.

## 4. Not checked, and left out

- 0x00DE8370 has the same wrong copy but not this line; its flags (`/d2inlS13 /d2inlT29`) give it. It stays open.
- 88 more rows have the wrong copy and call both 0x006E7B80 and 0x006E7AB0 in their own function. There the own function changes without the line. They stay open.
- The copies below that something in their object refers to stay as at HEAD; the kits that take them are C_STHINGDTOR_1 (`??_GCScriptThing`) and C_SPAWNEDHDR_1 (`~CSpawnedFuncBase`), the others have no kit yet.
- The order of functions in a linked image was not looked at.

## Copies that differ from their landed function at HEAD already

The kit changes none of these 38 copies. They come from classes in the rows that this kit does not touch; what they do differently was not run.

| Copy | Landed function | Rows | Used (open work) in |
|---|---|---|---|
| `??0?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@QAE@ABVCCharString@@ABVCScriptGameResourceObjectScriptedThingBase@@@Z` | 0x00CD27C7 | 1: 0x00D52E90 | none |
| `??1?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@QAE@XZ` | 0x00CD27B4 | 2: 0x00D52E90 0x00E6BC50 | 0x00D52E90 0x00E6BC50 |
| `??4CScriptThing@@QAEAAV0@ABV0@@Z` | 0x008AB980 | 2: 0x00D52E90 0x00E2FF00 | none |
| `??A?$map@VCCharString@@VCScriptGameResourceObjectScriptedThingBase@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@4@@std@@QAEAAVCScriptGameResourceObjectScriptedThingBase@@ABVCCharString@@@Z` | 0x00CD3D2E | 1: 0x00D52E90 | 0x00D52E90 |
| `??R?$less@VCCharString@@@std@@QBE_NABVCCharString@@0@Z` | 0x0042AAB3 | 1: 0x00D52E90 | none |
| `?ReleaseData@?$CCountedPointer@VCScriptGameResourceObjectScriptedThingBase@@@@QAEXXZ` | 0x007E70E0 | 2: 0x00D52E90 0x00E6BC50 | none |
| `?_M_erase@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@3@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@2@@Z` | 0x00CD344A | 2: 0x00D52E90 0x00E6BC50 | 0x00D52E90 0x00E6BC50 |
| `?clear@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@3@@std@@QAEXXZ` | 0x00CD3699 | 2: 0x00D52E90 0x00E6BC50 | none |
| `?insert@?$map@VCCharString@@VCScriptGameResourceObjectScriptedThingBase@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@4@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@2@@2@U32@ABU?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@2@@Z` | 0x00CD3CAE | 1: 0x00D52E90 | none |
| `??1CIsThingAlive@NScript@@UAE@XZ` | 0x00E241B0 | 1: 0x00D7E0C0 | none |
| `??1CIsThingConscious@NScript@@UAE@XZ` | 0x00EF7AB0 | 3: 0x00DAF080 0x00DB09E0 0x00DB2B10 | 0x00DAF080 |
| `??8?$CBasicString@D@@QBE_NPBD@Z` | 0x004115A0 | 3: 0x00DAF080 0x00E8BEF0 0x00EA0090 | none |
| `??_GCIsThingConscious@NScript@@UAEPAXI@Z` | 0x00CDDB10 | 1: 0x00DAF080 | 0x00DAF080 |
| `??_GCScriptThing@@UAEPAXI@Z` | 0x004AB170 | 1: 0x00DB2B10 | 0x00DB2B10 |
| `??1CSpawnedFuncBase@@UAE@XZ` | 0x00CDD4C0 | 2: 0x00E2FF00 0x00E84B80 | 0x00E2FF00 0x00E84B80 |
| `?IsAlive@CScriptThing@@UBE_NXZ` | 0x004AB130 | 1: 0x00E2FF00 | 0x00E2FF00 |
| `??_GCIsThingAlive@NScript@@UAEPAXI@Z` | 0x00CDF160 | 8: 0x00E740C0 0x00E84B80 0x00E8BEF0 0x00EA0090 0x00EB7B00 0x00EC68A0 0x00EC9D30 0x00ECB0E0 | 0x00E740C0 0x00E84B80 0x00E8BEF0 0x00EA0090 0x00EB7B00 0x00EC68A0 0x00EC9D30 0x00ECB0E0 |
| `??_GCScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z` | 0x007E7520 | 1: 0x00EA0090 | 0x00EA0090 |
| `??BCDefString@@QBE?AVCCharString@@XZ` | 0x00415DD0 | 3: 0x00EC68A0 0x00EC9D30 0x00ECB0E0 | none |

## Landing
- Queue subject: `land: 22 script rows make retail's own copies of the movie destructor (C_MOVIEDTOR_1)`
- Body: `The rows declared the destructor of the movie pointer without a body, so their copies of ~CScriptGameResourceObjectMovieBase and its deleting destructor called it, which retail's do not. Their own functions never needed the line. It goes; the copies equal Fable.exe at 0x006E7B80, 0x006E7BD0 and 0x006E7AB0, and no own function changes.`
