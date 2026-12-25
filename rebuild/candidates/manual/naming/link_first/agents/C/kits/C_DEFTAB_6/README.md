# C_DEFTAB_6: small definition classes and their vectors write whole class tables, 73 landed rows

Account C kit (builder CB4), built from the edits of orders 1 and 2 of the list of faulty class tables, group DEF, and three tables of the group UI. Built at 41d4f5d872. Gated at f4ea345abd. Five shared headers get opt-in switches, off by default (engine/CSubDefClassBase.h, engine/CPrizeScoreDef.h, engine/CShopItemDef.h, engine/CRumbleDef.h, engine/CPersistContext_TransferableVectorOfSubComponentsGenericType.h); three are new (engine/CShoveHaPennyRegionDef.h, engine/NSpeechGainManager_CDialogueLayerDef.h, engine/NUISystem_CUIIconsDef.h).

**Problem.** The constructors, copy constructors and vector functions of a dozen definition classes, and four wrappers of the transfer code, were landed with small local classes. Their class tables had one or two slots, or slots under invented names.

**Not a plain rename.** In these rows more than the spelling of a name changes:

1. **Class tables, slot by slot.** Each table was read from Fable.exe and compared with what the row writes, at HEAD and now:

| Table | Slots in Fable.exe | At HEAD | Now | Rows |
|---|---|---|---|---|
| 0x01230BA0 `CDefPointeeBase` | 10 | 2 slots, 1 wrong, 1 unnamed | right | 0x00431BE0 0x00431DD0 0x00432E00 0x0044C0C0 0x004663E7 0x0046642A 0x004D405A 0x004D8427 0x004E1195 0x004E1722 0x004E2DE7 0x004E32A6 0x004E32C2 0x004E9C39 0x004EAC30 0x004EAC59 0x004EAF7E 0x004EAFA7 0x004EB864 0x004EB8A1 0x004ED161 0x004ED953 0x004EDA32 0x004EDB3E 0x004EDC9B 0x004EDF0A 0x00625160 0x006301A0 0x00630350 0x007D10C0 0x007D10F0 0x007D22F0 0x007D2370 0x007D23B0 0x007D24F0 0x007D26E0 0x007D7A00 0x00F25CB0 0x00F28010 0x00F28030 0x00F28050 0x00F28080 0x00F28550 0x00F28780 0x00F287A0 0x00F287C0 0x00F287F0 0x00F28D90 0x00F2D270 0x00F2D6E0 0x00F34B60 0x00F34B80 0x00F34BA0 0x00F34BD0 0x00F35170 0x00F35360 0x00F35380 0x00F353A0 0x00F353D0 0x00F35970 |
| 0x01230BCC `CDefClassBase` | 25 | 1 slot | right | 0x00431BE0 0x00431DD0 0x00432E00 0x0044C0C0 0x004E2DE7 0x004E32C2 0x004EDA32 0x00625160 0x00630350 0x007D10C0 0x007D10F0 0x007D24F0 0x007D26E0 0x007D7A00 |
| 0x01230CBC `CParentDefClassBase` | 25 | 1 slot | right | 0x00431BE0 0x00431DD0 0x00432E00 0x00625160 0x00630350 0x007D7A00 |
| 0x01230F54 `NUISystem::CUIIconsDef` | 25 | 1 slot | right | 0x00431BE0 0x00431DD0 0x00432E00 |
| 0x01231D54 `CSubDefClassBase` | 25 | 1 slot | right | 0x0044C0C0 0x004663E7 0x0046642A 0x004D8427 0x004E2DE7 0x004E32C2 0x004E9C39 0x004EAC30 0x004EAC59 0x004EAF7E 0x004EAFA7 0x004EB864 0x004EB8A1 0x004ED161 0x004ED953 0x004EDA32 0x004EDB3E 0x004EDC9B 0x004EDF0A 0x007D10C0 0x007D10F0 0x007D22F0 0x007D2370 0x007D23B0 0x007D24F0 0x007D26E0 0x00F2D270 |
| 0x0123543C `NSpeechGainManager::CDialogueLayerDef` | 25 | 1 slot, 1 unnamed | right | 0x004663E7 0x0046642A |
| 0x012354A4 `CResource` | 10 | 1 slot | right | 0x004E2DE7 0x004E32C2 0x007D24F0 |
| 0x012354D0 `CIVCountedPointeeBase` | 2 | not written | right | 0x007D24F0 |
| 0x0123B644 `CShopItemDef` | 25 | 1 slot, 1 unnamed | right | 0x004D405A 0x004D8427 0x004E9C39 0x004ED161 |
| 0x0124258C `CTavernGameCardBaseDef` | 25 | 1 slot | right | 0x004E1195 0x004E2DE7 |
| 0x0124273C `CRumbleDef` | 25 | 1 slot, 1 unnamed | right | 0x004E1722 0x004E32A6 0x004E32C2 |
| 0x012437D4 `CPrizeScoreDef` | 25 | 1 slot, 1 unnamed | right | 0x004EAC30 0x004EAC59 0x004ED953 0x004EDA32 0x004EDB3E 0x004EDC9B 0x007D10C0 |
| 0x0124383C `CShoveHaPennyRegionDef` | 25 | 1 slot, 1 unnamed | right | 0x004EAF7E 0x004EAFA7 0x007D10F0 0x007D22F0 0x007D2370 0x007D23B0 0x007D24F0 0x007D26E0 |
| 0x012438A4 `CMultiStaticMeshEntryDef` | 25 | 1 slot, 1 unnamed | right | 0x004EB864 0x004EB8A1 0x004EDF0A |
| 0x01243A44 `CCardDef` | 25 | 1 slot, 1 unnamed | right | 0x007D7A00 |
| 0x0125871C `NUISystem::CUIStateDef` | 31 | 1 slot, 1 unnamed | 25 slots | 0x00625160 0x00630350 |
| 0x01259F8C `NUISystem::CUIDef` | 25 | 2 slots, 1 wrong, 1 unnamed | right | 0x006301A0 |
| 0x012FB288 `CArenaRoundDef` | 25 | 1 slot | right | 0x00F34B60 0x00F34B80 0x00F34BA0 0x00F34BD0 0x00F35170 |
| 0x012FB2F0 `CArenaWaveDef` | 25 | 1 slot, 1 unnamed | right | 0x00F25CB0 0x00F28010 0x00F28030 0x00F28050 0x00F28080 0x00F28550 |
| 0x012FB430 `CHeroSoulsRoundDef` | 25 | 1 slot | right | 0x00F35360 0x00F35380 0x00F353A0 0x00F353D0 0x00F35970 |
| 0x012FB498 `CHeroSoulsWaveDef` | 25 | 1 slot | right | 0x00F28780 0x00F287A0 0x00F287C0 0x00F287F0 0x00F28D90 |
| 0x012FB598 `CPersistContext_TransferableVectorOfSubComponents<class CArenaWaveDef>` | 5 | 5 slots, 4 unnamed | right | 0x00F25CB0 0x00F27EA0 0x00F28010 0x00F28030 0x00F28050 0x00F28080 0x00F28550 |
| 0x012FB5AC `CPersistContext_TransferableVectorOfSubComponents<class CHeroSoulsWaveDef>` | 5 | 5 slots, 4 unnamed | right | 0x00F28610 0x00F28780 0x00F287A0 0x00F287C0 0x00F287F0 0x00F28D90 |
| 0x012FB778 `CFeatDef` | 25 | 1 slot, 1 unnamed | right | 0x00F2D270 |
| 0x01301C68 `CPersistContext_TransferableVectorOfSubComponents<class CArenaRoundDef>` | 5 | 5 slots, 4 unnamed | right | 0x00F2D6E0 0x00F349F0 0x00F34B60 0x00F34B80 0x00F34BA0 0x00F34BD0 0x00F35170 |
| 0x01301C7C `CPersistContext_TransferableVectorOfSubComponents<class CHeroSoulsRoundDef>` | 5 | 5 slots, 4 unnamed | right | 0x00F2D6E0 0x00F351F0 0x00F35360 0x00F35380 0x00F353A0 0x00F353D0 0x00F35970 |

4 more tables have every slot right, as at HEAD.

These 4 tables stay as they are at HEAD: the rows model the class with fewer virtual functions than it has (or with one more), so the table in the object is not the one of Fable.exe. No table is worse than at HEAD, and none is new. "Unnamed" is a slot whose name leads to no landed function. They are open work of the kits that give each class its whole virtual list:

| Table | Slots in Fable.exe | At HEAD | Now | Rows |
|---|---|---|---|---|
| 0x0124C5E0 `CPersistContext_TransferableVector<float>` | 6 | 4 slots | 4 slots | 0x00F2D6E0 |
| 0x01301C1C `CPersistContext_TransferableVector<class CDefString>` | 4 | 4 slots, 3 unnamed | 4 slots, 3 unnamed | 0x00F2D6E0 |
| 0x01301C40 `CPersistContext_TransferableVectorOfSubComponents<class CFireHeartPatternDef>` | 5 | 5 slots, 5 unnamed | 5 slots, 5 unnamed | 0x00F2D6E0 |
| 0x01301C54 `CPersistContext_TransferableVectorOfSubComponents<class CFeatDef>` | 5 | 5 slots, 1 unnamed | 5 slots, 1 unnamed | 0x00F2D6E0 |

2. **0x006250B0 and 0x00625160 were on the list by mistake.** The table 0x0125871C (`NUISystem::CUIStateDef`) has 25 slots, not 26. The word behind slot 24 is the start of the text L"Prerequisites" at 0x01258780, which code refers to by that address. Both rows write the whole table at HEAD already, and 0x006250B0 is not in the kit. 0x00630350 did not: it wrote the table under the global name `CUIStateDef` with one slot, and is cured here. With its real name it met a second constructor of the class in the object of 0x00625160, the deleting destructor; that row is a thin row on 0x00630350 now, and its test takes the constructor from the row and checks the same as before.

3. **Six deleting destructors take their PDB names** (`??_G` with the class of the table) and are thin rows: the file includes the unit that writes the table and has no code of its own. 0x0046642A was named after the class `CLandscapeBackgroundPatch`; it is slot 0 of the table 0x0123543C of `NSpeechGainManager::CDialogueLayerDef`. 0x00F25CB0 had a name made from its address; it is slot 0 of the table 0x012FB2F0 of `CArenaWaveDef`.

4. **Sixteen wrapper functions are private.** `Size`, `AreDefaultValsApplied`, `SetDefaultValsApplied` and `Transfer` of `CPersistContext_TransferableVectorOfSubComponents<T>` for `CArenaWaveDef`, `CHeroSoulsWaveDef`, `CArenaRoundDef` and `CHeroSoulsRoundDef` had landed as public. Ego_r.pdb and FableWin.pdb have them private. They are members of a class template and thin rows on `Resize` of the same class, whose object writes the wrapper table. That object also held a class table of the interface below it, `CPersistContext_TransferableVectorOfSubComponentsGenericType`; Fable.exe has none (five pure virtual functions), and the new switch leaves it out with `__declspec(novtable)`. No PDB record and no string proves the keyword itself. The proof is that Fable.exe has no table of this interface, and that the four functions whose units write the wrapper tables (0x00F28550, 0x00F28D90, 0x00F35170, 0x00F35970) stay byte-equal with it. Ten landed rows outside the kit still write it, as at HEAD. No landed row calls them by name; Fable.exe reaches them through the table only.

5. **Three virtual functions take their PDB names**: 0x004EAC7B `CPrizeScoreDef::Transfer` (it had a parameter of the class `CGuildMasterDef`), 0x004E069F `CShopItemDef::Copy` and 0x00466426 `NSpeechGainManager::CDialogueLayerDef::GetSizeofClass`.

6. **Copy constructors and assignments that the compiler writes** are expanded by Fable.exe in units compiled for size, where VC7.1 calls them. The switches `_COPY_FORCEINLINE` and `_ASSIGN_FORCEINLINE` give the same member-wise body, forced. Small unnamed-namespace helpers fix the setting with which the compiler writes the deleting destructor; they are internal and have no address in Fable.exe.

7. **`NUISystem::CUIIconsDef` has a shared header now.** 0x00431BE0, 0x00431DD0 and 0x00432E00 each had a copy of the class of their own. **0x006301A0 `CUIDef::~CUIDef`** uses engine/NUISystem_CUIDef.h, which has the whole class already; its containers are the STLport ones, so the erase function 0x00630A10 is called by its landed name.

8. **New tests**: 0x004EAC7B checked two calls and their addresses on a stand-in class; the new test also checks the types and their order. 0x00466426 only printed a line; the new one checks the size. 0x004E069F checks the same as before, and all members.

9. **0x0044C0C0 `CSubDefClassBase::CSubDefClassBase()` becomes pick-any** (`HOME_CHANGE.tsv`). Fable.exe calls it in 219 places and has it expanded in 0x007D10C0, 0x007D10F0 and 0x007D26E0, so it is an inline function; VC7.1 leaves a copy in every unit that expands it. The search for copies compiled all 194 landed rows that have a class `CSubDefClassBase` of their own, switch the inline constructor on, or read the header without an entry in the symbol cache. 0x00749810, 0x007ABB30 and 0x0044F620 hold an equal copy. Two held a wrong one, from local base classes that set no members: 0x004E2DE7 `~CTavernGameCardBaseDef` and 0x004E32C2 `~CRumbleDef`. They stand on engine/CSubDefClassBase.h now and hold no copy and no class table of the bases below CDefPointeeBase any more. Seven objects keep an unused copy of 18 bytes that does the same: 0x00F263D0, 0x00F280E0, 0x00F28850, 0x00F336F0, 0x00F33DC0, 0x00F34C30 and 0x00F35430. In these constructors Fable.exe itself calls 0x0042D9E0 and has the rest of the constructor in place, while 0x0044C0C0 and 0x007D10C0 have all of it in place; a cure would break the rows. `DIFFCOPY_OK.txt` has the proof (a) to (e) for each; the order is that of rebuild/oracles/link_order.txt, checked with order_link.py. Step 6b prints 14 lines for these seven: 0x0044F620, the landed deleting destructor of the class, is a thin row of 0x0044C0C0 and joined the build, so its object holds the constructor as well and each copy is counted against both.

10. **Three callers write the right deleting destructor now**: 0x004ED953 `TransferVectorOfSubComponents<CPrizeScoreDef>`, 0x004EDA32 `vector<CPrizeScoreDef>::resize` and 0x004EDF0A `vector<CMultiStaticMeshEntryDef>::resize`. Their class tables held a deleting destructor with a frame pointer (37 bytes instead of 34). A helper before the function fixes the setting; the functions themselves are unchanged. The first two also held an unused copy of the constructor 0x007D10C0 with 18 instead of 29 bytes. 0x004ED953 declares `resize` 0x004EDA32 now, so it holds none. 0x004EDA32 gives the compiler's own constructor under the switch FABLE_RETAIL_CPRIZESCOREDEF_CTOR_DECL: expanded in `resize` it calls `CSubDefClassBase()` as in Fable.exe, and its copy has the 29 bytes of 0x007D10C0.

11. **Five callers bind the right `Resize`.** 0x00F27EA0, 0x00F28610, 0x00F349F0, 0x00F351F0 (`CPersistContext::TransferVectorOfSubComponents<T>` for `CArenaWaveDef`, `CHeroSoulsWaveDef`, `CArenaRoundDef`, `CHeroSoulsRoundDef`) and 0x00F2D6E0 (`CScriptDef::Transfer`) write the wrapper tables, and slot 1 of those tables held a copy of `Resize` of 8 bytes (45 bytes in 0x00F2D6E0's other wrappers); the homes 0x00F28550, 0x00F28D90, 0x00F35170 and 0x00F35970 have 99. An explicit specialisation, declared only and marked as scaffolding, leaves the copy out, so the table names the home. The functions themselves and their own names are unchanged. 0x00F2D6E0 keeps what it had at HEAD: its own constructor `CScriptDef()` as the device that writes the class table, and the template copies of the other member types.

12. **Two destructors stop writing tables that Fable.exe does not store in them.** 0x004E2DE7 `~CTavernGameCardBaseDef` and 0x004E32C2 `~CRumbleDef` store one table only, 0x01230BA0 of `CDefPointeeBase`; at HEAD each wrote five, all with one slot. `VT_GONE.tsv` names for each table that leaves them the row that writes it whole: 0x0042D9E0 (landed) for `CDefClassBase`, 0x0044C0C0 for `CSubDefClassBase`, 0x007D24F0 for `CResource`, 0x004E1195 for `CTavernGameCardBaseDef` and 0x004E1722 for `CRumbleDef`. The last two wrote one slot of 25 at HEAD and are cured here: the constructor 0x004E1195 stands on engine/CTavernGameCardBaseDef.h, and 0x004E1722 on engine/CRumbleDef.h with the new switch FABLE_RETAIL_CRUMBLEDEF_VIRTUALS (the methods of Ego_r.pdb and FableWin.pdb).

13. **0x004E1722 `CRumbleDef::CRumbleDef()` is the compiler's own constructor** (attribute 0x103 in Ego_r.pdb and FableWin.pdb) and becomes pick-any (`HOME_CHANGE.tsv`). The class declares no default constructor, and VC7.1 makes it where `Alloc` or the class table needs it; Fable.exe holds it once, and `Alloc` 0x004E3290 jumps to it. Its members are `QuakeIntensities`, `map<EQuakeStrength, float>` at +0x28, and `QuakeDurations`, `map<EQuakeLength, float>` at +0x34. Their constructors 0x004DFAC5 and 0x004DFAE3, the tree constructors 0x004DD583 and 0x004DD5C4 and the tree base constructors 0x004DBCB0 and 0x004DBCFD had names made from addresses or of other functions. They take their STLport names here; each has one caller in Fable.exe, the next one of this list. 0x004E32A6, the deleting destructor of the class, held an unused copy of the constructor from a class of its own; it is a thin row on 0x004E1722 now.

14. **0x004663E7 `NSpeechGainManager::CDialogueLayerDef(CDialogueLayerDef const &)` is the compiler's own copy constructor** (attribute 0x103 in Ego_r.pdb and FableWin.pdb) and becomes pick-any (`HOME_CHANGE.tsv`). At HEAD the row wrote it out on a class of its own. The shared class declares none, so VC7.1 makes it where an object is copied; Fable.exe holds it once and calls it at ten places. No other landed object defines it with other bytes.

15. **Rows that become thin rows.** Each includes the unit that defines the function; that object emits it with the bytes of Fable.exe, so the class body is not written twice:

| Row | Unit |
|---|---|
| 0x0046642A | 0x004663E7 |
| 0x004D8427 | 0x004E9C39 |
| 0x004E32A6 | 0x004E1722 |
| 0x004EAC59 | 0x004EAC30 |
| 0x004EAFA7 | 0x004EAF7E |
| 0x004EB8A1 | 0x004EB864 |
| 0x00625160 | 0x00630350 |
| 0x00F25CB0 | 0x00F28550 |
| 0x00F28010 | 0x00F28550 |
| 0x00F28030 | 0x00F28550 |
| 0x00F28050 | 0x00F28550 |
| 0x00F28080 | 0x00F28550 |
| 0x00F28780 | 0x00F28D90 |
| 0x00F287A0 | 0x00F28D90 |
| 0x00F287C0 | 0x00F28D90 |
| 0x00F287F0 | 0x00F28D90 |
| 0x00F34B60 | 0x00F35170 |
| 0x00F34B80 | 0x00F35170 |
| 0x00F34BA0 | 0x00F35170 |
| 0x00F34BD0 | 0x00F35170 |
| 0x00F35360 | 0x00F35970 |
| 0x00F35380 | 0x00F35970 |
| 0x00F353A0 | 0x00F35970 |
| 0x00F353D0 | 0x00F35970 |

16. **43 rows use more shared headers**, with switches of the shared headers, in place of declarations of their own:

| Headers | Rows |
|---|---|
| stlport/fable_map.h | 6: 0x004DBCB0 0x004DBCFD 0x004DD583 0x004DD5C4 0x004DFAC5 0x004DFAE3 |
| engine/CShoveHaPennyRegionDef.h, fable_compiler.h | 6: 0x007D10F0 0x007D22F0 0x007D2370 0x007D23B0 0x007D24F0 0x007D26E0 |
| engine/NUISystem_CUIIconsDef.h | 2: 0x00431DD0 0x00432E00 |
| fable_compiler.h | 2: 0x004E069F 0x004EDA32 |
| engine/CSubDefClassBase.h | 2: 0x004E2DE7 0x004E32C2 |
| engine/CShopItemDef.h, engine/CSubDefClassBase.h | 2: 0x004E9C39 0x004ED161 |
| engine/CPrizeScoreDef.h, engine/CSubDefClassBase.h | 2: 0x004EAC30 0x004EDB3E |
| engine/CSubDefClassBase.h, fable_compiler.h | 2: 0x004ED953 0x004EDF0A |
| engine/CPrizeScoreDef.h, fable_compiler.h | 2: 0x004EDC9B 0x007D10C0 |
| engine/NUISystem_CUIIconsDef.h, fable_string.h | 1: 0x00431BE0 |
| engine/NSpeechGainManager_CDialogueLayerDef.h, fable_compiler.h | 1: 0x004663E7 |
| engine/NSpeechGainManager_CDialogueLayerDef.h | 1: 0x00466426 |
| engine/CShopItemDef.h, engine/CSubDefClassBase.h, fable_compiler.h | 1: 0x004D405A |
| engine/CCardDef.h, engine/CCardPositionsDef.h, engine/CTavernGameCardBaseDef.h, fable_string.h | 1: 0x004E1195 |
| engine/CRumbleDef.h, engine/NCreatureActionEvents.h, fable_string.h, stlport/fable_map.h | 1: 0x004E1722 |
| engine/CPrizeScoreDef.h | 1: 0x004EAC7B |
| engine/CShoveHaPennyRegionDef.h, engine/CSubDefClassBase.h | 1: 0x004EAF7E |
| engine/CMultiStaticMeshEntryDef.h, fable_compiler.h | 1: 0x004EB864 |
| engine/CDefString.h, engine/CVectorMap.h, engine/NUISystem_CUIDef.h, engine/NUISystem_CUIStateDef.h | 1: 0x006301A0 |
| engine/CDefString.h, engine/CVectorMap.h, engine/NUISystem_CUIStateDef.h, fable_string.h, stlport/fable_containers.h | 1: 0x00630350 |
| engine/CCardDef.h, engine/CDefString.h, engine/CVectorMap.h, fable_string.h, stlport/fable_containers.h | 1: 0x007D7A00 |
| engine/CArenaCreatureDef.h, engine/CArenaWaveDef.h, engine/CPersistContext_TransferableVectorOfSubComponents.h, fable_compiler.h | 1: 0x00F28550 |
| engine/CHeroSoulsCreatureDef.h, engine/CHeroSoulsWaveDef.h, engine/CPersistContext_TransferableVectorOfSubComponents.h, fable_compiler.h | 1: 0x00F28D90 |
| engine/CFeatDef.h, fable_compiler.h | 1: 0x00F2D270 |
| engine/CArenaRoundDef.h, engine/CArenaWaveDef.h, engine/CPersistContext_TransferableVectorOfSubComponents.h, fable_compiler.h | 1: 0x00F35170 |
| engine/CHeroSoulsRoundDef.h, engine/CHeroSoulsWaveDef.h, engine/CPersistContext_TransferableVectorOfSubComponents.h, fable_compiler.h | 1: 0x00F35970 |

**Direction of the names.** Every changed own name, callee and data name was compared with the name sets of Ego_r.pdb, FableWin.pdb and Ego_d.pdb. No old name is in a PDB. The sixteen wrapper functions had the right names with public access; both PDBs have them private.

**Signatures.** Every name that stands in no PDB name set was compared with the PDB names of the same function and class. One is reported: `resize(unsigned int, T const &)` at 0x007D2670, a callee of 0x007D26E0. The PDBs hold only the overload `resize(unsigned int)`, which is 0x007D26E0 itself; STLport has both, and the element type is the same.

**Rows (73)**

| Row | Name at HEAD | Name now | Source |
|---|---|---|---|
| 0x00431BE0 | (caller) | own name unchanged; new callee names: none | |
| 0x00431DD0 | (caller) | own name unchanged; new callee names: none | |
| 0x00432E00 | (caller) | own name unchanged; new callee names: none | |
| 0x0044C0C0 | (caller) | own name unchanged; new callee names: none | |
| 0x004663E7 | (caller) | own name unchanged; new callee names: none | |
| 0x00466426 | `CDialogueLayerDef::GetSizeofClass(void)` | `NSpeechGainManager::CDialogueLayerDef::GetSizeofClass(void)` | Ego_r.pdb and FableWin.pdb |
| 0x0046642A | `CDialogueLayerDef_vector_dtor(CLandscapeBackgroundPatch *, int, unsigned int)` | `NSpeechGainManager::CDialogueLayerDef::deleting destructor(unsigned int)` | FableWin.pdb |
| 0x004D405A | (caller) | own name unchanged; new callee names: none | |
| 0x004D8427 | `CShopItemDef_scalar_deleting_destructor(CShopItemDef *, int, unsigned int)` | `CShopItemDef::deleting destructor(unsigned int)` | Ego_d.pdb |
| 0x004DBCB0 | `Alloc_24ByteStruct_14(void **, void *, void *)` | `std::_Rb_tree_base<std::pair<EQuakeStrength const, float>>::_Rb_tree_base<std::pair<EQuakeStrength const, float>>(std::allocator<std::pair<EQuakeStrength const, float>> const &)` | STLport 4.6 (no PDB) |
| 0x004DBCFD | `Alloc_24ByteStruct_15(void **, void *, void *)` | `std::_Rb_tree_base<std::pair<EQuakeLength const, float>>::_Rb_tree_base<std::pair<EQuakeLength const, float>>(std::allocator<std::pair<EQuakeLength const, float>> const &)` | STLport 4.6 (no PDB) |
| 0x004DD583 | `ListNodeOwner_004dd583::TextureFormat_Handler_18(unsigned long, unsigned long)` | `std::_Rb_tree<EQuakeStrength, std::pair<EQuakeStrength const, float>, std::_Select1st<std::pair<EQuakeStrength const, float>>, std::less<EQuakeStrength>>::_Rb_tree<EQuakeStrength, std::pair<EQuakeStrength const, float>, std::_Select1st<std::pair<EQuakeStrength const, float>>, std::less<EQuakeStrength>>(std::less<EQuakeStrength> const & const &)` | STLport 4.6 (no PDB) |
| 0x004DD5C4 | `ListNodeOwner_004dd5c4::TextureFormat_Handler_19(unsigned long, unsigned long)` | `std::_Rb_tree<EQuakeLength, std::pair<EQuakeLength const, float>, std::_Select1st<std::pair<EQuakeLength const, float>>, std::less<EQuakeLength>>::_Rb_tree<EQuakeLength, std::pair<EQuakeLength const, float>, std::_Select1st<std::pair<EQuakeLength const, float>>, std::less<EQuakeLength>>(std::less<EQuakeLength> const & const &)` | STLport 4.6 (no PDB) |
| 0x004DFAC5 | `std::map_T_004dfac5::map(void)` | `std::map<EQuakeStrength, float, std::less<EQuakeStrength>>::map<EQuakeStrength, float, std::less<EQuakeStrength>>(void)` | FableWin.pdb |
| 0x004DFAE3 | `std::map_T_004dfae3::map(void)` | `std::map<EQuakeLength, float, std::less<EQuakeLength>>::map<EQuakeLength, float, std::less<EQuakeLength>>(void)` | FableWin.pdb |
| 0x004E069F | `CShopItemDef_Methods::Copy(CDefClassBase const *)` | `CShopItemDef::Copy(CDefClassBase const *)` | Ego_r.pdb and FableWin.pdb |
| 0x004E1195 | (caller) | own name unchanged; new callee names: none | |
| 0x004E1722 | (caller) | own name unchanged; new callee names: 0x004DFAC5, 0x004DFAE3 | |
| 0x004E2DE7 | (caller) | own name unchanged; new callee names: none | |
| 0x004E32A6 | (caller) | own name unchanged; new callee names: none | |
| 0x004E32C2 | (caller) | own name unchanged; new callee names: none | |
| 0x004E9C39 | `Construct_ShopItemDef_004e9c39(CShopItemDef *, CShopItemDef const &)` | `std::_Construct<CShopItemDef, CShopItemDef>(CShopItemDef *, CShopItemDef const &)` | STLport 4.6 (no PDB) |
| 0x004EAC30 | (caller) | own name unchanged; new callee names: none | |
| 0x004EAC59 | `CPrizeScoreDef_scalar_deleting_destructor(CPrizeScoreDef *, int, unsigned int)` | `CPrizeScoreDef::deleting destructor(unsigned int)` | FableWin.pdb |
| 0x004EAC7B | `CPrizeScoreDef_Transfer(CGuildMasterDef *, void *, CPersistContext *)` | `CPrizeScoreDef::Transfer(CPersistContext &)` | Ego_r.pdb and FableWin.pdb |
| 0x004EAF7E | (caller) | own name unchanged; new callee names: none | |
| 0x004EAFA7 | `CShoveHaPennyRegionDef_scalar_deleting_destructor(CShoveHaPennyRegionDef *, int, unsigned int)` | `CShoveHaPennyRegionDef::deleting destructor(unsigned int)` | Ego_d.pdb |
| 0x004EB864 | (caller) | own name unchanged; new callee names: none | |
| 0x004EB8A1 | `CMultiStaticMeshEntryDef_scalar_deleting_destructor(CMultiStaticMeshEntryDef *, int, unsigned int)` | `CMultiStaticMeshEntryDef::deleting destructor(unsigned int)` | Ego_d.pdb |
| 0x004ED161 | (caller) | own name unchanged; new callee names: none | |
| 0x004ED953 | (caller) | own name unchanged; new callee names: none | |
| 0x004EDA32 | (caller) | own name unchanged; new callee names: none | |
| 0x004EDB3E | (caller) | own name unchanged; new callee names: none | |
| 0x004EDC9B | (caller) | own name unchanged; new callee names: none | |
| 0x004EDF0A | (caller) | own name unchanged; new callee names: none | |
| 0x00625160 | (caller) | own name unchanged; new callee names: none | |
| 0x006301A0 | (caller) | own name unchanged; new callee names: 0x00630A10 | |
| 0x00630350 | `CUIStateDef::CUIStateDef(void)` | `NUISystem::CUIStateDef::CUIStateDef(void)` | Ego_r.pdb and FableWin.pdb |
| 0x007D10C0 | (caller) | own name unchanged; new callee names: none | |
| 0x007D10F0 | (caller) | own name unchanged; new callee names: none | |
| 0x007D22F0 | (caller) | own name unchanged; new callee names: none | |
| 0x007D2370 | (caller) | own name unchanged; new callee names: none | |
| 0x007D23B0 | (caller) | own name unchanged; new callee names: none | |
| 0x007D24F0 | (caller) | own name unchanged; new callee names: none | |
| 0x007D26E0 | `std::vector<CShoveHaPennyRegionDef>::resize(unsigned int)` | `std::vector<CShoveHaPennyRegionDef>::resize(unsigned int)` | Ego_r.pdb and FableWin.pdb |
| 0x007D7A00 | (caller) | own name unchanged; new callee names: none | |
| 0x00F25CB0 | `CUnprovenDef_00f25cb0::deleting destructor(unsigned int)` | `CArenaWaveDef::deleting destructor(unsigned int)` | Ego_r.pdb |
| 0x00F27EA0 | (caller) | own name unchanged; new callee names: none | |
| 0x00F28010 | `CPersistContext_TransferableVectorOfSubComponents<CArenaWaveDef>::Size(void)` | `CPersistContext_TransferableVectorOfSubComponents<CArenaWaveDef>::Size(void)` | Ego_r.pdb and FableWin.pdb |
| 0x00F28030 | `CPersistContext_TransferableVectorOfSubComponents<CArenaWaveDef>::AreDefaultValsApplied(long)` | `CPersistContext_TransferableVectorOfSubComponents<CArenaWaveDef>::AreDefaultValsApplied(long)` | Ego_r.pdb and FableWin.pdb |
| 0x00F28050 | `CPersistContext_TransferableVectorOfSubComponents<CArenaWaveDef>::SetDefaultValsApplied(long, bool)` | `CPersistContext_TransferableVectorOfSubComponents<CArenaWaveDef>::SetDefaultValsApplied(long, bool)` | Ego_r.pdb and FableWin.pdb |
| 0x00F28080 | `CPersistContext_TransferableVectorOfSubComponents<CArenaWaveDef>::Transfer(CPersistContext &, long)` | `CPersistContext_TransferableVectorOfSubComponents<CArenaWaveDef>::Transfer(CPersistContext &, long)` | Ego_r.pdb and FableWin.pdb |
| 0x00F28550 | (caller) | own name unchanged; new callee names: 0x0042D9E0 | |
| 0x00F28610 | (caller) | own name unchanged; new callee names: none | |
| 0x00F28780 | `CPersistContext_TransferableVectorOfSubComponents<CHeroSoulsWaveDef>::Size(void)` | `CPersistContext_TransferableVectorOfSubComponents<CHeroSoulsWaveDef>::Size(void)` | FableWin.pdb |
| 0x00F287A0 | `CPersistContext_TransferableVectorOfSubComponents<CHeroSoulsWaveDef>::AreDefaultValsApplied(long)` | `CPersistContext_TransferableVectorOfSubComponents<CHeroSoulsWaveDef>::AreDefaultValsApplied(long)` | FableWin.pdb |
| 0x00F287C0 | `CPersistContext_TransferableVectorOfSubComponents<CHeroSoulsWaveDef>::SetDefaultValsApplied(long, bool)` | `CPersistContext_TransferableVectorOfSubComponents<CHeroSoulsWaveDef>::SetDefaultValsApplied(long, bool)` | FableWin.pdb |
| 0x00F287F0 | `CPersistContext_TransferableVectorOfSubComponents<CHeroSoulsWaveDef>::Transfer(CPersistContext &, long)` | `CPersistContext_TransferableVectorOfSubComponents<CHeroSoulsWaveDef>::Transfer(CPersistContext &, long)` | FableWin.pdb |
| 0x00F28D90 | (caller) | own name unchanged; new callee names: 0x0042D9E0 | |
| 0x00F2D270 | (caller) | own name unchanged; new callee names: none | |
| 0x00F2D6E0 | (caller) | own name unchanged; new callee names: none | |
| 0x00F349F0 | (caller) | own name unchanged; new callee names: none | |
| 0x00F34B60 | `CPersistContext_TransferableVectorOfSubComponents<CArenaRoundDef>::Size(void)` | `CPersistContext_TransferableVectorOfSubComponents<CArenaRoundDef>::Size(void)` | FableWin.pdb |
| 0x00F34B80 | `CPersistContext_TransferableVectorOfSubComponents<CArenaRoundDef>::AreDefaultValsApplied(long)` | `CPersistContext_TransferableVectorOfSubComponents<CArenaRoundDef>::AreDefaultValsApplied(long)` | Ego_r.pdb and FableWin.pdb |
| 0x00F34BA0 | `CPersistContext_TransferableVectorOfSubComponents<CArenaRoundDef>::SetDefaultValsApplied(long, bool)` | `CPersistContext_TransferableVectorOfSubComponents<CArenaRoundDef>::SetDefaultValsApplied(long, bool)` | FableWin.pdb |
| 0x00F34BD0 | `CPersistContext_TransferableVectorOfSubComponents<CArenaRoundDef>::Transfer(CPersistContext &, long)` | `CPersistContext_TransferableVectorOfSubComponents<CArenaRoundDef>::Transfer(CPersistContext &, long)` | FableWin.pdb |
| 0x00F35170 | (caller) | own name unchanged; new callee names: 0x0042D9E0 | |
| 0x00F351F0 | (caller) | own name unchanged; new callee names: none | |
| 0x00F35360 | `CPersistContext_TransferableVectorOfSubComponents<CHeroSoulsRoundDef>::Size(void)` | `CPersistContext_TransferableVectorOfSubComponents<CHeroSoulsRoundDef>::Size(void)` | Ego_r.pdb and FableWin.pdb |
| 0x00F35380 | `CPersistContext_TransferableVectorOfSubComponents<CHeroSoulsRoundDef>::AreDefaultValsApplied(long)` | `CPersistContext_TransferableVectorOfSubComponents<CHeroSoulsRoundDef>::AreDefaultValsApplied(long)` | FableWin.pdb |
| 0x00F353A0 | `CPersistContext_TransferableVectorOfSubComponents<CHeroSoulsRoundDef>::SetDefaultValsApplied(long, bool)` | `CPersistContext_TransferableVectorOfSubComponents<CHeroSoulsRoundDef>::SetDefaultValsApplied(long, bool)` | FableWin.pdb |
| 0x00F353D0 | `CPersistContext_TransferableVectorOfSubComponents<CHeroSoulsRoundDef>::Transfer(CPersistContext &, long)` | `CPersistContext_TransferableVectorOfSubComponents<CHeroSoulsRoundDef>::Transfer(CPersistContext &, long)` | FableWin.pdb |
| 0x00F35970 | (caller) | own name unchanged; new callee names: 0x0042D9E0 | |

A name with "no PDB" is a function of STLport 4.6; the PDB builds use another STL. The element type of each comes from its one caller class: `CShopItemDef` for 0x004E9C39, the two maps of `CRumbleDef` (item 13) for the four tree constructors. Names of std:: templates get no line in descriptive_names.tsv, so `DESCRIPTIVE.tsv` has none.

**Own functions.** All 73 rows are byte-equal to Fable.exe, with the same callees.

**Checks before the gate.** Kit applied at 293b429618: pre-check PASS; step 4: 75 of 75 rows; step 4c: 2,558 references, 0 BAD, 16 stand-in names as at HEAD; step 4d: 74 rows, 0 differ; step 6b: exit code 0, 0 clashes, 2 strong copies as at HEAD; step 7b (link of the owners' new objects): 0 symbols defined twice that HEAD does not have.
Class tables, gate step 6: 65 OK, 9 BETTER. Behaviour tests, `logs/kit_tests.log`: 74 rows, 0 not PASS.

**Predicted tracker moves.** `EXPECTED_MOVES.tsv` was predicted before the build. Lines that the pre-check showed to be wrong were corrected for the cause in this table, and for no other reason:

| Rows | Predicted | Now | Cause |
|---|---|---|---|
| 0x007D26E0 | no line | split_unknown->split_fixable | the own name is a PDB name; a caller outside the kit still has an old name: 0x007D2740 |

**Selection (step 7d).** The three homes 0x0044C0C0, 0x004663E7 and 0x004E1722 go from strong to pick-any with a line in `HOME_CHANGE.tsv`. The deleting destructors and the std:: template functions of the kit go to pick-any as well, by the rule of the language, and need none: 0x0046642A, 0x004D8427, 0x004DBCB0, 0x004DBCFD, 0x004DD583, 0x004DD5C4, 0x004DFAC5, 0x004DFAE3 and the others of the row table with such names.

**Copies that differ and stay as at HEAD.** Two rows of the kit use copies that differ from their homes. They are the same copies as at HEAD, none carries a name that this kit gives, and no edit here touches them. In 0x007D24F0 the compiler's own assignment operators use a copy of `CDefClassBase::operator=` (home 0x00431F10, 102 bytes for 77). 0x00F2D6E0 `CScriptDef::Transfer` uses template copies of the homes 0x0043336A, 0x0046591D, 0x00569FE0, 0x005815D6, 0x00F33B90, 0x00F33E50, 0x00F342B0, 0x00F34330, 0x00F349B0, 0x00F349F0 and 0x00F351F0: it expands the transfer code of eleven member types in one unit. They are open work of the kit that writes this function on the shared transfer header. The unused ones are `_M_clear` of `vector<CShoveHaPennyRegionDef>` (home 0x004EAF10) in 0x007D23B0 and 0x007D24F0, and in 0x00F2D6E0 `clear` of `vector<CCharString>` (home 0x00485FE8) and the constructor `CScriptDef()` (home 0x00F28F90, see item 11).

**Open, as at HEAD.** Nine landed callers outside the kit still use a stand-in name, as at HEAD (every call in Fable.exe was looked up in the landed objects): 0x004E9AD3, 0x004E9C63, 0x004ED353 and 0x004ED437 for 0x004E9C39 (`_Construct` with one template parameter), 0x004EAAD0, 0x004EACBB and 0x004EDDF9 for 0x004EAC30, 0x004EAE1E for 0x004EAF7E, and 0x007D2740 for 0x007D26E0 (`resize`). They are vector functions with local container classes and stand in later kits for the vector functions (`OPEN_CALLERS.tsv` lists each with its home, both names and the kit). `CCardPositionsDef` (0x004EBDF1, 0x004EBE96, 0x004F9DF8, table 0x012439DC) stays as it is: in 0x004F9DF8, which calls the destructor out of line, VC7.1 also calls it in the copy of the deleting destructor (28 bytes for 38). The wrapper table 0x012CCC50 of `CFireHeartPatternDef` stays short in 0x00F342B0: with the shared class that row keeps its bytes only in a form that adds three unused copies which differ. Its four wrapper functions 0x00F33D00, 0x00F33D20, 0x00F33D40 and 0x00F33D70 keep their landed names until then. 0x00F344C0, the default constructor of `CFeatDef`, still writes the table 0x012FB778 with a class of its own: Fable.exe expands the constructor of `CSubDefClassBase` in it and calls that of `CDefClassBase`. With the shared classes the object then holds a new unused copy of 0x0044C0C0 that differs (18 bytes for 29); the two forms that give the right copy expand both constructors, and the function has 56 bytes for 39.

**Not checked.** The order of functions in a linked image.

## Landing

- Queue subject: `land: definition classes and their vectors write whole class tables, 73 rows (C_DEFTAB_6)`
- Body: `Constructors, copy constructors and STLport vector functions of small definition classes stand on the shared headers now, and each class table they write has all 25 slots of Fable.exe. Six deleting destructors and three virtual functions take their PDB names.`
