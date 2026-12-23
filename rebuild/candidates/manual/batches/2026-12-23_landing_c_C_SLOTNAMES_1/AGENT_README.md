# C_SLOTNAMES_1: four slot functions of CScriptGameResourceObjectScriptedThingBase get their retail names

Account C kit (builder CB3), from account A's research (`name_risk/research/RS1`, group G00_NAMES, the four names C needs outside its range). 4 rows, no shared header, compiler flag or calling row changes.
Built with `respell_batch.py prep / build` (`--hand`). Built at 3c239e47ba, gated at 3c239e47ba. It needs no other open kit.

## 1. What changes, and why

**Problem.** The four rows were landed as free `__fastcall` functions with made-up names over a local class. Retail has them as virtual functions 21, 24, 25 and 27 of `CScriptGameResourceObjectScriptedThingBase`. Every script row whose class table
names the real functions waits for these four homes: 56 rows of the RESLOT groups.

| Row | Old name | New name | Slot |
|---|---|---|---|
| 0x007E7400 | `?CScriptGameResourceObjectScriptedThingBase_ClearAllActions@@YIX...` | `?ClearAllActions@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ` | 21 |
| 0x007E7430 | `?CScriptGameResourceObjectScriptedThingBase_DropGenericBox@@YIX...` | `?DropGenericBox@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ` | 24 |
| 0x007E7440 | `?CScriptGameResourceObjectScriptedThingBase_UnsheatheWeapons@@YIX...` | `?UnsheatheWeapons@CScriptGameResourceObjectScriptedThingBase@@UAEXXZ` | 25 |
| 0x007E7460 | `?CScriptGameResourceObjectScriptedThingBase_IsFollowingThing@@YI_N...` | `?IsFollowingThing@CScriptGameResourceObjectScriptedThingBase@@UBE_NXZ` | 27 |

**Edit.** Each row is written as the landed neighbours 0x007E7450 (IsPerformingScriptTask) and 0x007E7480 (Wait) are: the shared `engine/CScriptGameResourceObjectScriptedThingBase.h` in place of the local class, and the body as a member function that
passes the call on to the implementation (`PImp`) when there is one.

## 2. Evidence
- Both PDBs (Ego_r and FableWin) have the four names; the shared header declares them in these slots of the class table 0x0127094C.
- Retail's bytes jump through +0x54, +0x60, +0x64 and +0x6C of the implementation's table: slots 21, 24, 25 and 27.
- `reloc_bindings.tsv` binds the four new names to these addresses already (witnesses 0x00DB09E0, 0x00EF8D30 twice, 0x00E2FF00), so no caller is respelt.
- The builder compared the four functions with the landed ones: bytes equal (`LEAFEQ.tsv`). The tracker moves these four rows and no other.
- Behaviour tests: `logs/kit_tests.log`, 4 rows, 0 not PASS. The tests hold a model of their own of the function; they were not changed.

## 3. Counts by list entry
- RS1, G00_NAMES: 4 of 112 names closed. No wrong class table line closes by itself; the 56 waiting rows do that in C_RESLOT_2.

## 4. Not checked
- The other rows of the class that still use a free function (none of them is in RS1's list for C) were not looked for.

## Landing
- Queue subject: `land: ClearAllActions, DropGenericBox, UnsheatheWeapons and IsFollowingThing of the scripted thing base get their retail names (C_SLOTNAMES_1)`
- Body: `Name-risk work, account C with the research of account A (RS1 G00_NAMES). 0x007E7400, 0x007E7430, 0x007E7440 and 0x007E7460 were free functions with made-up names over a local class. They are now the virtual functions of slots 21, 24, 25 and 27 of CScriptGameResourceObjectScriptedThingBase, with the shared header, as both PDBs spell them. Bytes unchanged; callers already used these names. 56 script rows wait for them.`
