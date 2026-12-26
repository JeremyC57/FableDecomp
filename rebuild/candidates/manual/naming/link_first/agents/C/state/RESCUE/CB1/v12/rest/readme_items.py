TITLE='the creature definition, the script definition manager, the heap base and a sound bank write whole class tables'
TN={}
WHY='''These were the last rows of the interface, definition and sound groups that wrote a wrong class table and stood in no other kit. Each had a class of its own in the row, with one virtual function or two, so VC7.1 wrote a table of one or two slots. The rows now use the shared headers, and the constructor's file writes the whole table.'''
MORE=[('0125b43c','CCreatureDef','006765a0 006768d0 006768f0'),('012321ac','CCreatureStatsDef','006765a0'),('012c2648','CScriptDefinitionManager','00cd3ec0 00cd3f00 00cd4330'),('01301cd4','CDynamicObjectHeapBase','00f36c60 00f36c90 00f36cf0'),('0129c9dc','CSoundBankLH','00a0bdf0')]
OUTTEXT='''No row outside this kit holds one of these tables with a wrong slot.'''
ITEMS=['''## What was wrong at HEAD, slot by slot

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

The slots that were missing for `CCreatureDef` have these numbers and names now: 18 `Transfer` 0x00675E20, 19 `Copy` 0x00676A50 and 20 `GetSizeofClass` 0x006768C0 are its own; for `CCreatureStatsDef` the same three are 0x004525E9, 0x00453B48 and 0x0044C33F. All others come from `CDefClassBase`, `CResource` and `CIVCountedPointeeBase` and stand in the list above.''','''## What changes in the code

- **0x006765A0** builds the creature definition with the shared engine/CCreatureDef.h, CCreatureStatsDef.h, CWoundMorphs.h, CRandomAppearanceMorph.h and CExpressionSet.h. Its own copies of these classes are gone. The constructors of the definition base classes are expanded, and so is the constructor of `CCreatureStatsDef`, which both PDBs mark as compiler-generated and which no header declares. The destructor 0x006768F0 stands in the same file with an empty body, as both PDBs mark it as written; the deleting destructor 0x006768D0 is written by VC7.1.
  Two lines in this file are not the game's text. `CCountedPointer<CCreatureStatsDef>::Reset` is declared there as a specialization, because its landed home 0x00673500 is a strong function; Fable.exe calls it at 0x006766FF and 0x00676711. `BuildCreatureStats`, marked as scaffolding, builds a `CCreatureStatsDef` once in size mode. VC7.1 writes that class's deleting destructor in the mode of the place where the class is first built, and slot 0 of the table 0x012321AC holds the size form (0x0044F90F, `pop ecx`). Without it the copy in this file has two bytes more and the slot's function is not the one of Fable.exe.
- **0x006768C0** is the member `CCreatureDef::GetSizeofClass`, slot 20 of the table, and returns `sizeof(CCreatureDef)`. At HEAD it was a free function with the number 232.
- **0x00CD3F00**, 0x00CD3EC0, 0x00CD3EE0 and 0x00CD4330 (constructor, destructor, error callback, deleting destructor) are one file on engine/CScriptDefinitionManager.h. Ego_r.pdb has the four in one object file in the order of Fable.exe.
- **0x00F36C60** to 0x00F36CF0, the five functions of `CDynamicObjectHeapBase`, are one file on engine/CDynamicObjectHeap.h. Both PDBs have them in lib_object_heap.obj.
- **0x00A0BDF0** is a thin row of the landed constructor 0x00A0BAC0, which writes the table of `CSoundBankLH`. The constructor's file does not change.''']
NAMETEXT='''All names are those of the PDBs. `CCreatureDef::GetSizeofClass` stands in the name set of FableWin.pdb only (one PDB); the class records of both PDBs declare the override.

- 0x0143E964 is `CDynamicObjectHeapBase::HeapList`, a private static member (Ego_r, FableWin, Ego_d); at HEAD it was `g_pHeapList_0143e964`. Fable.exe refers to it at 0x00F36C6A, 0x00F36C74 and 0x00F36CC3, which are the two rows 0x00F36C60 and 0x00F36CC0. No other landed row binds it. Its line in rebuild/oracles/data_vas.tsv is @@DATAVAS@@
- 0x00F36CC0 `RefCountedReleaseAllHeaps` is `__fastcall` in the PDBs (`SIXXZ`); at HEAD the row had it as `__cdecl`. Fable.exe has no reference to it, no landed row calls it, and engine/CDynamicObjectHeap.h declares it as `__fastcall` already. So no caller has to follow.
- 0x00F36C90 is `~CDynamicObjectHeapBase`. Its 18 landed callers use that name at HEAD already.'''
HDRTEXT='''Two shared headers change, each by one opt-in that is off by default and that only rows of this kit set:

- engine/CCreatureDef.h: FABLE_RETAIL_CCREATUREDEF_DTOR declares `~CCreatureDef` 0x006768F0.
- engine/CDefinitionManager.h: FABLE_RETAIL_CDEFINITIONMANAGER_CTOR declares the constructor 0x009B0470, `CDefinitionManager(const CWideString&, void (__fastcall*)(const CCharString&))`, as both PDBs spell it. C_R3HDR_1 of account C holds a claim on this header too.'''
FLAGTEXT='''No row changes its compiler flags.'''
CALLERS='''No landed caller keeps an old name of a function of this kit.'''
OPEN='''- In Fable.exe `~CCreatureDef` 0x006768F0 stands behind its deleting destructor. That order would fit a body written in the class. No second place that expands it is known, so the row keeps HEAD's strong selection.
- The table 0x01246020 (`CObserver`) in 0x0052D9E0 stays wrong for now. The shared class gives the right table, but then the row becomes the strong home of a function that three other landed files hold as a copy. It needs a kit of its own with those rows (0x0052E2F0, 0x00532D90, 0x005954AD).
- 0x00CD3EF0 stands between the rows of `CScriptDefinitionManager`; it returns the static at 0x0143E920. Ego_r.pdb has `CScriptDefinitionManager::Get` at that place, 6 bytes. The row is landed as a free function `GetGlobal` and corrects no table, so it waits for a names kit.'''
SUBJECT='the creature definition, the script definition manager and the heap base write whole class tables'
BODY='Fourteen rows stand on the shared headers in place of local classes, so VC7.1 writes the whole class tables of CCreatureDef, CCreatureStatsDef, CScriptDefinitionManager, CDynamicObjectHeapBase and CSoundBankLH. The list of heaps, two functions and two destructors get their names from the PDBs.'
