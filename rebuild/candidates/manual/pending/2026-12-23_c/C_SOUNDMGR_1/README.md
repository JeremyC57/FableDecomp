# C_SOUNDMGR_1: the sound manager's classes write whole class tables

Account C link-first kit, 50 rows. 50 are edited; 13 of these have no code of their own any more and include the file that writes them. 

At HEAD the rows of the game's sound manager (CSoundManagerLH), its emitter, its receiver, its file classes and its two allocators wrote short class tables, or tables with stand-in functions in the slots, each from a class of its own. The classes stand in six new and seven changed shared headers now, with all virtual functions in the order of Fable.exe.

## The class tables

| Class | Table | Rows of the kit that write it | Slots at HEAD | of them wrong | Slots now | of them wrong |
|---|---|---|---|---|---|---|
| CSoundManagerLH | 0x0129D2C4 | 3 | 1 | 0 | 54 | 0 |
| CBBBSoundAllocator | 0x0129D294 | 2 | 3 | 3 | 3 | 0 |
| CBBBSoundPhysicalAllocator | 0x0129D2A4 | 2 | 3 | 3 | 3 | 0 |
| CLHFileManager | 0x0129D2B4 | 1 | 2 | 2 | 2 | 0 |
| LHA::CAllocator | 0x0129D264 | 3 | 1 | 1 | 3 | 0 |
| CASoundEmitter | 0x0129E684 | 6 | 2 | 1 | 25 | 0 |
| CSoundEmitterLH | 0x0129E6EC | 6 | 1 to 2 | 1 to 2 | 25 | 0 |
| CASoundReceiver | 0x0129E754 | 4 | 2 | 1 | 5 | 0 |
| CSoundReceiverLH | 0x0129E76C | 4 | 2 | 1 | 5 | 0 |
| LHA::CFile | 0x0129F06C | 5 | 1 to 5 | 0 to 1 | 5 | 0 |
| CLHFile | 0x0129F094 | 5 | 1 to 5 | 1 | 5 | 0 |
| CLHFileCompletionCallback | 0x0129F084 | 1 | 3 | 0 | 3 | 0 |
| CThreadedFileCallback | 0x0129B388 | 1 | 3 | 0 | 3 | 0 |

"-" means that no row of the kit wrote the table at HEAD. The deleting destructor's slot holds a `??_E` name in our objects and the deleting destructor in Fable.exe: VC7.1 writes the table that way and the linker takes the `??_G` function for it.

- **0x0129E754 (CASoundReceiver)** is a class by its type descriptor. Slots 1 to 4 are `__purecall`, and the deleting destructor 0x00AACF70 stands directly behind the constructor 0x00AACF40. Nothing in Fable.exe refers to the constructor; 0x00AAD020 has it expanded.
- **0x0129E684 (CASoundEmitter)** is built the same way: constructor 0x00AAB980, deleting destructor 0x00AAB9A0, both without a caller; 0x00AAC530 and 0x00AAC580 have the constructor expanded.
- **0x0129F06C (LHA::CFile)** had the class name CFile without its namespace. RTTI and both PDBs have LHA::CFile.
- **0x0129D294 and 0x0129D2A4** are the two allocators that 0x00A3EF00 builds for the library. Their base LHA::CAllocator (0x0129D264) comes from engine/LHA_CAllocator.h, which C_PKTABLES_1 added.

**Rows outside the kit that hold one of these tables:** 0x009BDBE0 (CThreadedFileCallback, 0x0129B388) and 0x00ADD1C0 (CLHFileCompletionCallback, 0x0129F084). Both tables have all three slots there and are right. 0x0049E080 (CWorld::RenderUpdate) calls the receiver through a class CASoundReceiver of its own. It writes no table and stays as it is.

## One file for each class

| File of | holds | thin rows |
|---|---|---|
| 0x00AAC530 | both constructors and the destructor of CSoundEmitterLH | 0x00AAC4F0 0x00AAC580 0x00AACEA0, and 0x00AAB980 0x00AAB9A0 of CASoundEmitter |
| 0x00AAD020 | the constructor of CSoundReceiverLH | 0x00AAD0D0, and 0x00AACF40 0x00AACF70 of CASoundReceiver |
| 0x00ADD380 | both constructors and the destructor of CLHFile | 0x00ADD1F0 0x00ADD4A0 0x00ADD5F0, and 0x00ADD0E0 of LHA::CFile |
| 0x00A3EDE0 | the destructor of CSoundManagerLH | 0x00A41A50 |

The first and third file are joined for a reason that shows in the bytes: the deleting destructors 0x00AACEA0 (70 bytes) and 0x00ADD5F0 (84 bytes) have the destructor expanded. VC7.1 does that only where the destructor's body stands in the same file. In separate files the constructor's object holds a second form of 30 bytes that differs from Fable.exe, and the class table uses it.

## Names

| Class | Function | Address | Source |
|---|---|---|---|
| CASoundEmitter | `??_GCASoundEmitter@@UAEPAXI@Z` | 0x00AAB9A0 | RTTI class name, deleting destructor |
| CASoundReceiver | `??_GCASoundReceiver@@UAEPAXI@Z` | 0x00AACF70 | RTTI class name, deleting destructor |
| CBBBSoundAllocator | `?Malloc@CBBBSoundAllocator@@UAEPAXI@Z` | 0x00A3F960 | slot name of the base class in both PDBs |
| CBBBSoundAllocator | `?Free@CBBBSoundAllocator@@UAEXPAX@Z` | 0x00A3F970 | slot name of the base class in both PDBs |
| CBBBSoundAllocator | `??_GCBBBSoundAllocator@@UAEPAXI@Z` | 0x00A3F9C0 | RTTI class name, destructor |
| CBBBSoundPhysicalAllocator | `?Malloc@CBBBSoundPhysicalAllocator@@UAEPAXI@Z` | 0x00A3F990 | slot name of the base class in both PDBs |
| CBBBSoundPhysicalAllocator | `?Free@CBBBSoundPhysicalAllocator@@UAEXPAX@Z` | 0x00A3F9A0 | slot name of the base class in both PDBs |
| CBBBSoundPhysicalAllocator | `??_GCBBBSoundPhysicalAllocator@@UAEPAXI@Z` | 0x00A3F9E0 | RTTI class name, destructor |
| CLHFile | `?GetLength@CLHFile@@UAE_NPAI@Z` | 0x00ADD160 | slot name of the base class in both PDBs |
| CLHFile | `?GetBlockSize@CLHFile@@UAEIXZ` | 0x00ADD190 | slot name of the base class in both PDBs |
| CLHFile | `??1CLHFile@@UAE@XZ` | 0x00ADD1F0 | RTTI class name, destructor |
| CLHFile | `?BlockRead@CLHFile@@UAE_NIIIPAX0PAVCCallback@CFile@LHA@@@Z` | 0x00ADD240 | slot name of the base class in both PDBs |
| CLHFile | `?DeleteMe@CLHFile@@UAEXXZ` | 0x00ADD330 | slot name of the base class in both PDBs |
| CLHFileManager | `?CreateFileObject@CLHFileManager@@UAEPAVCFile@LHA@@PBD@Z` | 0x00AAB7A0 | descriptive |
| CLHFileManager | `?CreateFileObject@CLHFileManager@@UAEPAVCFile@LHA@@PBG@Z` | 0x00AAB7D0 | slot name of the base class in both PDBs |
| CSoundEmitterLH | `??0CSoundEmitterLH@@QAE@PAVCSoundManagerLH@@ABVC3DVector@@@Z` | 0x00AAC580 | RTTI class name, constructor |
| CSoundManagerLH | `?SetHeadroomBits@CSoundManagerLH@@UAEXK@Z` | 0x00A3E330 | Anniversary, one source |
| CSoundManagerLH | `?SetOutputConfigurationToHeadphones@CSoundManagerLH@@UAEX_N@Z` | 0x00A3E350 | Anniversary, one source |
| CSoundManagerLH | `?IsOutputConfigurationSetToHeadphones@CSoundManagerLH@@UAE_NXZ` | 0x00A3E380 | Anniversary, one source |
| CSoundManagerLH | `?FreezeAtmosMaps@CSoundManagerLH@@UAEX_N@Z` | 0x00A3E3C0 | Anniversary, one source |
| CSoundManagerLH | `?GetMusicOffset@CSoundManagerLH@@UAE_NAAM@Z` | 0x00A3E480 | Anniversary, one source |
| CSoundManagerLH | `?PlayMusic@CSoundManagerLH@@UAEXABVCWideString@@KKMMJ@Z` | 0x00A3E4B0 | Anniversary, one source |
| CSoundManagerLH | `?ExtractMetaData@CSoundManagerLH@@UAE_NABVCWideString@@PAVCBinaryFileDataWriter@@@Z` | 0x00A3E800 | descriptive |
| CSoundManagerLH | `?DestroyPEmitter@CSoundManagerLH@@UAEXPAVCASoundEmitter@@@Z` | 0x00A3EB60 | Anniversary, one source |
| CSoundManagerLH | `?StopSound@CSoundManagerLH@@UAEXK@Z` | 0x00A3EBF0 | Anniversary, one source |
| CSoundManagerLH | `?IsSoundPlaying@CSoundManagerLH@@UBE_NK@Z` | 0x00A3EC30 | Anniversary, one source |
| CSoundManagerLH | `?GetNoFreeEmitters@CSoundManagerLH@@UBEKXZ` | 0x00A3EC90 | Anniversary, one source |
| CSoundManagerLH | `?Create3DEmitter@CSoundManagerLH@@UAEPAVCASoundEmitter@@ABVC3DVector@@@Z` | 0x00A3ECB0 | Anniversary, one source |
| CSoundReceiverLH | `?MovePos@CSoundReceiverLH@@UAEXABVC3DVector@@@Z` | 0x00AACF90 | Anniversary, one source |
| CSoundReceiverLH | `?GetPos@CSoundReceiverLH@@UAEABVC3DVector@@XZ` | 0x00AACFA0 | descriptive |
| CSoundReceiverLH | `??0CSoundReceiverLH@@QAE@PAVCSoundManagerLH@@@Z` | 0x00AAD020 | RTTI class name, constructor |
| CSoundReceiverLH | `?SetPos@CSoundReceiverLH@@UAEXABVC3DVector@@@Z` | 0x00AAD060 | descriptive |
| CSoundReceiverLH | `?SetOrientation@CSoundReceiverLH@@UAEXABVC3DVector@@0@Z` | 0x00AAD090 | descriptive |
| CSoundReceiverLH | `??_GCSoundReceiverLH@@UAEPAXI@Z` | 0x00AAD0D0 | RTTI class name, deleting destructor |
| LHA::CFile | `??_GCFile@LHA@@UAEPAXI@Z` | 0x00ADD0E0 | both PDBs |
| LHA::CInitialiseMusicOptions | `?SetGainSendFader@CInitialiseMusicOptions@LHA@@QAEXI_N@Z` | 0x00C087C0 | both PDBs |
| LHA::CInitialiseMusicOptions | `??0CInitialiseMusicOptions@LHA@@QAE@XZ` | 0x00C08800 | both PDBs |
| std:: | `??1?$_List_base@PAVCASoundEmitter@@V?$allocator@PAVCASoundEmitter@@@std@@@std@@QAE@XZ` | 0x00A3FF60 | STLport template name |
| std:: | `??1?$vector@U?$pair@U?$pair@VCCharString@@V1@@std@@PAVCSoundAtmosChannelLH@@@std@@V?$allocator@U?$pair@U?$pair@VCCharString@@V1@@std@@PAVCSoundAtmosChannelLH@@@std@@@2@@std@@QAE@XZ` | 0x00A40BD0 | STLport template name |

"Anniversary" is the public symbol list of the Fable Anniversary Xbox 360 PDB, one source, as engine/CASoundManager.h uses it. The class names CSoundManagerLH, CSoundEmitterLH, CSoundReceiverLH, CASoundEmitter, CASoundReceiver, CLHFile, CLHFileManager, CBBBSoundAllocator and CBBBSoundPhysicalAllocator come from Fable.exe's own type descriptors. No PDB of the game lists them. rebuild/oracles/descriptive_names.tsv has a line for each function whose name rests on less than two sources.

OPEN_CALLERS.tsv names one landed caller outside the kit: 0x009A6610 (CSystemManager::Initialise) calls 0x00A3EF00 through a class CSoundManager of its own. The kit does not retire a name that it binds.

## Headers

New: engine/CBBBSoundAllocator.h, engine/CLHFile.h, engine/CLHFileManager.h, engine/CSoundManagerLHClass.h, engine/CSoundReceiverLH.h, engine/LHA_CFile.h.

Changed, each by a switch that is off by default:

- engine/CSoundManagerLH.h: `FABLE_RETAIL_CSOUNDMANAGERLH_CLASS`, the whole class with 54 slots.
- engine/CSoundEmitterLH.h: `FABLE_RETAIL_CSOUNDEMITTERLH_CLASS`, the constructors and the 25 slots.
- engine/CASoundEmitter.h: `FABLE_RETAIL_CASOUNDEMITTER_IMPLICIT_DTOR`, the compiler's own destructor.
- engine/CASoundManager.h: `FABLE_RETAIL_CASOUNDMANAGER_CTOR`, the constructor.
- fable_threaded_file.h: `FABLE_RETAIL_CTHREADEDFILE_ISOPEN_GETLENGTH`, IsOpen and GetLength of CThreadedFile. Both names and types come from the class record of one PDB (FableWin.pdb), and no PDB has a compiled copy of them. 0x00ADD160 and 0x00ADD190 use the shared class now.
- engine/LHA_CMusicSystem.h: `FABLE_RETAIL_LHA_CMUSICPLAYOPTIONS`, the class LHA::CMusicPlayOptions (both PDBs).
- engine/LHA_CSystem.h: `FABLE_RETAIL_LHA_CINITIALISEMUSICOPTIONS_CTOR`, two functions of LHA::CInitialiseMusicOptions (both PDBs).

No row outside the kit has a changed text after preprocessing (step 4b). The new headers stood in a local commit for the build only (`add` lines in FILES.tsv).

## Proof

- **Bytes.** Every row's own function was compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length. All are equal, and every call and data reference with a known name goes to the address it has in Fable.exe.
- **Tables.** vtgate2.py and vtown.py read the tables of each object against Fable.exe, slot by slot. slot0.py read the name of slot 0's home for every table: 13 tables. Ten have the class's deleting destructor in slot 0. In the other three slot 0 is another function: 0x00AAB7D0 (CreateFileObject) in 0x0129D2B4, 0x00ADD160 (GetLength) in 0x0129F094 and `__purecall` in 0x0129F06C.
- **Copies that the rows use.** usedcopies.py: 0 used copies and 0 unused copies differ from their home.
- **Copies outside the kit (step 6b).** No landed object outside the kit defines one of the new names. 0 clashes, 0 copies that differ.
- **Selection change (step 7d).** 2 homes, 0x00AAB980, 0x00AACF40, go from strong to pick-any. Both are the compiler's own constructors of interface classes, and Fable.exe has them expanded at 0x00AAC530, 0x00AAC580 and 0x00AAD020. They are on the MAY list of home_change.py and in HOME_CHANGE.tsv. 5 homes, 0x00A3F9C0, 0x00A3F9E0, 0x00AAB9A0, 0x00AACF70, 0x00AAD0D0, go from strong to pick-any by the language rule: they are deleting destructors. No other home changes.
- **Tests.** All 50 rows have their test and pass it with the text of the kit (kit_tests.log). 47 of the tests are host models, as at HEAD: they check the behaviour on a class of their own and do not link the row. The other three were models or placeholders too and are rewritten: that of 0x00ADD190 links the row, those of 0x00C087C0 and 0x00C08800 include its file.
- **Rows that include the headers or a changed source (--headers).** 381 landed rows outside the changes include one of the seven changed headers. In none of them does the text after the preprocessor change (hdreq.py, the comparison of gate step 4b).
- **Local models.** local_models.py: 50 sources, 0 new models. No row lays a local class over another object by a cast (viewcheck: 0).

**Names closed.** EXPECTED_MOVES.tsv has 22 addresses that got a name: 15 end as agree_descriptive, 4 as agree_std, 2 as agree_pdb and 1 (0x00A3E420) as agree_unverified.

**NONAME lines** (calls to a name without a home, in the objects of the rows): none.

**Signature check** (pdb_sig_check.py): one line, `?GetAsCharArray@CWideString@@QBEPBGXZ` (0x0099AF10). The PDBs have it with the native wide character (`PB_W`), ours is `PBG`: the settled rule for wide characters.

**LEFT.tsv.** No line: all 50 rows proved. RESIDUAL_OK.tsv answers one text hit: a comment in the file of 0x00A3E290 names its old spelling `??_GCAllocator`, and its object does not hold it.

**Open work.** 0x00A3EF00 calls 0x00C096E0 by the landed stand-in `CreateSoundSystem_00c096e0`; the function is LHA::CSystem::Initialise and gets its name with the initialiser's own kit. 0x00A0BDF0 (CSoundBankLH, table 0x0129C9DC) still has a wrong table.

**Not checked.** The game was not run.

**Gate.** The full gate passed on FullDecomp-C 190299b379; stage sha ad844d12099f97f561867b5f79eab5f397266aa7.

## Landing

- Queue subject: land: the sound manager's classes write whole class tables, 50 rows
- Body: 50 rows, 50 of them edited. CSoundManagerLH, its emitter, receiver, file and allocator classes have all slots of their class tables, from six new and seven changed shared headers. Slot names come from LHA::CFile and LHA::CFileManager in both PDBs and from the Anniversary symbols; the rest is descriptive.
