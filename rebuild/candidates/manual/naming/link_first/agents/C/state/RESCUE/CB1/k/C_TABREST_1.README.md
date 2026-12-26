# C_TABREST_1: the creature definition, the script definition manager, the heap base and a sound bank write whole class tables

Account C link-first kit, 14 rows. 14 are edited. 0 are unwind rows that include an edited file; only comment lines change in them: the first names the parent function by its present name, or a sentence says which object the code destroys. @@THINJOIN@@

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

- **0x006765A0** builds the creature definition with the shared engine/CCreatureDef.h, CCreatureStatsDef.h, CWoundMorphs.h, CRandomAppearanceMorph.h and CExpressionSet.h. Its own copies of these classes are gone. The constructors of the definition base classes are expanded, and so is the constructor of `CCreatureStatsDef`, which both PDBs mark as compiler-generated and which no header declares. The destructor 0x006768F0 stands in the same file with an empty body, as both PDBs mark it as written; the deleting destructor 0x006768D0 is written by VC7.1.
  Two lines in this file are not the game's text. `CCountedPointer<CCreatureStatsDef>::Reset` is declared there as a specialization, because its landed home 0x00673500 is a strong function; Fable.exe calls it at 0x006766FF and 0x00676711. `BuildCreatureStats`, marked as scaffolding, builds a `CCreatureStatsDef` once in size mode. VC7.1 writes that class's deleting destructor in the mode of the place where the class is first built, and slot 0 of the table 0x012321AC holds the size form (0x0044F90F, `pop ecx`). Without it the copy in this file has two bytes more and the slot's function is not the one of Fable.exe.
- **0x006768C0** is the member `CCreatureDef::GetSizeofClass`, slot 20 of the table, and returns `sizeof(CCreatureDef)`. At HEAD it was a free function with the number 232.
- **0x00CD3F00**, 0x00CD3EC0, 0x00CD3EE0 and 0x00CD4330 (constructor, destructor, error callback, deleting destructor) are one file on engine/CScriptDefinitionManager.h. Ego_r.pdb has the four in one object file in the order of Fable.exe.
- **0x00F36C60** to 0x00F36CF0, the five functions of `CDynamicObjectHeapBase`, are one file on engine/CDynamicObjectHeap.h. Both PDBs have them in lib_object_heap.obj.
- **0x00A0BDF0** is a thin row of the landed constructor 0x00A0BAC0, which writes the table of `CSoundBankLH`. The constructor's file does not change.

## Names

All names are those of the PDBs. `CCreatureDef::GetSizeofClass` stands in the name set of FableWin.pdb only (one PDB); the class records of both PDBs declare the override.

- 0x0143E964 is `CDynamicObjectHeapBase::HeapList`, a private static member (Ego_r, FableWin, Ego_d); at HEAD it was `g_pHeapList_0143e964`. Fable.exe refers to it at 0x00F36C6A, 0x00F36C74 and 0x00F36CC3, which are the two rows 0x00F36C60 and 0x00F36CC0. No other landed row binds it. Its line in rebuild/oracles/data_vas.tsv is @@DATAVAS@@
- 0x00F36CC0 `RefCountedReleaseAllHeaps` is `__fastcall` in the PDBs (`SIXXZ`); at HEAD the row had it as `__cdecl`. Fable.exe has no reference to it, no landed row calls it, and engine/CDynamicObjectHeap.h declares it as `__fastcall` already. So no caller has to follow.
- 0x00F36C90 is `~CDynamicObjectHeapBase`. Its landed callers use that name at HEAD already.

Renamed functions of the kit:

- 0x006768C0 `CCreatureDef::GetSizeofClass` (at HEAD `?CCreatureDef_GetSizeofClass@@YIHXZ`)
- 0x006768D0 `CCreatureDef::`scalar_deleting_destructor'` (at HEAD `?CCreatureDef_scalar_deleting_destructor@@YIPAXPAVCCreatureDef@@HI@Z`)
- 0x00F36C90 `CDynamicObjectHeapBase::~CDynamicObjectHeapBase` (at HEAD `??1T@@QAE@XZ`)
- 0x00F36CC0 `CDynamicObjectHeapBase::RefCountedReleaseAllHeaps` (at HEAD `?RefCountedReleaseAllHeaps@CDynamicObjectHeapBase@@SAXXZ`)

## Headers

Two shared headers change, each by one opt-in that is off by default and that only rows of this kit set:

- engine/CCreatureDef.h: FABLE_RETAIL_CCREATUREDEF_DTOR declares `~CCreatureDef` 0x006768F0.
- engine/CDefinitionManager.h: FABLE_RETAIL_CDEFINITIONMANAGER_CTOR declares the constructor 0x009B0470, `CDefinitionManager(const CWideString&, void (__fastcall*)(const CCharString&))`, as both PDBs spell it. C_R3HDR_1 of account C holds a claim on this header too.

## Compiler flags

No row changes its compiler flags.

## Callers

No landed caller keeps an old name of a function of this kit.

## Thin rows

These rows include the file that emits their function, and have no code of their own:

- 0x006768D0, 0x006768F0 of 0x006765A0
- 0x00A0BDF0 of 0x00A0BAC0
- 0x00CD3EC0, 0x00CD3EE0, 0x00CD4330 of 0x00CD3F00
- 0x00F36C90, 0x00F36CA0, 0x00F36CC0, 0x00F36CF0 of 0x00F36C60

## Proof

- **Bytes.** Every row's own function was compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length. All are equal, and every call and data reference with a known name goes to the address it has in Fable.exe.
- **Tables.** @@TABLES@@
- **Copies that the rows use.** @@COPIES@@
- **Copies outside the kit (step 6b).** @@OUTSIDE@@
- **Selection change (step 7d).** @@SELG@@
- **Step 7b (owner link).** @@STEP7B@@
- **Tests.** @@TESTS@@
- **Rows that include the headers or a changed source (--headers).** @@INCL@@
- **Local models.** @@LOCALS@@

**Names closed.** @@MOVES@@

**NONAME lines** (calls to a name without a home, in the objects of the rows): @@NONAMEX@@

**Signature check** (pdb_sig_check.py): @@SIGS@@

**LEFT.tsv.** @@LEFTX@@

**Open work.** - In Fable.exe `~CCreatureDef` 0x006768F0 stands behind its deleting destructor. That order would fit a body written in the class. No second place that expands it is known, so the row keeps HEAD's strong selection.
- The table 0x01246020 (`CObserver`) in 0x0052D9E0 stays wrong for now. The shared class gives the right table, but then the row becomes the strong home of a function that three other landed files hold as a copy. It needs a kit of its own with those rows (0x0052E2F0, 0x00532D90, 0x005954AD).
- 0x00CD3EF0 stands between the rows of `CScriptDefinitionManager`; it returns the static at 0x0143E920. Ego_r.pdb has `CScriptDefinitionManager::Get` at that place, 6 bytes. The row is landed as a free function `GetGlobal` and corrects no table, so it waits for a names kit.

**Not checked.** The game was not run.

## Landing

- Queue subject: land: the creature definition, the script definition manager and the heap base write whole class tables, 14 rows
- Body: 14 rows, 14 of them edited. Fourteen rows stand on the shared headers in place of local classes, so VC7.1 writes the whole class tables of CCreatureDef, CCreatureStatsDef, CScriptDefinitionManager, CDynamicObjectHeapBase and CSoundBankLH. The list of heaps, two functions and two destructors get their names from the PDBs.
