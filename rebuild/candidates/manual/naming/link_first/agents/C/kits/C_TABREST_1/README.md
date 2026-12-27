# C_TABREST_1: the creature definition, the script definition manager, the heap base and a sound bank write whole class tables

Account C link-first kit, 15 rows. 15 are edited. 0 are unwind rows that include an edited file; only comment lines change in them: the first names the parent function by its present name, or a sentence says which object the code destroys. 

## Why

These were the last rows of the interface, definition and sound groups that wrote a wrong class table and stood in no other kit. Each had a class of its own in the row, with one virtual function or two, so VC7.1 wrote a table of one or two slots. The rows now use the shared headers, and the constructor's file writes the whole table.

## The class tables

Each table was read from Fable.exe, slot by slot; it ends before the first word that is no address of code, or before the next table that code stores. "At HEAD" is the number of slots that the landed rows write.

| Class | Table | Slots in Fable.exe | At HEAD | Now | Rows of the kit that write or store it |
|---|---|---|---|---|---|
| `CCreatureStatsDef` | 0x012321AC | 25 | 1,25 | 25 | 0x006765A0 |
| `CCreatureDef` | 0x0125B43C | 25 | 1 | 25 | 0x006765A0 0x006768D0 0x006768F0 |
| `CSoundBankLH` | 0x0129C9DC | 12 | 1,12 | 12 | 0x00A0BDF0 |
| `CScriptDefinitionManager` | 0x012C2648 | 3 | 1,3 | 3 | 0x00CD3EC0 0x00CD3F00 0x00CD4330 |
| `CDynamicObjectHeapBase` | 0x01301CD4 | 2 | 1,2 | 2 | 0x00F36C60 0x00F36C90 0x00F36CF0 |

The deleting destructor's slot holds a `??_E` name in our objects and the deleting destructor in Fable.exe: VC7.1 writes the table that way and the linker takes the `??_G` function for it.

Slots:

- `CCreatureStatsDef` 0x012321AC: 0 0x0044F90F, 1 0x0042D930, 2 0x009ACE90, 3 0x009FBEF0, 4 0x0042D950, 5 0x0042D960, 6 0x0042D970, 7 0x0042D980, 8 0x009FBF00, 9 0x009FBF10, 10 0x0042DA10, 11 0x0042DA20, 12 0x0042DA30, 13 0x0042DA40, 14 0x0042DA60, 15 0x0042DA50, 16 0x0042DA70, 17 0x0042DA80, 18 0x004525E9, 19 0x00453B48, 20 0x0044C33F, 21 0x009ACAB0, 22 0x009ACB20, 23 0x0042DA90, 24 0x0042DAA0
- `CCreatureDef` 0x0125B43C: 0 0x006768D0, 1 0x0042D930, 2 0x009ACE90, 3 0x009FBEF0, 4 0x0042D950, 5 0x0042D960, 6 0x0042D970, 7 0x0042D980, 8 0x009FBF00, 9 0x009FBF10, 10 0x0042DA10, 11 0x0042DA20, 12 0x0042DA30, 13 0x0042DA40, 14 0x0042DA60, 15 0x0042DA50, 16 0x0042DA70, 17 0x0042DA80, 18 0x00675E20, 19 0x00676A50, 20 0x006768C0, 21 0x009ACAB0, 22 0x009ACB20, 23 0x0042DA90, 24 0x0042DAA0
- `CSoundBankLH` 0x0129C9DC: 0 0x00A0BDF0, 1 0x00A0B630, 2 0x00A0B6C0, 3 0x00A0B6E0, 4 0x00A0BA20, 5 0x00A0B8D0, 6 0x00A0B900, 7 0x00A0B980, 8 0x00A0B990, 9 0x00A0BA40, 10 0x00A0BDE0, 11 0x00A0B8E0
- `CScriptDefinitionManager` 0x012C2648: 0 0x00CD4330, 1 0x009FC540, 2 0x00CD3F50
- `CDynamicObjectHeapBase` 0x01301CD4: 0 0x00F36CF0, 1 0x00BFEA08

No row outside this kit holds one of these tables with a wrong slot.

## What was wrong at HEAD, slot by slot

| Table | Row | Slots at HEAD | What was wrong |
|---|---|---|---|
| 0x0125B43C `CCreatureDef`, 25 slots | 0x006765A0 | 1 | slot 0 named a made-up `CResource::v00` in place of the deleting destructor 0x006768D0; slots 1 to 24 were missing |
| | 0x006768F0 | 1 | slot 0 was right; slots 1 to 24 were missing |
| 0x012321AC `CCreatureStatsDef`, 25 slots | 0x006765A0 | 1 | slot 0 named the same `CResource::v00` in place of the deleting destructor 0x0044F90F; slots 1 to 24 were missing |
| 0x012C2648 `CScriptDefinitionManager`, 3 slots | 0x00CD3F00 | 1 | slot 0 named a made-up `v00` in place of the deleting destructor 0x00CD4330; slots 1 and 2 were missing |
| | 0x00CD4330 | 1 | slot 0 was right; slots 1 and 2 were missing |
| 0x01301CD4 `CDynamicObjectHeapBase`, 2 slots | 0x00F36C60 | 1 | slot 0 named a made-up `v00` in place of the deleting destructor 0x00F36CF0; slot 1 was missing |
| | 0x00F36C90 | 1 | the class was called `T`, and slot 0 named its `Method`; slot 1 was missing |
| | 0x00F36CF0 | 2 | slot 1 named a made-up `FreeAllBlocks`; in Fable.exe it is the stub for a pure virtual function (0x00BFEA08) |
| 0x0129C9DC `CSoundBankLH`, 12 slots | 0x00A0BDF0 | 1 | slot 0 was right; slots 1 to 11 were missing |

The slots that were missing for `CCreatureDef` have these numbers and names now: 18 `Transfer` 0x00675E20, 19 `Copy` 0x00676A50 and 20 `GetSizeofClass` 0x006768C0 are its own; for `CCreatureStatsDef` the same three are 0x004525E9, 0x00453B48 and 0x0044C33F. All others come from `CDefClassBase`, `CResource` and `CIVCountedPointeeBase` and stand in the list above.

## What changes in the code

- **0x006765A0** builds the creature definition with the shared engine/CCreatureDef.h, CCreatureStatsDef.h, CWoundMorphs.h, CRandomAppearanceMorph.h and CExpressionSet.h. Its own copies of these classes are gone. The constructors of the definition base classes are expanded, and so is the constructor of `CCreatureStatsDef`, which both PDBs mark as compiler-generated and which no header declares.
  The four `Reset` functions of the counted pointers are only declared (an existing switch of engine/CCountedPointer.h): Fable.exe calls all four, 0x00675060, 0x00676840, 0x006750D0 and 0x00673500. The last line of the file puts VC7.1 into size mode, because it writes the members of the maps at the end of the file and Fable.exe has them in the size form (0x00430022, 0x0043020A, 0x004506ED).
  One function in this file is not the game's text. `BuildCreatureStats`, marked as scaffolding, builds a `CCreatureStatsDef` once in size mode. VC7.1 writes that class's deleting destructor in the mode of the place where the class is first built, and slot 0 of the table 0x012321AC holds the size form (0x0044F90F, `pop ecx`). Without it the copy in this file has two bytes more and the slot's function is not the one of Fable.exe.
- **0x006768F0**, the destructor, has an empty body on the same headers, as both PDBs mark it as written. All its code is the destruction of the members and bases. VC7.1 writes the deleting destructor 0x006768D0 in this file and in the constructor's file, both times equal to Fable.exe. The row includes this file, because it calls this destructor. With the constructor's file it would also gain an unused copy of the constructor of `CHeroAbilityStatWeight`, which is compared with 0x0045326D, the constructor of the map: the landed 0x00458AA7 (`CHeroCombatDef::CHeroCombatDef`) binds that address under the wrong name. That name waits for the header kit named below.
- **0x006768C0** is the member `CCreatureDef::GetSizeofClass`, slot 20 of the table, and returns `sizeof(CCreatureDef)`. At HEAD it was a free function with the number 232.
- **0x00CD3F00**, 0x00CD3EC0, 0x00CD3EE0 and 0x00CD4330 (constructor, destructor, error callback, deleting destructor) are one file on engine/CScriptDefinitionManager.h. Ego_r.pdb has the four in one object file in the order of Fable.exe.
- **0x00F36C60** to 0x00F36CF0, the five functions of `CDynamicObjectHeapBase`, are one file on engine/CDynamicObjectHeap.h. Both PDBs have them in lib_object_heap.obj.
- **0x00A0BDF0** is a thin row of the landed constructor 0x00A0BAC0, which writes the table of `CSoundBankLH`. The constructor's file does not change.
- **0x00458B9D**, `~CHeroCombatDef`, writes no class table. It is in the kit because it named two tree destructors wrongly: 0x004517A4 was bound as `~CHeroAbilityStatWeight` and 0x00451763 as `~CHeroAbilityStatPackage`. With the real `CCreatureDef`, the files of 0x006765A0 and 0x006768F0 hold an unused copy of `~CHeroAbilityStatWeight`, and it was compared with the wrong function. The row now uses the complete class of engine/CHeroCombatDef.h and names the two tree destructors as their landed homes do. The destructor is not written, because both PDBs mark it compiler-generated: Fable.exe stores no class table in it, and with a written destructor VC7.1 stores one (130 bytes against 124). `EmitHeroCombatDefDestructor`, marked as scaffolding, makes VC7.1 write it. The row's local classes `CPODVector`, `CFloatRange`, `CHeroAbilityStatWeight`, `CHeroAbilityStatPackage` and `CHeroCombatDef`, the last with `__declspec(novtable)`, are gone.

  The two stat classes have destructors of their own in Fable.exe, five bytes each: 0x004536A4 is `jmp 0x00451763` and 0x00453687 is `jmp 0x004517A4`. The object definition_manager.obj in FableWin.pdb has the four functions in the order `~CHeroAbilityStatWeight`, `CHeroAbilityStatWeight()`, `CHeroAbilityStatPackage()`, `~CHeroAbilityStatPackage`. Fable.exe has the same order: 0x00453687, 0x0045368C, 0x00453698, 0x004536A4. The two constructors there only call the constructor of the map (0x0045326D and 0x0045324F). The destructors of the maps themselves are other jumps, 0x00453286 and 0x00453268, beside the constructors of the maps. No row stands at 0x00453687 and 0x004536A4.

  `~CHeroAbilityStatPackage` gets the address 0x004536A4 from this kit (TABLE_CHANGES.tsv). That changes the comparison of two landed rows outside the kit, 0x00458C4A and 0x00458C66: each holds an unused copy of it, five bytes. Before, it was compared with 0x00451763 (23 bytes) and was different; now it is compared with 0x004536A4 and is equal. `~CHeroAbilityStatWeight` gets no address yet: the unused copies in 0x006765A0, 0x006768D0 and 0x006768F0 have the speed form (66 bytes), and the kit would have to change these files only for that name. It waits for the header kit named below.

  | Function | Ego_r.pdb | FableWin.pdb | `Alloc` row of the class | Reference in Fable.exe | Expanded in Fable.exe |
  |---|---|---|---|---|---|
  | `~CHeroCombatDef` 0x00458B9D | compiler-generated | compiler-generated | 0x00462433 | the call 0x00458B84 in the deleting destructor 0x00458B81 | no place found |

## Names

All names are those of the PDBs. `CCreatureDef::GetSizeofClass` stands in the name sets of Ego_r.pdb and FableWin.pdb, and the class records of both declare the override.

- 0x0143E964 is `CDynamicObjectHeapBase::HeapList`, a protected static member (Ego_r, FableWin, Ego_d); at HEAD it was `g_pHeapList_0143e964`. Fable.exe refers to it at 0x00F36C6A, 0x00F36C74 and 0x00F36CC3, which are the two rows 0x00F36C60 and 0x00F36CC0. No other landed row binds it. Its line in rebuild/oracles/data_vas.tsv is written again from the bindings by crawl/build_data_vas.py at the landing; the line in the kit's TABLE_CHANGES.tsv gives it the new name.
- 0x00F36CC0 `RefCountedReleaseAllHeaps` is `__fastcall` in the PDBs (`SIXXZ`); at HEAD the row had it as `__cdecl`. Fable.exe has no reference to it, no landed row calls it, and engine/CDynamicObjectHeap.h declares it as `__fastcall` already. So no caller has to follow.
- 0x00F36C90 is `~CDynamicObjectHeapBase`. Its landed callers use that name at HEAD already.

Renamed functions of the kit:

- 0x006768C0 `CCreatureDef::GetSizeofClass` (at HEAD `?CCreatureDef_GetSizeofClass@@YIHXZ`)
- 0x006768D0 `CCreatureDef::`scalar_deleting_destructor'` (at HEAD `?CCreatureDef_scalar_deleting_destructor@@YIPAXPAVCCreatureDef@@HI@Z`)
- 0x00F36C90 `CDynamicObjectHeapBase::~CDynamicObjectHeapBase` (at HEAD `??1T@@QAE@XZ`)
- 0x00F36CC0 `CDynamicObjectHeapBase::RefCountedReleaseAllHeaps` (at HEAD `?RefCountedReleaseAllHeaps@CDynamicObjectHeapBase@@SAXXZ`)

## Headers

Three shared headers change, each by one opt-in that is off by default and that only rows of this kit set:

- engine/CCreatureDef.h: FABLE_RETAIL_CCREATUREDEF_DTOR declares `~CCreatureDef` 0x006768F0.
- engine/CDefinitionManager.h: FABLE_RETAIL_CDEFINITIONMANAGER_CTOR declares the constructor 0x009B0470, `CDefinitionManager(const CWideString&, void (__fastcall*)(const CCharString&))`, as both PDBs spell it. C_R3HDR_1 of account C holds a claim on this header too.
- engine/CHeroCombatDef.h: FABLE_RETAIL_CHEROCOMBATDEF_IMPLICIT_DTOR takes the declaration of `~CHeroCombatDef` out of the complete class. The assert below it keeps its number.

## Compiler flags

No row changes its compiler flags.

## Callers

No landed caller keeps an old name of a function of this kit.

## Thin rows

These rows include the file that emits their function, and have no code of their own:

- 0x006768D0 of 0x006768F0
- 0x00A0BDF0 of 0x00A0BAC0
- 0x00CD3EC0, 0x00CD3EE0, 0x00CD4330 of 0x00CD3F00
- 0x00F36C90, 0x00F36CA0, 0x00F36CC0, 0x00F36CF0 of 0x00F36C60

## Proof

- **Bytes.** Every row's own function was compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length. All are equal, and every call and data reference with a known name goes to the address it has in Fable.exe.
- **Tables.** 13 objects of the kit hold class tables. Every slot and every length agrees with Fable.exe (vtgate2.py, vtown.py), and slot 0 of each table was read apart (slot0.py). Each table that leaves a row has its line in VT_GONE.tsv.
- **Copies that the rows use.** usedcopies.py: 0 used copies differ from their home. Unused copies that differ: `??0CHeroAbilityStatWeight` in 0x006765A0, as at HEAD (compared with 0x0045326D, see the open points), and `??1CHeroAbilityStatWeight` in 0x006765A0, 0x006768D0 and 0x006768F0. In 0x006768F0 it stands at HEAD too; in the other two it is new. The check compares it with 0x004517A4, the address that the name loses with this kit, and nothing in the objects refers to it. The compiler writes it, because the class `CCreatureDef` has a member of that type. In size mode it is five bytes, in speed mode 66; both only destroy the map.
- **Copies outside the kit (step 6b).** 0 clashes, 0 copies that differ.
- **Selection change (step 7d).** 2 homes, 0x00458B9D, 0x006768D0, go from strong to pick-any. 0x006768D0 is a deleting destructor, which VC7.1 always makes pick-any. 0x00458B9D stands in HOME_CHANGE.tsv and on the MAY list of home_change.py. No other home changes.
- **From pick-any to strong (selback.py).** At HEAD the object of 0x00CD4330 held a pick-any copy of `CScriptDefinitionManager::CScriptDefinitionManager` 0x00CD3F00, and that of 0x00F36CC0 one of `CDynamicObjectHeapBase::RefCountedRelease` 0x00F36CA0; now they hold them strong. Both are thin rows: 0x00CD4330 includes the file of 0x00CD3F00, and 0x00F36CC0 the file of 0x00F36C60, which emits 0x00F36CA0. The two homes were strong at HEAD too. The linker takes the home, and step 7b shows no gained double definition.
- **Step 7b (owner link).** No unresolved name and no double definition is gained.
- **Correction, 2026-12-27, after the landing (afa8ba2b13), to the next line:** the kit has two test files, of which that of 0x00F36CC0 changes too (names); the next line calls it "as at HEAD".
- **Tests.** 15 rows have a test and pass it with the text of the kit (kit_tests.log). The test of 0x006768C0 includes the row's source. The other fourteen run a model of the function on the host, as at HEAD, and do not link the row; for them the proof is the comparison of the bytes.
- **Rows that include the headers or a changed source (--headers).** 2665 landed rows outside the kit include one of the 3 changed headers. In none of them does the text after the preprocessor change (hdreq.py, the comparison of gate step 4b).
- **Local models.** local_models.py: 15 sources, 0 new models. No row lays a local class over another object by a cast (viewcheck: 0).

**Names closed.** EXPECTED_MOVES.tsv has 10 addresses that got a name: 8 end as agree_pdb, 2 end as agree_std.

**NONAME lines** (calls to a name without a home, in the objects of the rows): none.

**Signature check** (pdb_sig_check.py): 0 names with another PDB signature.

**LEFT.tsv.** No line: all 15 rows proved.

**Open work.**

- In Fable.exe `~CCreatureDef` 0x006768F0 stands behind its deleting destructor. That order would fit a body written in the class. No second place that expands it is known, so the row keeps HEAD's strong selection.
- The table 0x01246020 (`CObserver`) in 0x0052D9E0 stays wrong for now. The shared class gives the right table, but then the row becomes the strong home of a function that three other landed files hold as a copy. It needs a kit of its own with those rows (0x0052E2F0, 0x00532D90, 0x005954AD).
- `~CHeroAbilityStatWeight` is 0x00453687 (see above), and the constructors of the two stat classes, `??0CHeroAbilityStatWeight@@QAE@XZ` and `??0CHeroAbilityStatPackage@@QAE@XZ`, are 0x0045368C and 0x00453698, landed as the made-up `CStringOwner_0045368c` and `CStringOwner_00453698`; 0x00458AA7 and 0x00458C19 bind the constructors of the maps, 0x0045326D and 0x0045324F, under the names of the classes.
- engine/CHeroCombatDef.h still declares three functions that both PDBs mark compiler-generated: the default constructor (landed as 0x00458AA7), the copy constructor and `operator=` (0x00461F7C). No row of this kit touches one of them; they wait for the header kit after the tables (R1).
- 0x00CD3EF0 stands between the rows of `CScriptDefinitionManager`; it returns the static at 0x0143E920. Ego_r.pdb has `CScriptDefinitionManager::Get` at that place, 6 bytes. The row is landed as a free function `GetGlobal` and corrects no table, so it waits for a names kit.

**Not checked.** The game was not run.

**Gate.** The full gate passed on FullDecomp-C bba6f15bd2; stage sha e6e51a0f9611e3e31a40fac4e185936e7f7cd798.

## Landing

- Queue subject: land: the creature definition, the script definition manager and the heap base write whole class tables, 15 rows
- Body: 15 rows, 15 of them edited. Fourteen rows stand on the shared headers in place of local classes, so VC7.1 writes the whole class tables of CCreatureDef, CCreatureStatsDef, CScriptDefinitionManager, CDynamicObjectHeapBase and CSoundBankLH. The list of heaps, two functions and two destructors get their names from the PDBs. One destructor names the two tree destructors that it calls by their landed names.
