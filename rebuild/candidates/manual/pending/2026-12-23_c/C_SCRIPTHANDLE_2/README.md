# C_SCRIPTHANDLE_2: 33 cut-scene rows make Fable.exe's own deleting destructor of the scripted-thing handle

Account C kit, made on C's second machine, from the list of wrong class tables (group SCRIPT, 2026-12-27). 33 rows, one switch line out of each, one or two in. No shared header changes, no flag, no name changes. No home changes its selection (strong or pick-any). No own function changes a byte. Built with VC7.1 RTM (cl 13.10.3077) at 3d00c2471a, gated at f37925e049.

**On top: what needs reading**

- **The kit corrects tables and copies; it cures no fault in behaviour.** HEAD's object of 0x00D647F0 passes the new test too once a destructor of the handle is supplied from another object.
- **Out in every row:** `FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR`, as in C_SCRIPTHANDLE_1.
- **In: scaffolding, not retail (declared only).** `FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY` in all 33 rows (`_M_erase` of the cast map, home 0x00CD344A); `FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY` as well in 0x00D13580 0x00D19BD0 0x00D1A740 0x00D1B200 0x00D22F30 0x00E55CE0 (`operator[]`, home 0x00CD3D2E). Both switches are in stlport/fable_map.h already; a comment at the switch says so in every row.
- **The switches act on every map of a file.** 0x00E55CE0, 0x00EB9980 and 0x00F0FB70 also hold a `map<CCharString, CCharString>`: its `_M_erase` (home 0x009AA830) is declared only there too, and in 0x00E55CE0 its `operator[]` (home 0x009AC700). Fable.exe refers to both homes: each of the three functions calls the map's destructor 0x009AC310 (2, 8 and 3 times), which calls 0x009AA830 and stays in the object, and calls 0x009AC700 (3, 9 and 38 times).
- **0x00E55CE0 no longer writes the class table 0x0127094C** (one line in VT_GONE.tsv); the landed 0x007E72A0 writes it whole.
- **13 rows keep another wrong table, and 9 more have a wrong copy behind a right name,** as at HEAD (section 3).
- **Two tests change**: 0x00D647F0 (new) and 0x00D1A740 (section 2).

## 1. What changes, and why

**Problem.** The class table of `CScriptGameResourceObjectScriptedThingBase` (0x0127094C) is pick-any, and so is the deleting destructor in its slot 0. Fable.exe has that function at 0x007E7520, 87 bytes, with the destructor expanded in it. The copies in these objects had 30 bytes and called the destructor, because the rows declared the destructor only.

**Why these rows were left out of C_SCRIPTHANDLE_1.** They hold a map of handles. With the destructor visible the compiler expands it in the map's `_M_erase` and in the destructor of the map's pair as well, and those copies differ from their homes 0x00CD344A and 0x00CD27B4.

**Why the natural template does not give the homes' form.** 0x00CD344A and 0x00CD3D2E are compiled for size in Fable.exe, with calls of the handle's destructor; these script rows are compiled for speed. No copy from such a file can equal them.

**Cure.** The two functions are declared only, so the object refers to the home. fable_map.h says of the switch: "leaves _M_erase declared but not defined in the TU, so the TU references the owner row's COMDAT instead of emitting its own pick-any copy ... retail calls it out of line there". It was made for this map and other landed cut-scene rows have it. The pair's destructor is no longer written either.

**Fable.exe refers to the homes too.** Each of the 33 functions calls the map's destructor 0x00CDBFB0 directly (1 to 20 times), and that one calls 0x00CD344A; its copy stays in all 33 objects. Each function calls 0x00CD3D2E directly (1 to 16 times). No row's own function calls 0x00CD344A itself.

## 2. Evidence

- **Per object, before the build:** own functions equal in 33 of 33; the handle's deleting destructor now equals 0x007E7520 in 32 (0x00E55CE0 has none); no copy that differs from its home is new or changed. Used copies that differ: 105 at HEAD, 36 now, in those 32 rows. Counted by comparing every function of the object that has a home in the address list with the bytes and call targets of that home (own script, not usedcopies.py); a copy whose name has no home there is not counted, so the numbers are lower bounds.
- Every call and data target compared with the names of their homes: 537 functions, 0 new wrong names, 8 as at HEAD (all eight the no-argument constructor of the map, 0x00CDBF70). 2,274 symbols that stand in both objects keep their selection.
- **Tests.** 31 rows keep their landed test, which is a model of the function.
  - 0x00D647F0 has a new one that runs the row's own function: a run in which every round is won, one with wrong weapons, slow starts and no health left, and every way out. It checks both cast maps, every handle, string, timer and pause, and the handle's deleting destructor through slot 0 of the class table in the row's object. The map's constructor, `operator[]` and `_M_erase` are stand-ins.
  - It passes with the new object. HEAD's object does not link with it, only because that object has no destructor of the handle; the behaviour is the same.
  - Control: each of the 147 conditional jumps of the function was turned round, one at a time; the test notices 143. Not covered: 0x00D64DBF, 0x00D65780 and 0x00D660D0 (the sign of `rand() % 2`, which a `rand()` that is never negative cannot reach) and 0x00D65DEC (one way out).
  - 0x00D1A740 used the map functions of the row's object; its landed test gets stand-ins for `operator[]` and `_M_erase`, and one more check: every node of the cast map is freed.
- Defined twice in a link: one name, `??0TeleportData@CQ_AmbushTradersScript@NScript@@QAE@XZ` in 0x00F0D630 against its strong home 0x00F0D470, at HEAD already. The kit does not touch it.

## 3. Counts by list entry

- **11 rows have every class table right now,** the names of all slots and the functions behind them: 0x00D647F0 0x00DA91A0 0x00DB86B0 0x00DBCD60 0x00DCA6D0 0x00DCFA60 0x00DD9520 0x00DD9A50 0x00E0B160 0x00E46D30 0x00E57E60
- **9 rows have the right name in every slot, but behind one table a copy still differs from its home,** as at HEAD:
  - 0x00D973D0 0x00E26E30 0x00E7C8E0 0x00E8DFA0: `??_GCIsThingAlive` (home 0x00CDF160), slot 0 of the predicate's table.
  - 0x00D9A190 0x00DC27C0 0x00E07640 0x00E13F10 0x00E55CE0: `~CSpawnedFuncBase` (home 0x00CDD4C0). The deleting destructor in slot 0 of the row's `CSpawnedFunc` table calls it; that function itself equals its home.
  - 0x00E07640 also: `SuspendableProcess` of `CSpawnedFunc1<CQ_TraderEscortScript, CScriptThing>` (home 0x00E05130), a slot of that table.
  - Counted with `uc_count.py`, which compares every copy with its home.
- **12 rows still write the table of `CScriptGameResourceObjectMovieBase` (0x01260EF4) wrong in slot 0**, word for word as at HEAD: 0x00D13580 0x00D19BD0 0x00D1A740 0x00D1B200 0x00D22F30 0x00E18630 0x00E19D80 0x00E90BE0 0x00EA2720 0x00EB9980 0x00ED5830 0x00F0FB70
- **0x00F0D630 still writes a wrong table of `CScriptThing`**, word for word as at HEAD.

## 4. Not checked, and left out

- `clear` of the map (51 bytes, home 0x00CD3699 with 41) stays as at HEAD.
- 0x00DFB320, 0x00D1E3E0 and 0x00DA9C70 need the shared headers and follow in a kit of their own.
- 12 rows keep the destructor switch, because without it their own function changes; C_SCRIPTHANDLE_1 names them.
- The resting drafts C_SPAWNEDHDR_2, _3 and _4 have ten of these rows with one other line (`FABLE_RETAIL_CSPAWNEDFUNCBASE_PREDICATE_DTOR_DECL_ONLY`, home 0x00CDD4C0). It is not taken here.
- The order of functions in a linked image.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

The kit changes none of these 110 copies. They come from classes in the rows that this kit does not touch; what they do differently was not run. 37 of them are used: a class table or a function of the same object refers to them, so they remain open work (last column). Nothing refers to the other 73.

| Copy | Landed function | Rows | Used (open work) in |
|---|---|---|---|
| `??1CScriptGameResourceObjectMovieBase@@UAE@XZ` | 0x006E7B80 | 12: 0x00D13580 0x00D19BD0 0x00D1A740 0x00D1B200 0x00D22F30 0x00E18630 0x00E19D80 0x00E90BE0 0x00EA2720 0x00EB9980 0x00ED5830 0x00F0FB70 | 0x00E19D80 0x00E90BE0 0x00EB9980 0x00ED5830 0x00F0FB70 |
| `??1CSpawnedFuncBase@@UAE@XZ` | 0x00CDD4C0 | 10: 0x00D13580 0x00D9A190 0x00DC27C0 0x00E07640 0x00E13F10 0x00E18630 0x00E55CE0 0x00EB9980 0x00F0D630 0x00F0FB70 | 0x00D13580 0x00D9A190 0x00DC27C0 0x00E07640 0x00E13F10 0x00E18630 0x00E55CE0 0x00EB9980 0x00F0D630 0x00F0FB70 |
| `??4CScriptGameResourceObjectScriptedThingBase@@QAEAAV0@ABV0@@Z` | 0x008ABD10 | 5: 0x00D13580 0x00D19BD0 0x00D1A740 0x00D1B200 0x00D22F30 | none |
| `??8?$CBasicString@D@@QBE_NPBD@Z` | 0x004115A0 | 7: 0x00D13580 0x00E07640 0x00E46D30 0x00E7C8E0 0x00EB9980 0x00F0D630 0x00F0FB70 | none |
| `??_GCScriptGameResourceObjectMovieBase@@UAEPAXI@Z` | 0x006E7BD0 | 12: 0x00D13580 0x00D19BD0 0x00D1A740 0x00D1B200 0x00D22F30 0x00E18630 0x00E19D80 0x00E90BE0 0x00EA2720 0x00EB9980 0x00ED5830 0x00F0FB70 | 0x00D13580 0x00D19BD0 0x00D1A740 0x00D1B200 0x00D22F30 0x00E18630 0x00E19D80 0x00E90BE0 0x00EA2720 0x00EB9980 0x00ED5830 0x00F0FB70 |
| `?clear@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@3@@std@@QAEXXZ` | 0x00CD3699 | 33: 0x00D13580 0x00D19BD0 0x00D1A740 0x00D1B200 0x00D22F30 0x00D647F0 0x00D973D0 0x00D9A190 0x00DA91A0 0x00DB86B0 0x00DBCD60 0x00DC27C0 0x00DCA6D0 0x00DCFA60 0x00DD9520 0x00DD9A50 0x00E07640 0x00E0B160 0x00E13F10 0x00E18630 0x00E19D80 0x00E26E30 0x00E46D30 0x00E55CE0 0x00E57E60 0x00E7C8E0 0x00E8DFA0 0x00E90BE0 0x00EA2720 0x00EB9980 0x00ED5830 0x00F0D630 0x00F0FB70 | none |
| `??1CIsThingAlive@NScript@@UAE@XZ` | 0x00E241B0 | 6: 0x00D19BD0 0x00D1A740 0x00D1B200 0x00D973D0 0x00DA91A0 0x00E07640 | 0x00D973D0 |
| `??1CIsThingConscious@NScript@@UAE@XZ` | 0x00EF7AB0 | 6: 0x00D22F30 0x00D647F0 0x00DB86B0 0x00DBCD60 0x00DCA6D0 0x00E19D80 | none |
| `??_GCIsThingAlive@NScript@@UAEPAXI@Z` | 0x00CDF160 | 7: 0x00D973D0 0x00E26E30 0x00E7C8E0 0x00E8DFA0 0x00E90BE0 0x00EB9980 0x00F0D630 | 0x00D973D0 0x00E26E30 0x00E7C8E0 0x00E8DFA0 0x00E90BE0 0x00EB9980 0x00F0D630 |
| `?ReleaseData@?$CCountedPointer@VCScriptGameResourceObjectScriptedThingBase@@@@QAEXXZ` | 0x007E70E0 | 8: 0x00D973D0 0x00E07640 0x00E18630 0x00E19D80 0x00E26E30 0x00EA2720 0x00EB9980 0x00ED5830 | none |
| `?IsAlive@CScriptThing@@UBE_NXZ` | 0x004AB130 | 1: 0x00DD9520 | none |
| `?SuspendableProcess@?$CSpawnedFunc1@VCQ_TraderEscortScript@NScript@@VCScriptThing@@@@UAEXXZ` | 0x00E05130 | 1: 0x00E07640 | 0x00E07640 |
| `??BCDefString@@QBE?AVCCharString@@XZ` | 0x00415DD0 | 1: 0x00F0D630 | none |
| `??_GCScriptThing@@UAEPAXI@Z` | 0x004AB170 | 1: 0x00F0D630 | 0x00F0D630 |

## Landing
- Queue subject: `land: 33 cut-scene rows make retail's own deleting destructor of the scripted-thing handle (C_SCRIPTHANDLE_2)`
- Body: `The rows no longer declare the destructor of the scripted-thing handle only; the cast map's _M_erase and operator[], compiled for size in Fable.exe, are declared only and come from their own rows.`
