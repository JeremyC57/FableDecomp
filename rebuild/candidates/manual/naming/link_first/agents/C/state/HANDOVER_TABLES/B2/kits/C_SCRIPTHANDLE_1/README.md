# C_SCRIPTHANDLE_1: 38 script rows make Fable.exe's own deleting destructor of the scripted-thing handle

Account C kit, made on C's second machine, from the list of wrong class tables (group SCRIPT, 2026-12-27). 38 rows, one line out of each. No shared header, no flag, no name changes. No home changes its selection (strong or pick-any). No own function changes a byte. Built with VC7.1 RTM (cl 13.10.3077) at d95f2532d1, gated at 9205671442.

**On top: what needs reading**

- **The edit is one line out per row**: `#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR`. In 0x00EEA020 and 0x00EEA7C0 a comment that named the switch changes too, in 0x00D43190 and 0x00CFCCA0 the words "out of line" beside the header.
- **Each object gains one copy**, `??1CScriptGameResourceObjectScriptedThingBase@@UAE@XZ`, equal to its home 0x007E74D0 (66 bytes). Home and copy are pick-any.
- **16 rows keep a wrong movie table**, as at HEAD (section 3).
- **The kit corrects tables and copies; it cures no fault in behaviour.** HEAD's object of 0x00D43190 passes the new test too once a destructor of the handle is supplied from another object.
- **Two tests change**: 0x00D43190 (new) and 0x00DDC980 (section 2).

## 1. What changes, and why

**Problem.** The class table of `CScriptGameResourceObjectScriptedThingBase` (0x0127094C) is pick-any, and so is the deleting destructor in its slot 0. Fable.exe has that function at 0x007E7520, 87 bytes, with the destructor expanded in it. The copies in these 38 objects had 30 bytes and called the destructor. A link that takes one of them gets a function that Fable.exe does not have.

**Cause.** The rows call the destructor 0x007E74D0 in their own function, so they set a switch that only declares it. But then the compiler cannot expand it in the deleting destructor either.

**Cure.** The switch is not needed in these rows. The destructor is made by the compiler (as in Fable.exe, where it has no text of its own); VC7.1 calls it in the row's function and expands it in the deleting destructor by its own choice.

## 2. Evidence

- **Effect per object, measured before and after:** two functions change: the deleting destructor now equals 0x007E7520, and the destructor 0x007E74D0 comes with it. Nothing else changes; the own function is the same byte for byte in all 38.
- **Where Fable.exe calls and expands it.** Between 0x00CD4000 and 0x00F40000 (all scripts are one object in FableWin.pdb, `register_scripts.obj`) 428 functions call 0x007E74D0 and 72 expand it, 62 of them do both. So the script file had the destructor to expand; it was not declared only.
- **Tests.** 36 rows keep their landed test, which is a model of the function. 0x00D43190 has a new one: it runs the row's own function with every way out, and the deleting destructor through slot 0 of the class table in the row's object, with and without freeing the memory, for a handle without a counted block, as the last owner and as one of two. It passes with the new object and does not link with HEAD's, which has no destructor. As a control each of the six conditional jumps of the function was turned round, one at a time; the test notices all. 0x00DDC980 had a stand-in for the handle's destructor; the object has the real one now, so the test watches the call of `~CBaseObject` on the handle and checks that the pointer member is empty.
- Before the build: own functions equal in 38 of 38 rows; every call and data target compared with the names of their homes: 491 functions, 0 new wrong names; 1,803 symbols that stand in both objects keep their selection.
- Defined twice in a link: one name, `?GetGoldCost@CBodyGuard@CV_BodyGuardScript@NScript@@AAEJXZ` in 0x00E621F0 against its strong home 0x00E5FC70, as at HEAD. The kit does not touch it.

## 3. Counts by list entry

No line of the list closes: other rows still write the table 0x0127094C wrong.

- **22 rows have every class table right now:** 0x00CFCCA0 0x00D1EB80 0x00D43190 0x00D82640 0x00DC7490 0x00DD3B80 0x00DDC980 0x00DEB280 0x00DFE0F0 0x00E0F8A0 0x00E10E60 0x00E11670 0x00E33EA0 0x00E4B5B0 0x00E621F0 0x00EA0090 0x00EC5DE0 0x00ECCAD0 0x00EE95C0 0x00EEA7C0 0x00EEDC20 0x00F063B0
- **16 rows still write the table of `CScriptGameResourceObjectMovieBase` (0x01260EF4) wrong in slot 0**, 46 bytes for the home 0x006E7BD0, word for word as at HEAD: 0x00D17F20 0x00D18DF0 0x00D7B510 0x00DF5000 0x00E06440 0x00E3BB70 0x00E44EA0 0x00EA8F40 0x00EAAFE0 0x00EABB30 0x00EAC5B0 0x00EACF00 0x00EADBB0 0x00EEA020 0x00EEA460 0x00EFDC40

## 4. Not checked, and left out

- **33 rows of the same kind are left out.** Without the switch their handle table is right too, but their copies of functions of `map<CCharString, CScriptGameResourceObjectScriptedThingBase>` change and differ from their homes: `_M_erase` (home 0x00CD344A) and the destructor of its pair (home 0x00CD27B4) in all 33, `operator[]` (home 0x00CD3D2E) as well in 0x00D13580 0x00D19BD0 0x00D1A740 0x00D1B200 0x00D22F30 0x00E55CE0. They follow in C_SCRIPTHANDLE_2, where these functions are declared only, as other landed rows have them: 0x00D13580 0x00D19BD0 0x00D1A740 0x00D1B200 0x00D22F30 0x00D647F0 0x00D973D0 0x00D9A190 0x00DA91A0 0x00DB86B0 0x00DBCD60 0x00DC27C0 0x00DCA6D0 0x00DCFA60 0x00DD9520 0x00DD9A50 0x00E07640 0x00E0B160 0x00E13F10 0x00E18630 0x00E19D80 0x00E26E30 0x00E46D30 0x00E55CE0 0x00E57E60 0x00E7C8E0 0x00E8DFA0 0x00E90BE0 0x00EA2720 0x00EB9980 0x00ED5830 0x00F0D630 0x00F0FB70
- **12 rows keep the switch**, because without it their own function changes:
  - 0x00D05A60, 0x00D06130: 3 calls of the destructor become expansions (1,491 bytes for 1,400).
  - 0x00D347B0: the constructor and destructor of the handle and one `resize` are expanded (760 for 779).
  - 0x00D91960: 3 calls fewer, 2 expansions more (1,261 for 1,085).
  - 0x00DE4710: the one call becomes an expansion (1,492 for 1,428).
  - 0x00E27E90: 1 of 7 calls becomes an expansion (3,659 for 3,595).
  - 0x00EF4B40: 1 of 3 calls goes, 3 expansions come (1,362 for 1,268).
  - 0x00D1FD30: the calls stay, one way out more with the destructor expanded in it (2,384 for 2,255).
  - 0x00E055B0: the same (2,803 for 2,716).
  - 0x00E2C100: the same (9,216 for 8,945).
  - 0x00EB8900: the same (3,044 for 2,964).
  - 0x00ECBDF0: the same (3,032 for 2,928).
- The other landed rows with the switch whose function stays equal do not hold the deleting destructor, or are named above; they are not touched.
- The order of functions in a linked image.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

The kit changes none of these 83 copies. They come from classes in the rows that this kit does not touch; what they do differently was not run. 49 of them are used: a class table or a function of the same object refers to them, so they remain open work (last column). Nothing refers to the other 34.

| Copy | Landed function | Rows | Used (open work) in |
|---|---|---|---|
| `??1CIsThingAlive@NScript@@UAE@XZ` | 0x00E241B0 | 10: 0x00CFCCA0 0x00D17F20 0x00D18DF0 0x00D7B510 0x00D82640 0x00DEB280 0x00DFE0F0 0x00E0F8A0 0x00E10E60 0x00E11670 | 0x00D82640 |
| `??1CScriptGameResourceObjectMovieBase@@UAE@XZ` | 0x006E7B80 | 16: 0x00D17F20 0x00D18DF0 0x00D7B510 0x00DF5000 0x00E06440 0x00E3BB70 0x00E44EA0 0x00EA8F40 0x00EAAFE0 0x00EABB30 0x00EAC5B0 0x00EACF00 0x00EADBB0 0x00EEA020 0x00EEA460 0x00EFDC40 | 0x00D7B510 0x00E06440 0x00E3BB70 0x00E44EA0 0x00EA8F40 0x00EAAFE0 0x00EABB30 0x00EAC5B0 0x00EACF00 0x00EADBB0 0x00EFDC40 |
| `??_GCScriptGameResourceObjectMovieBase@@UAEPAXI@Z` | 0x006E7BD0 | 16: 0x00D17F20 0x00D18DF0 0x00D7B510 0x00DF5000 0x00E06440 0x00E3BB70 0x00E44EA0 0x00EA8F40 0x00EAAFE0 0x00EABB30 0x00EAC5B0 0x00EACF00 0x00EADBB0 0x00EEA020 0x00EEA460 0x00EFDC40 | 0x00D17F20 0x00D18DF0 0x00D7B510 0x00DF5000 0x00E06440 0x00E3BB70 0x00E44EA0 0x00EA8F40 0x00EAAFE0 0x00EABB30 0x00EAC5B0 0x00EACF00 0x00EADBB0 0x00EEA020 0x00EEA460 0x00EFDC40 |
| `??1CIsThingConscious@NScript@@UAE@XZ` | 0x00EF7AB0 | 7: 0x00D1EB80 0x00D43190 0x00DC7490 0x00EE95C0 0x00EEA020 0x00EEA460 0x00EEA7C0 | none |
| `??8?$CBasicString@D@@QBE_NPBD@Z` | 0x004115A0 | 7: 0x00D1EB80 0x00DFE0F0 0x00E06440 0x00E3BB70 0x00E44EA0 0x00EA0090 0x00F063B0 | none |
| `??_GCIsThingAlive@NScript@@UAEPAXI@Z` | 0x00CDF160 | 16: 0x00D82640 0x00E33EA0 0x00E3BB70 0x00E44EA0 0x00E4B5B0 0x00EA0090 0x00EA8F40 0x00EAAFE0 0x00EABB30 0x00EAC5B0 0x00EACF00 0x00EADBB0 0x00EC5DE0 0x00ECCAD0 0x00EEDC20 0x00F063B0 | 0x00D82640 0x00E33EA0 0x00E3BB70 0x00E44EA0 0x00E4B5B0 0x00EA0090 0x00EA8F40 0x00EAAFE0 0x00EABB30 0x00EAC5B0 0x00EACF00 0x00EADBB0 0x00EC5DE0 0x00ECCAD0 0x00EEDC20 0x00F063B0 |
| `?ReleaseData@?$CCountedPointer@VCScriptGameResourceObjectScriptedThingBase@@@@QAEXXZ` | 0x007E70E0 | 2: 0x00DF5000 0x00E44EA0 | none |
| `?clear@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@3@@std@@QAEXXZ` | 0x00CD3699 | 1: 0x00DF5000 | none |
| `??BCDefString@@QBE?AVCCharString@@XZ` | 0x00415DD0 | 2: 0x00E33EA0 0x00EC5DE0 | none |
| `??1CSpawnedFuncBase@@UAE@XZ` | 0x00CDD4C0 | 3: 0x00E4B5B0 0x00EEA020 0x00F063B0 | 0x00E4B5B0 0x00EEA020 0x00F063B0 |
| `?_M_insert_overflow@?$vector@VCScriptThing@@V?$allocator@VCScriptThing@@@std@@@std@@IAEXPAVCScriptThing@@ABV3@ABU__false_type@2@I_N@Z` | 0x008AD5F0 | 1: 0x00E621F0 | 0x00E621F0 |
| `?IsAlive@CScriptThing@@UBE_NXZ` | 0x004AB130 | 1: 0x00ECCAD0 | none |
| `??_GCIsThingConscious@NScript@@UAEPAXI@Z` | 0x00CDDB10 | 1: 0x00EFDC40 | 0x00EFDC40 |

## Landing
- Queue subject: `land: 38 script rows make retail's own deleting destructor of the scripted-thing handle (C_SCRIPTHANDLE_1)`
- Body: `The rows no longer declare the destructor of the scripted-thing handle only; the compiler makes it, calls it in the function and expands it in the deleting destructor, as in Fable.exe.`
