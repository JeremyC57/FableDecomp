# C_BANK_CLASS_1: the sound bank is one class, CStreamSoundBank, and the rows that build it and the sound system write whole class tables

Account C link-first kit, 203 rows. 109 are edited. 94 are unwind rows that include an edited file; only comment lines change in them: the first names the parent function by its present name, or a sentence says which object the code destroys. @@THINJOIN@@

## Why

The class with table 0x012B25A8 (0xA4 bytes) had these names in the tree: CScriptHost, CScriptHost_00c0e600, CUnprovenPKObject_00c099f0, CVtable_012b25a8, CCombatAbilityStrafeDef, CMemoryArena, CHobbeTorrent, CHTE_Executioner, CCollection and CFactory. Functions that work with it called each other under names that no row defines.

The constructor and the destructor of the bank, 0x00C0EDF0 and 0x00C0ECE0, wrote tables with one slot in place of seven (0x012B25A8, 0x012B221C), and the sound system's constructor and destructor, 0x00C094A0 and 0x00C09380, wrote 0x012B1E24 with one slot in place of 15 and 0x012B1C98 with one in place of 17. The classes stand in shared headers now, so VC7.1 writes the tables itself.

## The class tables

Each table was read from Fable.exe, slot by slot; it ends before the first word that is no address of code, or before the next table that code stores. "At HEAD" is the number of slots that the landed rows write.

| Class | Table | Slots in Fable.exe | At HEAD | Now | Rows of the kit that write or store it |
|---|---|---|---|---|---|
| `CSystem@LHA` | 0x012B1A64 | 15 | 1 | 15 | 0x00C09380 |
| `PKSerialiseCWriter` | 0x012B1AA0 | 2 | not on the list | 2 | 0x00C09110 0x00C09860 |
| `CTypedListBase` | 0x012B1AB0 | 5 | 1 | 5 | 0x00C09380 |
| `CSoundSystemList` | 0x012B1C98 | 17 | 1 | 17 | 0x00C09380 0x00C094A0 |
| `??_7?$PKCTRItemAdapter@VCStreamSoundBank@@@@6B@` | 0x012B1D44 | 2 | not on the list | 2 | 0x00C0A3B0 |
| `CBank@LHA` | 0x012B221C | 7 | 1 | 7 | 0x00C0ECE0 |
| `CDriverVisitor` | 0x012B2238 | 2 | 1 | 2 | 0x00C0F000 0x00C0F010 |
| `CFindDriverByIndex` | 0x012B2240 | 2 | 1 | 2 | 0x00C0EA70 |
| `CStreamSoundBank` | 0x012B25A8 | 7 | 1 | 7 | 0x00C0ECE0 0x00C0EDF0 |
| `CStreamedSample` | 0x012B32A0 | 7 | 1 | 7 | 0x00C1D880 0x00C1D8B0 |
| `CBufferedSample` | 0x012B33C0 | 7 | 1 | 7 | 0x00C1E110 0x00C1E180 |

The deleting destructor's slot holds a `??_E` name in our objects and the deleting destructor in Fable.exe: VC7.1 writes the table that way and the linker takes the `??_G` function for it.

Slots:

- `CSystem@LHA` 0x012B1A64: 0 0x00BFEA08, 1 0x00BFEA08, 2 0x00BFEA08, 3 0x00BFEA08, 4 0x00BFEA08, 5 0x00BFEA08, 6 0x00BFEA08, 7 0x00BFEA08, 8 0x00BFEA08, 9 0x00BFEA08, 10 0x00BFEA08, 11 0x00BFEA08, 12 0x00BFEA08, 13 0x00BFEA08, 14 0x00C09780
- `PKSerialiseCWriter` 0x012B1AA0: 0 0x00BFEA08, 1 0x00C09860
- `CTypedListBase` 0x012B1AB0: 0 0x00BFEA08, 1 0x00BFEA08, 2 0x00BFEA08, 3 0x00BFEA08, 4 0x00C09890
- `CSoundSystemList` 0x012B1C98: 0 0x00C0A220, 1 0x00C0A240, 2 0x00C0A250, 3 0x00C0A300, 4 0x00C0A470, 5 0x00C09E40, 6 0x00C09E50, 7 0x00C09E60, 8 0x00C09E80, 9 0x00C09EA0, 10 0x00C0A3B0, 11 0x00C09EC0, 12 0x00C09ED0, 13 0x00C09EE0, 14 0x00C09EF0, 15 0x00C09F00, 16 0x00C0A1B0
- `??_7?$PKCTRItemAdapter@VCStreamSoundBank@@@@6B@` 0x012B1D44: 0 0x00C0A410, 1 0x00C0A430
- `CBank@LHA` 0x012B221C: 0 0x00BFEA08, 1 0x00BFEA08, 2 0x00BFEA08, 3 0x00BFEA08, 4 0x00BFEA08, 5 0x00BFEA08, 6 0x00C0E590
- `CDriverVisitor` 0x012B2238: 0 0x00BFEA08, 1 0x00C0F010
- `CFindDriverByIndex` 0x012B2240: 0 0x00C0EFE0, 1 0x00C0F4B0
- `CStreamSoundBank` 0x012B25A8: 0 0x00C0E970, 1 0x00C0E980, 2 0x00C0EB70, 3 0x00C0EA10, 4 0x00C0E6B0, 5 0x00C0E600, 6 0x00C0FFA0
- `CStreamedSample` 0x012B32A0: 0 0x00C1DD30, 1 0x00C1D8C0, 2 0x00C1D950, 3 0x00C1D930, 4 0x00C1D940, 5 0x00C1D9A0, 6 0x00C1D9B0
- `CBufferedSample` 0x012B33C0: 0 0x00C1E230, 1 0x00C1EA50, 2 0x00C1E210, 3 0x00C1E1E0, 4 0x00C1E1F0, 5 0x00C1E200, 6 0x00C1E220

**Rows outside the kit that hold one of these tables and are still wrong:**

- 0x012B1AB0: 0x00C473F0

@@OUTTAB@@

## The class

It is CStreamSoundBank everywhere now, the name that CSoundEventManager::PlayEvent 0x00C12E50 and its neighbours have. It implements LHA::CBank: the type records of FableWin.pdb and Ego_r.pdb give that interface seven slots, the table has seven, and PlayEvent receives the object as `LHA::CBank&`.

| Slot | Function | Name before | Name now |
|---|---|---|---|
| 0 | 0x00C0E970 | `CScriptHost::Post` | DeleteMe |
| 1 | 0x00C0E980 | `CHTE_Executioner_00c0e980::Query` | GetAudioDriverCount |
| 2 | 0x00C0EB70 | `CCollection_00c0eb70::GetAt` | GetAudioDriver |
| 3 | 0x00C0EA10 | `CScriptHost::ClearEvents` | RemoveDeferredTriggerTable |
| 4 | 0x00C0E6B0 | `CScriptHost::GetQueuedEvent` | GetDeferredTriggerParams |
| 5 | 0x00C0E600 | `CScriptHost_00c0e600::TryActivate` | SetBinaryLocation |
| 6 | 0x00C0FFA0 | `CLandscapeBackgroundPatch_vector_deleting_destructor` | the deleting destructor |

The seven slot names are the interface's. libpk itself has no PDB and no RTTI, so all other new names are descriptive (basis `style`, DESCRIPTIVE.tsv): AddDeferredTrigger 0x00C0E9E0 (was QueueEvent), DeleteAllDrivers 0x00C0EAF0 (DeleteAllScripts), DeleteSample 0x00C0EC10 (DestroyOwner), DeleteAllSamples 0x00C0EC60 (ClearAll), DeleteUnreferencedSamples 0x00C0EC90 (PurgeUnreferencedOwners), GetDriver 0x00C0EA70, CreateBufferedSample 0x00C0E7E0, Lock 0x00C0E5E0, Unlock 0x00C0E5C0, GetAlignment 0x00C0E6E0.

## Names that follow from it

- **0x00C08D40** is CSoundSystem::LoadBank, slot 10 of LHA::CSystem. It called 0x00C17640 as `CProcessor_00c09110::Load`; that function is OpenBankFile. It called the bank's constructor 0x00C0EDF0 and the owner's accessors 0x00C09920 and 0x00C099F0 with a class of its own, and 0x00C10100 / 0x00C100F0 as `CLockPair_00c10100::Lock / Unlock`, while their rows were `C::Act` and a free function `Activate`: they are CItemDispatcher::Lock and Unlock.
- **0x00C098F0** is the destructor of the same owner, PKCAutoDelete<CStreamSoundBank>. It was `CScopedObjectPointer::~CScopedObjectPointer`. Its only reference in Fable.exe is the jump at 0x01210AB3, unwind code of 0x00C08D40, and it deletes through slot 6 of the object's table, the bank's deleting destructor. Its descriptive line is replaced.
- **The load chain.** 0x00C16CE0 was RunProcessor in its row and RunBankProcessor in its callers; 0x00C174A0 was LoadBankFile in its row and LoadBankByFormat in 0x00C17640. Each has the callers' name now. The three unwind rows 0x01211E57, 0x01211E62 and 0x01211E6D still had the parent's older name LoadLookupTableBank; they follow the parent.
- **0x00C08940** was `CEventQueue_00c08940::Process`; the bank's DeleteMe and 0x00C08A00 called it by two more names. It is CSoundSystem::DeleteBank. 0x00C08A00 was `CEventQueue_00c08a00::ProcessAll`; the destructor 0x00C09380 calls it. It is DeleteAllBanks.
- **PKCAutoFile**, the holder of an open file: its destructor 0x00C31D90 was `CChangingStateComponent::AddChildDynamically`, and GetChecked 0x00C31DB0 returned `void*` in its row and `CAudioFile*` for its callers.
- **0x00C2E0C0**, the constructor of the bank processor, had one spelling in its row and another in libpk/CBankProcessor.h.
- **The samples.** The classes of table 0x012B32A0 (CStreamedSample, the sample that stays in the file) and 0x012B33C0 (CBufferedSample, the one in memory that an event asked for) are complete in libpk/CCustomDriver.h, beside CSample and CMemorySample. Seven of their slots were `GetIntMember` / `ReturnZero` placeholders; 0x00C1D8C0, 0x00C1D950 and 0x00C1D820 were members of CScriptModuleTimer.
- **0x00C0DF20** (row outside the kit) is `CString::operator<<(const void*)`, which formats with "%p"; engine/CString.h declared it for `const unsigned short*`.

**One text for the load chain.** 0x00C16CE0, 0x00C16D90, 0x00C16F00, 0x00C17400, 0x00C174A0 and 0x00C17640 are functions of one retail source file. The rows had five different copies of it. All six have the same text now; each compiles to retail's bytes, 0x00C16F00 with its own flags (no /GS) as before.

## The writer of the serialise parser

The class with table 0x012B1AA0 was `CRequest_00c09110`. It is `PKSerialiseCWriter` now. The name is landed already: ValidateWriter 0x00C31A70 returns `PKSerialiseCWriter*` from the parser's second member, and the constructor 0x00C31990 puts it there. SerialiseBankMetaData 0x00C17820 passes the object of 0x00C09110 to that constructor, so the two are one class. Six rows have it in a name: 0x00C09110, 0x00C09860, 0x00C17260, 0x00C172F0, 0x00C17820 and 0x00C31990. The last two had the names of a message event (`CMessageEventThingFilter::TestThing`, `CValueHolder_00c31990`).

**0x00C172F0** was `Process_00c172f0(CProcessor_00c09110*, void*, void*, CRequest_00c09110*)`. Its own name changes with the writer class, and it still had an address in it, so it gets a name that says what it does: `ExtractBankMetaData`. No PDB, SDK file or oracle has a name for it; the name is descriptive and has its line in rebuild/oracles/descriptive_names.tsv. The four parameter types come from the call at 0x00C09168 and from the body:

| Parameter | Passed at the call | Use in the body | Type |
|---|---|---|---|
| ecx | the member at +0x5C of the sound system | slot 0 is called with the path and gives the open file | PKCFileManager* |
| edx | the file name of LHA::CSystem::ExtractMetaData | converted from wide characters by 0x00C16760 | const unsigned short* |
| stack | the member at +0x80, which SetBankParsingBufferSize(unsigned int) sets | not read | unsigned int |
| stack | the local writer (table 0x012B1B40, its base 0x012B1AA0) | goes to 0x00C17260 and from there to 0x00C17820 | PKSerialiseCWriter* |

## Two slips in retail, kept

When a bank file does not open, 0x00C174A0 appends the wide path with the operator for pointers: the message shows an address, not the name. 0x00C100F0, called when a load is done, turns the first list of the dispatcher into an array and then the same list into a tree again; its counterpart 0x00C10100 handles both lists. The rows say so.

## One home on the MAY list

The home 0x00C0F000 goes from strong to pick-any (HOME_CHANGE.tsv). It is ~CFindDriverByIndex, the destructor of the visitor that GetDriver 0x00C0EA70 sends over the drivers. Read by A and C in Fable.exe: 0x00C0EA70 builds the visitor (table 0x012B2240) on its stack, sets state 0, calls slot 10 and returns at 0x00C0EAC3 without a call of the destructor, while its unwind code 0x01211070 jumps to 0x00C0F000; the other reference is the call at 0x00C0F4B3 in the deleting destructor 0x00C0F4B0; no data word names it. So the destructor is inline: at the end of 0x00C0EA70 its only store goes into a dead object and is dropped. This is the dead table store that inline_places.py names as the exception to MISSING. The copy in the object of 0x00C0EA70 equals the home.

**Why its seven bytes name 0x012B2238 and not 0x012B2240:** 0x012B2238 is the table of the base class CDriverVisitor (slot 0 pure, slot 1 its deleting destructor 0x00C0F010). The base's destructor is expanded in the derived one, whose own store before it is dropped. 0x00C0F000 is not the base's destructor.

## The 94 unwind rows

They have no code of their own: each includes the source of its parent and compiles again with it. One comment line changes in each: the first line names the parent by its present name, or, where it did so already, a sentence says which object the code destroys or frees.

| Parent | Unwind rows |
|---|---|
| 0x00C08940 | 0x01210A12 |
| 0x00C08A00 | 0x01210A24 |
| 0x00C08D40 | 0x01210A94, 0x01210A9F, 0x01210AAD, 0x01210AB8, 0x01210AC3, 0x01210ACE, 0x01210AF0 |
| 0x00C09110 | 0x01210B1C, 0x01210B24 |
| 0x00C091A0 | 0x01210B36 |
| 0x00C09380 | 0x01210B7E, 0x01210B86, 0x01210B91, 0x01210B9C |
| 0x00C094A0 | 0x01210BAE, 0x01210BB6, 0x01210BBE, 0x01210BC9, 0x01210BD4, 0x01210BDC, 0x01210BE7, 0x01210BF2, 0x01210BFD, 0x01210C08, 0x01210C13 |
| 0x00C09920 | 0x01210C40 |
| 0x00C099F0 | 0x01210C60 |
| 0x00C0A3B0 | 0x01210D40 |
| 0x00C0E600 | 0x01210FE0 |
| 0x00C0E700 | 0x01210FF2 |
| 0x00C0E770 | 0x01211007 |
| 0x00C0E7E0 | 0x0121101C |
| 0x00C0E870 | 0x01211031 |
| 0x00C0E8E0 | 0x01211046 |
| 0x00C0E980 | 0x0121105B |
| 0x00C0EA70 | 0x0121106D |
| 0x00C0EB70 | 0x0121107F |
| 0x00C0ECE0 | 0x01211091, 0x01211099, 0x012110A4, 0x012110AF, 0x012110BA, 0x012110C5, 0x012110D0, 0x012110DB, 0x012110E3, 0x012110EB, 0x012110F3 |
| 0x00C0EDF0 | 0x01211105, 0x0121110D, 0x01211118, 0x01211123, 0x0121112B, 0x01211136, 0x0121113E, 0x01211149, 0x01211151, 0x0121115C, 0x01211164 |
| 0x00C12140 | 0x012116A1 |
| 0x00C16310 | 0x01211CC0 |
| 0x00C164B0 | 0x01211CD2 |
| 0x00C165A0 | 0x01211CE4 |
| 0x00C16CE0 | 0x01211DAC |
| 0x00C16D90 | 0x01211DC1 |
| 0x00C16F00 | 0x01211DE8, 0x01211DF3, 0x01211DFE |
| 0x00C17260 | 0x01211E13 |
| 0x00C172F0 | 0x01211E25, 0x01211E30 |
| 0x00C17400 | 0x01211E45 |
| 0x00C174A0 | 0x01211E57, 0x01211E62, 0x01211E6D |
| 0x00C17640 | 0x01211E82 |
| 0x00C1E110 | 0x012125D0 |
| 0x00C1E180 | 0x012125E2 |
| 0x00C1E6D0 | 0x01212640, 0x0121264B |
| 0x00C1E850 | 0x01212660, 0x0121266B |
| 0x00C2C7E0 | 0x01213952, 0x0121395A |
| 0x00C2E0C0 | 0x01213BF0 |
| 0x00C30E90 | 0x01214030, 0x01214049 |
| 0x00C30F60 | 0x0121406C, 0x01214077 |
| 0x00C31DB0 | 0x01214170 |
| 0x00C3BB50 | 0x01214E60 |
| 0x00C3BCB0 | 0x01214E75 |

## Where the old name stays

After this kit no landed row, test, header or oracle line has an old name of the bank's class, except these:

@@OLDNAMES@@
- **Naming lines and earlier notes:** the lines `Naming (kit C_BANK_CLASS_1 ...): the self was ...` in the rows, one comment in libpk/CStreamSoundBank.h, and the notes of earlier dates in the journals.
- **File names.** A row's file keeps its name when the class changes, as in every naming kit.

The script class NScript::CQ_HobbeCaveScript::CHobbeTorrent and NUISystem::CChangingStateComponent are real classes; their rows are untouched. The descriptive lines of 0x00C09B10, 0x00C09B20 and 0x00C0E580, rows outside the kit, named the old class in their notes; the kit replaces the notes, not the names.

## Names

The slot names of 0x012B25A8 are those of LHA::CBank, and CSoundSystem::LoadBank is that of LHA::CSystem (class records of Ego_r.pdb and FableWin.pdb). All other names are descriptive, since libpk has no PDB record and no RTTI; rebuild/oracles/descriptive_names.tsv has a line for each. No address has two names, and no name stands on two addresses.

Renamed functions of the kit:

- 0x00C088C0 `CPurgeOwnersVisitor::Visit` (at HEAD `?Visit@CPurgeOwnersVisitor@@UAEXPAVCScriptHost@@@Z`)
- 0x00C08940 `CSoundSystem::DeleteBank` (at HEAD `?Process@CEventQueue_00c08940@@QAEXPAUCEvent_00c08940@@@Z`)
- 0x00C08A00 `CSoundSystem::DeleteAllBanks` (at HEAD `?ProcessAll@CEventQueue_00c08a00@@QAEXXZ`)
- 0x00C08D40 `CSoundSystem::LoadBank` (at HEAD `?LoadBank@CSystem@@UAEPAVCUnprovenPKObject_00c099f0@@PBGABUCBankParams_00c08d40@@@Z`)
- 0x00C09860 `PKSerialiseCWriter::`scalar deleting destructor'` (at HEAD `??_GCRequest_00c09110@@UAEPAXI@Z`)
- 0x00C098F0 `PKCAutoDelete<CStreamSoundBank>::~PKCAutoDelete` (at HEAD `??1CScopedObjectPointer@@QAE@XZ`)
- 0x00C09920 `PKCAutoDelete<CStreamSoundBank>::GetChecked` (at HEAD `?GetChecked@?$PKCAutoDelete@VCUnprovenPKObject_00c099f0@@@@QAEPAVCUnprovenPKObject_00c099f0@@XZ`)
- 0x00C099F0 `PKCAutoDelete<CStreamSoundBank>::Release` (at HEAD `?Release@?$PKCAutoDelete@VCUnprovenPKObject_00c099f0@@@@QAEPAVCUnprovenPKObject_00c099f0@@XZ`)
- 0x00C09E80 `PKCTRList<CStreamSoundBank>::Remove` (at HEAD `?Remove@?$PKCTRList@VCScriptHost@@@@UAEXPAVCScriptHost@@@Z`)
- 0x00C0A1B0 `CSoundSystemList::TransferAllFrom` (at HEAD `?TransferAllFrom@CSoundSystemList@@UAEXPAV?$PKCTRList@VCScriptHost@@@@@Z`)
- 0x00C0A3B0 `PKCTRList<CStreamSoundBank>::ForEach` (at HEAD `?ForEach@?$PKCTRList@VCScriptHost@@@@UAEXPAX@Z`)
- 0x00C0A400 `PKCTRItemAdapter<CStreamSoundBank>::~PKCTRItemAdapter` (at HEAD `??1?$PKCTRItemAdapter@VCScriptHost@@@@UAE@XZ`)
- 0x00C0A410 `PKCTRItemAdapter<CStreamSoundBank>::Visit` (at HEAD `?Visit@?$PKCTRItemAdapter@VCScriptHost@@@@UAEXPAX@Z`)
- 0x00C0A430 `PKCTRItemAdapter<CStreamSoundBank>::`scalar deleting destructor'` (at HEAD `??_G?$PKCTRItemAdapter@VCScriptHost@@@@UAEPAXI@Z`)
- 0x00C0E5C0 `CStreamSoundBank::Unlock` (at HEAD `?Unlock@CVtable_012b25a8@@QAEXXZ`)
- 0x00C0E5E0 `CStreamSoundBank::Lock` (at HEAD `?Lock@CVtable_012b25a8@@QAEXXZ`)
- 0x00C0E600 `CStreamSoundBank::SetBinaryLocation` (at HEAD `?TryActivate@CScriptHost_00c0e600@@QAE_NPAX@Z`)
- 0x00C0E6B0 `CStreamSoundBank::GetDeferredTriggerParams` (at HEAD `?GetQueuedEvent@CScriptHost@@UAEJJPAJ0@Z`)
- 0x00C0E6E0 `CStreamSoundBank::GetAlignment` (at HEAD `?GetAlignment@CMemoryArena@@QBEKXZ`)
- 0x00C0E700 `CStreamSoundBank::CreateSample` (at HEAD `?CreateSample@CScriptHost@@QAEPAUCSample@@PBUCAudioFormat@@K@Z`)
- 0x00C0E770 `CStreamSoundBank::CreateMemorySample` (at HEAD `?CreateMemorySample@CScriptHost@@QAEPAUCSample@@ABUCAudioFormat@@PAXI@Z`)
- 0x00C0E7E0 `CStreamSoundBank::CreateBufferedSample` (at HEAD `?Create@CFactory_00c0e7e0@@QAEPAUCObject_00c0e7e0@@PAX000@Z`)
- 0x00C0E870 `CStreamSoundBank::CreateDriver` (at HEAD `?CreateDriver@CScriptHost@@QAEPAUCDriver@@PAUCSample@@ABUCSoundPlayParameters@@@Z`)
- 0x00C0E8E0 `CStreamSoundBank::CreateGroup` (at HEAD `?CreateGroup@CScriptHost@@QAEPAUCDriverGroup@@K@Z`)
- 0x00C0E950 `CStreamSoundBank::FindGroup` (at HEAD `?FindGroup@CScriptHost@@QAEPAUCDriverGroup@@K@Z`)
- 0x00C0E970 `CStreamSoundBank::DeleteMe` (at HEAD `?Post@CScriptHost@@UAEXXZ`)
- 0x00C0E980 `CStreamSoundBank::GetAudioDriverCount` (at HEAD `?Query@CHTE_Executioner_00c0e980@@QAEJXZ`)
- 0x00C0E9E0 `CStreamSoundBank::AddDeferredTrigger` (at HEAD `?QueueEvent@CScriptHost@@QAEXJJJ@Z`)
- 0x00C0EA10 `CStreamSoundBank::RemoveDeferredTriggerTable` (at HEAD `?ClearEvents@CScriptHost@@QAEXXZ`)
- 0x00C0EA70 `CStreamSoundBank::GetDriver` (at HEAD `?Init@CHobbeTorrent@@QAEJPAX@Z`)
- 0x00C0EAD0 `CStreamSoundBank::DeleteDriver` (at HEAD `?DeleteDriver@CScriptHost@@QAEXPAUCDriver@@@Z`)
- 0x00C0EAF0 `CStreamSoundBank::DeleteAllDrivers` (at HEAD `?DeleteAllScripts@CScriptHost@@QAEXXZ`)
- 0x00C0EB20 `CStreamSoundBank::DeleteGroup` (at HEAD `?DeleteGroup@CScriptHost@@QAEXPAUCDriverGroup@@@Z`)
- 0x00C0EB40 `CStreamSoundBank::DeleteAllGroups` (at HEAD `?DeleteAllGroups@CScriptHost@@QAEXXZ`)
- 0x00C0EB70 `CStreamSoundBank::GetAudioDriver` (at HEAD `?GetAt@CCollection_00c0eb70@@QAEPAXK@Z`)
- 0x00C0EC10 `CStreamSoundBank::DeleteSample` (at HEAD `?DestroyOwner@CScriptHost@@QAEXPAUCSample@@@Z`)
- 0x00C0EC60 `CStreamSoundBank::DeleteAllSamples` (at HEAD `?ClearAll@CScriptHost@@QAEXXZ`)
- 0x00C0EC90 `CStreamSoundBank::DeleteUnreferencedSamples` (at HEAD `?PurgeUnreferencedOwners@CScriptHost@@QAEXXZ`)
- 0x00C0ECE0 `CStreamSoundBank::~CStreamSoundBank` (at HEAD `??1CCombatAbilityStrafeDef_00c0ece0@@QAE@XZ`)
- 0x00C0EDF0 `CStreamSoundBank::CStreamSoundBank` (at HEAD `??0CCombatAbilityStrafeDef_00c0edf0@@QAE@PAUCOwner_00c0edf0@@@Z`)
- 0x00C0EFE0 `CFindDriverByIndex::Visit` (at HEAD `?Visit@CVtable_012b2240@@UAEXPAPAX@Z`)
- 0x00C0F000 `CFindDriverByIndex::~CFindDriverByIndex` (at HEAD `??1T@@QAE@XZ`)
- 0x00C0F010 `CDriverVisitor::`scalar deleting destructor'` (at HEAD `??_GCVtable_012b2238@@UAEPAXI@Z`)
- 0x00C0F4B0 `CFindDriverByIndex::`scalar deleting destructor'` (at HEAD `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z`)
- 0x00C0FFA0 `CStreamSoundBank::`scalar deleting destructor'` (at HEAD `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z`)
- 0x00C100F0 `CItemDispatcher::Unlock` (at HEAD `?Activate@@YIXPAUS@@@Z`)
- 0x00C10100 `CItemDispatcher::Lock` (at HEAD `?Act@C@@QAEXXZ`)
- 0x00C16CE0 `_global::RunBankProcessor` (at HEAD `?RunProcessor@@YGXPAVCScriptHost@@PAUCBankData@@PAVCLoadLog@@PBUSProcessorSettings_00c16ce0@@@Z`)
- 0x00C16D90 `?ProcessBankEntry@@YGXPBUSBankRequest@@PAXPAVCLoadLog@@PAVCStreamSoundBank@@@Z` (at HEAD `?ProcessBankEntry@@YGXPBUSBankRequest@@PAXPAVCLoadLog@@PAVCScriptHost@@@Z`)
- 0x00C16F00 `_global::ReadDeferredBank` (at HEAD `?ReadDeferredBank@@YGXPAVCLoadLog@@PAXPAVCScriptHost@@PBUSBankRequest@@@Z`)
- 0x00C17260 `LoadBank` (at HEAD `?LoadBank@@YGXPAVCLoadLog@@PAXPAUCRequest_00c09110@@@Z`)
- 0x00C172F0 `ExtractBankMetaData` (at HEAD `?Process_00c172f0@@YI_NPAUCProcessor_00c09110@@PAX1PAUCRequest_00c09110@@@Z`)
- 0x00C17400 `?ReadMetadataBank@@YGXPAVCLoadLog@@PAXPAVCStreamSoundBank@@PBUSBankRequest@@@Z` (at HEAD `?ReadMetadataBank@@YGXPAVCLoadLog@@PAXPAVCScriptHost@@PBUSBankRequest@@@Z`)
- 0x00C174A0 `_global::LoadBankByFormat` (at HEAD `?LoadBankFile@@YGXPAUCProcessor_00c09110@@PAVCLoadLog@@PBGPAVCScriptHost@@PBUSProcessorSettings_00c16ce0@@@Z`)
- 0x00C17640 `_global::OpenBankFile` (at HEAD `?OpenBankFile@@YI_NPAVPKCFileManager@@PBGPAVCScriptHost@@PBUSBankRequest@@@Z`)
- 0x00C17820 `SerialiseBankMetaData` (at HEAD `?TestThing@CMessageEventThingFilter@@QAI_NPAVCThing@@@Z`)
- 0x00C1D820 `CStreamedSample::GetFirstBlock` (at HEAD `?GetRemainingTimeSeconds@CScriptModuleTimer@@QAEKXZ`)
- 0x00C1D880 `CStreamedSample::CStreamedSample` (at HEAD `??0CDisplayElement_00c1d880@@QAE@JJJ@Z`)
- 0x00C1D8B0 `CStreamedSample::~CStreamedSample` (at HEAD `??1CVtable_012b32a0@@UAE@XZ`)
- 0x00C1D8C0 `CStreamedSample::ReadIntoBuffer` (at HEAD `?UpdateState@CScriptModuleTimer@@UAEJPAUCSoundEventManager@@PAUCStreamBuffer@@@Z`)
- 0x00C1D930 `CStreamedSample::IsStreamed` (at HEAD `?GetIntMember_00c1d930@T@@QAEHXZ`)
- 0x00C1D940 `CStreamedSample::IsCompressed` (at HEAD `?GetIntMember_00c1d940@T@@QAEHXZ`)
- 0x00C1D950 `CStreamedSample::CopyData` (at HEAD `?DispatchTimes@CScriptModuleTimer@@UAEJPAX@Z`)
- 0x00C1D9B0 `CStreamedSample::GetStreamPosition` (at HEAD `?GetIntMember_00c1d9b0@T@@QAEHXZ`)
- 0x00C1DD30 `CStreamedSample::`scalar deleting destructor'` (at HEAD `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z`)
- 0x00C1E050 `??0CMemorySample@@QAE@PAVCStreamSoundBank@@PAXIABUCAudioFormat@@@Z` (at HEAD `??0CMemorySample@@QAE@PAVCScriptHost@@PAXIABUCAudioFormat@@@Z`)
- 0x00C1E110 `CBufferedSample::CBufferedSample` (at HEAD `??0CUIComponent_00c1e110@@QAE@PAUCUIOwner_00c1e110@@PAX111@Z`)
- 0x00C1E180 `CBufferedSample::~CBufferedSample` (at HEAD `??1CUIComponent_00c1e180@@QAE@XZ`)
- 0x00C1E1E0 `CBufferedSample::IsStreamed` (at HEAD `?ReturnZero_00c1e1e0@T@@QAEHXZ`)
- 0x00C1E1F0 `CBufferedSample::IsCompressed` (at HEAD `?GetIntMember_00c1e1f0@T@@QAEHXZ`)
- 0x00C1E200 `CBufferedSample::GetHeaderSize` (at HEAD `?GetIntMember_00c1e200@T@@QAEHXZ`)
- 0x00C1E210 `CBufferedSample::CopyData` (at HEAD `?ReturnConstant_00c1e210@T@@QAEHH@Z`)
- 0x00C1E220 `CBufferedSample::GetStreamPosition` (at HEAD `?GetIntMember_00c1e220@T@@QAEHXZ`)
- 0x00C1E230 `CBufferedSample::`scalar deleting destructor'` (at HEAD `?ScalarDeletingDestructor_00c1e230@T@@QAEPAXI@Z`)
- 0x00C1E6D0 `CDriverGroup::CDriverGroup` (at HEAD `??0CDriverGroup@@QAE@PAVCScriptHost@@K@Z`)
- 0x00C1EAA0 `??0CSample@@QAE@PAVCStreamSoundBank@@ABUCAudioFormat@@@Z` (at HEAD `??0CSample@@QAE@PAVCScriptHost@@ABUCAudioFormat@@@Z`)
- 0x00C1EC40 `CSample::`scalar deleting destructor'` (at HEAD `?VecDel@T@@QAEPAXI@Z`)
- 0x00C2E0C0 `CBankProcessor::CBankProcessor` (at HEAD `??0CBankProcessor@@QAE@PAUCBankData@@PAVCScriptHost@@PAVCLoadLog@@@Z`)
- 0x00C31990 `PKSerialiseCParser::PKSerialiseCParser` (at HEAD `??0CValueHolder_00c31990@@QAE@PAX@Z`)
- 0x00C31D90 `PKCAutoFile::~PKCAutoFile` (at HEAD `?AddChildDynamically@CChangingStateComponent@@QAEXXZ`)
- 0x00C31DB0 `?GetChecked@PKCAutoFile@@QAEPAVCAudioFile@@XZ` (at HEAD `?GetChecked@PKCAutoFile@@QAEPAXXZ`)

## Headers

libpk/CStreamSoundBank.h has the class now (`FABLE_RETAIL_BANK_CLASS`; `FABLE_RETAIL_BANK_LOAD_LOG` gives the load log and the request alone). These changes act without a switch, because the class has one name in all of them; the including rows are measured below:

- libpk/CCustomDriver.h, CDriverGroup.h, CBankProcessor.h, CSoundSystemVisitors.h, PKCCustomDrivers.h: CScriptHost becomes CStreamSoundBank.
- libpk/CSoundSystemOwner.h: the list of banks is `CSoundSystemList m_banks` (was `CVtable_012b1c98 Tree`), the dispatcher `CItemDispatcher m_items`; DeleteBank and DeleteAllBanks are declared.
- libpk/PKCBinaryDataWriterStream.h: the interface of the writer is `PKSerialiseCWriter` (was `CRequest_00c09110`).
- libpk/CItem.h: CItemDispatcher declares Lock and Unlock. libpk/CSoundAtmos.h: the accessor of the bank needs no cast.
- engine/CString.h: the one declaration of 0x00C0DF20 named above.

Off by default: `FABLE_RETAIL_LHA_CBANK_DTOR_INLINE` (engine/LHA_CBank.h; the unit of 0x00C0ECE0 has the base's destructor inline), `FABLE_RETAIL_CAUDIOFORMAT_CTOR` (libpk/CAudioFormat.h), `FABLE_RETAIL_CSOUNDEVENTMANAGER_RELEASE_BANK` (libpk/CSoundEventManager.h), `FABLE_RETAIL_SAMPLE_CLASSES` (libpk/CCustomDriver.h) and `FABLE_RETAIL_PKSERIALISECPARSER_CONSTRUCTORS` (engine/PKSerialiseCParser.h: the two constructors, and the writer by its class).

libpk/CScriptHost.h has no user after this kit and C_BANK_CLASS_2. The file stays as it is; A decides whether it goes.

The new headers stood in a local commit for the build only (`add` lines in FILES.tsv).

## Compiler flags

3 rows get new flags in the catalog (CATALOG_EDITS.tsv; before: no /EHsc): 0x00C0F4B0, 0x00C0FFA0, 0x00C1E230.

Both are thin deleting destructors: 0x00C0FFA0 stands in slot 6 of 0x012B25A8, which the file of its parent 0x00C0ECE0 stores, and 0x00C1E230 in slot 0 of 0x012B33C0, which the file of 0x00C1E110 stores. 0x00C0F4B0 is @@F4B0@@

The own function of each of these rows is byte-equal to Fable.exe with the flag, and no other function of the files changes. The flags stood in a local commit for the build only; the pre-check and the gate read them from CATALOG_EDITS.tsv.

## Callers

@@OPENC@@

## Thin rows

These rows include the file that emits their function, and have no code of their own:

- 0x00C09860 of 0x00C09110
- 0x00C0EF10 of 0x00C0EB20
- 0x00C0FFA0 of 0x00C0ECE0
- 0x00C1DD30 of 0x00C1D880
- 0x00C1E230 of 0x00C1E110
- 0x00C1EC40 of 0x00C1EAA0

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

**Open work.** - C_BANK_CLASS_2 follows: rows of the same family whose names do not change; it moves them to libpk/CStreamSoundBank.h.
- The names of the functions in the slots of 0x012B1C98 (CSoundSystemList) come with C_SYSTEM_LIST_1, which lands directly after this kit.
- 0x00C098E0, the constructor of PKCAutoDelete<CStreamSoundBank> (11 bytes), has no row; nothing in Fable.exe refers to it.
- The file manager at +0x5C of the sound system is still declared as `CProcessor_00c09110*`; it is a PKCFileManager (0x00C08D40 and 0x00C09110 cast it, as 0x00C08D40 did at HEAD). That goes with the kit of the sound system's start-up, together with its two derived classes.

**Not checked.** The game was not run.

## Landing

- Queue subject: land: the sound bank is one class, CStreamSoundBank, and the sound system writes whole class tables, 203 rows
- Body: 203 rows, 109 of them edited. The class with table 0x012B25A8 had ten names in the tree. It is CStreamSoundBank now, and the functions that work with it have one name each. The constructors and destructors of the bank, its samples and the sound system stand on shared classes, so VC7.1 writes all slots of their class tables. The names are descriptive or those of the interfaces LHA::CBank and LHA::CSystem.
