# C_BANK_CLASS_1: the sound bank is one class, CStreamSoundBank, and the rows that build it and the sound system write whole class tables

Account C link-first kit, 281 rows. 134 are edited. 83 are unwind rows that include an edited file; only comment lines change in them: the first names the parent function by its present name, or a sentence says which object the code destroys. The other 64 are not edited:

- 16 unwind rows include an edited file as well, and none of their words changes: 0x01210B1C 0x01210B24 0x01210BAE 0x01210BB6 0x01210BBE 0x01210BC9 0x01210BD4 0x01210BDC 0x01210BE7 0x01210BF2 0x01210BFD 0x01210C08 0x01210C13 0x01212100 0x01213952 0x0121395A.
- 0x00C135E0 is a thin row of 0x00C12140 and 0x00C19680 one of 0x00C196A0. Both parents are edited.
- 46 rows read libpk/CSoundSystemOwner.h or libpk/PKCBinaryDataWriterStream.h, whose text changes; their own code is the same. Their list is in "Headers" below and, with 0x00C135E0 and 0x00C19680, in PART_JOINED.tsv.

## Why

The class with table 0x012B25A8 (0xA4 bytes) had these names in the tree: CScriptHost, CScriptHost_00c0e600, CUnprovenPKObject_00c099f0, CVtable_012b25a8, CCombatAbilityStrafeDef, CMemoryArena, CHobbeTorrent, CHTE_Executioner, CCollection and CFactory. Functions that work with it called each other under names that no row defines.

The constructor and the destructor of the bank, 0x00C0EDF0 and 0x00C0ECE0, wrote tables with one slot in place of seven (0x012B25A8, 0x012B221C), and the sound system's constructor and destructor, 0x00C094A0 and 0x00C09380, wrote 0x012B1E24 with one slot in place of 15 and 0x012B1C98 with one in place of 17. The functions in the slots of 0x012B1C98, the list of the banks, had names of other classes.

The kit has two parts, each with its list of rows in a file: PART_RENAME.tsv has the rows that the one name of the bank's class changes, PART_LIST.tsv the rows of the list of the banks. The classes stand in shared headers now, so VC7.1 writes the tables itself.

## The class tables

Each table was read from Fable.exe, slot by slot; it ends before the first word that is no address of code, or before the next table that code stores. "At HEAD" is the number of slots that the landed rows write.

| Class | Table | Slots in Fable.exe | At HEAD | Now | Rows of the kit that write or store it |
|---|---|---|---|---|---|
| `LHA::CSystem` | 0x012B1A64 | 15 | 1 | 15 | 0x00C09380 |
| `PKSerialiseCWriter` | 0x012B1AA0 | 2 | not on the list | 2 | 0x00C08D20 0x00C09110 0x00C09860 0x00C09AD0 0x00C09AE0 |
| `CTypedListBase` | 0x012B1AB0 | 5 | 1 | 5 | 0x00C09380 0x00C098D0 0x00C09DB0 0x00C0A160 |
| `CSoundSystemList` | 0x012B1C98 | 17 | 1 | 17 | 0x00C09380 0x00C094A0 0x00C0A160 0x00C0A660 |
| `PKCTRItemAdapter<CStreamSoundBank>` | 0x012B1D44 | 2 | not on the list | 2 | 0x00C0A3B0 |
| `LHA::CBank` | 0x012B221C | 7 | 1 | 7 | 0x00C0ECE0 |
| `CDriverVisitor` | 0x012B2238 | 2 | 1 | 2 | 0x00C0F000 0x00C0F010 |
| `CFindDriverByIndex` | 0x012B2240 | 2 | 1 | 2 | 0x00C0EA70 |
| `CStreamSoundBank` | 0x012B25A8 | 7 | 1 | 7 | 0x00C0ECE0 0x00C0EDF0 |
| `CStreamedSample` | 0x012B32A0 | 7 | 1 | 7 | 0x00C1D880 0x00C1D8B0 |
| `CBufferedSample` | 0x012B33C0 | 7 | 1 | 7 | 0x00C1E110 0x00C1E180 |

The deleting destructor's slot holds a `??_E` name in our objects and the deleting destructor in Fable.exe: VC7.1 writes the table that way and the linker takes the `??_G` function for it.

Slots:

- `LHA::CSystem` 0x012B1A64: 0 0x00BFEA08, 1 0x00BFEA08, 2 0x00BFEA08, 3 0x00BFEA08, 4 0x00BFEA08, 5 0x00BFEA08, 6 0x00BFEA08, 7 0x00BFEA08, 8 0x00BFEA08, 9 0x00BFEA08, 10 0x00BFEA08, 11 0x00BFEA08, 12 0x00BFEA08, 13 0x00BFEA08, 14 0x00C09780
- `PKSerialiseCWriter` 0x012B1AA0: 0 0x00BFEA08, 1 0x00C09860
- `CTypedListBase` 0x012B1AB0: 0 0x00BFEA08, 1 0x00BFEA08, 2 0x00BFEA08, 3 0x00BFEA08, 4 0x00C09890
- `CSoundSystemList` 0x012B1C98: 0 0x00C0A220, 1 0x00C0A240, 2 0x00C0A250, 3 0x00C0A300, 4 0x00C0A470, 5 0x00C09E40, 6 0x00C09E50, 7 0x00C09E60, 8 0x00C09E80, 9 0x00C09EA0, 10 0x00C0A3B0, 11 0x00C09EC0, 12 0x00C09ED0, 13 0x00C09EE0, 14 0x00C09EF0, 15 0x00C09F00, 16 0x00C0A1B0
- `PKCTRItemAdapter<CStreamSoundBank>` 0x012B1D44: 0 0x00C0A410, 1 0x00C0A430
- `LHA::CBank` 0x012B221C: 0 0x00BFEA08, 1 0x00BFEA08, 2 0x00BFEA08, 3 0x00BFEA08, 4 0x00BFEA08, 5 0x00BFEA08, 6 0x00C0E590
- `CDriverVisitor` 0x012B2238: 0 0x00BFEA08, 1 0x00C0F010
- `CFindDriverByIndex` 0x012B2240: 0 0x00C0EFE0, 1 0x00C0F4B0
- `CStreamSoundBank` 0x012B25A8: 0 0x00C0E970, 1 0x00C0E980, 2 0x00C0EB70, 3 0x00C0EA10, 4 0x00C0E6B0, 5 0x00C0E600, 6 0x00C0FFA0
- `CStreamedSample` 0x012B32A0: 0 0x00C1DD30, 1 0x00C1D8C0, 2 0x00C1D950, 3 0x00C1D930, 4 0x00C1D940, 5 0x00C1D9A0, 6 0x00C1D9B0
- `CBufferedSample` 0x012B33C0: 0 0x00C1E230, 1 0x00C1EA50, 2 0x00C1E210, 3 0x00C1E1E0, 4 0x00C1E1F0, 5 0x00C1E200, 6 0x00C1E220

**Rows outside the kit that hold one of these tables:** none is wrong any more. 0x00C473F0 (0x012B1AB0) was the last one on the list of wrong tables; it was compiled at HEAD and writes all five slots now.

# Part 1: the class of the bank and the names that follow (PART_RENAME.tsv)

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
- **The load chain.** 0x00C16CE0 was RunProcessor in its row and RunBankProcessor in its callers; 0x00C174A0 was LoadBankFile in its row and LoadBankByFormat in 0x00C17640. Each has the callers' name now. The text of the chain stood in six rows, and each defined OpenBankFile 0x00C17640 as a strong function. It stands in the row of 0x00C17640 alone now; 0x00C16CE0, 0x00C16D90, 0x00C16F00, 0x00C17400 and 0x00C174A0 are thin rows of it. The five are file-local, each is called only from inside the chain, and VC7.1 gives them private calling conventions, so they need one file. All five are `static` in the text, as they were in their own rows at HEAD (0x00C16CE0, 0x00C16D90, 0x00C16F00, 0x00C17400, 0x00C174A0); OpenBankFile has external linkage and stays strong. The three unwind rows 0x01211E57, 0x01211E62 and 0x01211E6D still had the parent's older name LoadLookupTableBank; they follow the parent.
- **0x00C08940** was `CEventQueue_00c08940::Process`; the bank's DeleteMe and 0x00C08A00 called it by two more names. It is CSoundSystem::DeleteBank. 0x00C08A00 was `CEventQueue_00c08a00::ProcessAll`; the destructor 0x00C09380 calls it. It is DeleteAllBanks.
- **PKCAutoFile**, the holder of an open file: its destructor 0x00C31D90 was `CChangingStateComponent::AddChildDynamically`, and GetChecked 0x00C31DB0 returned `void*` in its row and `CAudioFile*` for its callers.
  - **0x00C31D90 has a new test.** The old one defined two classes of its own, `CChild` and `CChangingStateComponent`, and a copy of the function under the old name `AddChildDynamically`. It checked that an empty pointer makes no call and that an object gets a call through slot 3. It never ran the row's code, and it no longer fits because the function is a destructor of another class: slot 3 of the held object is CAudioFile::Close. The new test includes the row's own source and a file class derived from libpk/CAudioFile.h. It checks that destroying a holder without a file calls nothing, that destroying a holder with a file calls Close exactly once and none of the other three functions of the file, and that the destructor neither deletes the file nor clears the pointer. The pass text is `00c31d90_TEST PASS` (`ADDCHILD_OK` at HEAD).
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

**Tests of this part.** Most edited rows keep the test they have at HEAD, which runs a copy of the code with classes of its own. The rows whose tests changed are in the stage. CATALOG_EDITS.tsv changes four pass texts. 0x00C31D90 has the new test described above. For 0x00C0F4B0, 0x00C0FFA0 and 0x00C1DD30 only the wrong class name in front goes (`CLandscapeBackgroundPatch_00c0f4b0_TEST PASS` becomes `00c0f4b0_TEST PASS`); their tests are unchanged and print the longer text, which contains the new one.

## Two slips in retail, kept

When a bank file does not open, 0x00C174A0 appends the wide path with the operator for pointers: the message shows an address, not the name. 0x00C100F0, called when a load is done, turns the first list of the dispatcher into an array and then the same list into a tree again; its counterpart 0x00C10100 handles both lists. The rows say so.

## One home of this part on the MAY list

The home 0x00C0F000 goes from strong to pick-any (HOME_CHANGE.tsv). It is ~CFindDriverByIndex, the destructor of the visitor that GetDriver 0x00C0EA70 sends over the drivers. Read by A and C in Fable.exe: 0x00C0EA70 builds the visitor (table 0x012B2240) on its stack, sets state 0, calls slot 10 and returns at 0x00C0EAC3 without a call of the destructor, while its unwind code 0x01211070 jumps to 0x00C0F000; the other reference is the call at 0x00C0F4B3 in the deleting destructor 0x00C0F4B0; no data word names it. So the destructor is inline: at the end of 0x00C0EA70 its only store goes into a dead object and is dropped. This is the dead table store that inline_places.py names as the exception to MISSING. The copy in the object of 0x00C0EA70 equals the home.

**Why its seven bytes name 0x012B2238 and not 0x012B2240:** 0x012B2238 is the table of the base class CDriverVisitor (slot 0 pure, slot 1 its deleting destructor 0x00C0F010). The base's destructor is expanded in the derived one, whose own store before it is dropped. 0x00C0F000 is not the base's destructor.

## The 95 unwind rows of the rename part

They have no code of their own: each includes the source of its parent and compiles again with it. One comment line changes in each. The table gives the words of that line that change.

| Parent | Unwind row | At HEAD | Now |
|---|---|---|---|
| 0x00C08940 | 0x01210A12 | `_unattributed::unattributed_Process00c08940_00c08940` | `CSoundSystem::DeleteBank` |
| 0x00C08A00 | 0x01210A24 | `_unattributed::unattributed_ProcessAll00c08a00_00c08a00` | `CSoundSystem::DeleteAllBanks` |
| 0x00C08D40 | 0x01210A94 | `CSystem::LoadBank` | `CSoundSystem::LoadBank` |
| 0x00C08D40 | 0x01210A9F | `CSystem::LoadBank` | `CSoundSystem::LoadBank` |
| 0x00C08D40 | 0x01210AAD | `CSystem::LoadBank` | `CSoundSystem::LoadBank` |
| 0x00C08D40 | 0x01210AB8 | `CSystem::LoadBank` | `CSoundSystem::LoadBank` |
| 0x00C08D40 | 0x01210AC3 | `CSystem::LoadBank` | `CSoundSystem::LoadBank` |
| 0x00C08D40 | 0x01210ACE | `CSystem::LoadBank` | `CSoundSystem::LoadBank` |
| 0x00C08D40 | 0x01210AF0 | `CSystem::LoadBank` | `CSoundSystem::LoadBank` |
| 0x00C09110 | 0x01210B1C | `_unattributed::unattributed_Process00c09110_00c09110` | `CSoundSystem::ExtractMetaData` |
| 0x00C09110 | 0x01210B24 | `_unattributed::unattributed_Process00c09110_00c09110` | `CSoundSystem::ExtractMetaData` |
| 0x00C091A0 | 0x01210B36 | `_unattributed::unattributed_OnActivate00c091a0_00c091a0` | `CSoundSystem::PurgeUnreferencedOwners` |
| 0x00C09380 | 0x01210B7E | `CCreatureActionHeroJump::CCreatureActionHeroJump_CCreatureActionHeroJump00c09380dtor_00c09380` | `CSoundSystem::~CSoundSystem` |
| 0x00C09380 | 0x01210B86 | `CCreatureActionHeroJump::CCreatureActionHeroJump_CCreatureActionHeroJump00c09380dtor_00c09380` | `CSoundSystem::~CSoundSystem` |
| 0x00C09380 | 0x01210B91 | `CCreatureActionHeroJump::CCreatureActionHeroJump_CCreatureActionHeroJump00c09380dtor_00c09380` | `CSoundSystem::~CSoundSystem` |
| 0x00C09380 | 0x01210B9C | `CCreatureActionHeroJump::CCreatureActionHeroJump_CCreatureActionHeroJump00c09380dtor_00c09380` | `CSoundSystem::~CSoundSystem` |
| 0x00C094A0 | 0x01210BAE | (no sentence) | The parent builds the CSoundSystem of libpk/CSoundSystemOwner.h. |
| 0x00C094A0 | 0x01210BB6 | (no sentence) | The parent builds the CSoundSystem of libpk/CSoundSystemOwner.h. |
| 0x00C094A0 | 0x01210BBE | (no sentence) | The parent builds the CSoundSystem of libpk/CSoundSystemOwner.h. |
| 0x00C094A0 | 0x01210BC9 | (no sentence) | The parent builds the CSoundSystem of libpk/CSoundSystemOwner.h. |
| 0x00C094A0 | 0x01210BD4 | (no sentence) | The parent builds the CSoundSystem of libpk/CSoundSystemOwner.h. |
| 0x00C094A0 | 0x01210BDC | (no sentence) | The parent builds the CSoundSystem of libpk/CSoundSystemOwner.h. |
| 0x00C094A0 | 0x01210BE7 | (no sentence) | The parent builds the CSoundSystem of libpk/CSoundSystemOwner.h. |
| 0x00C094A0 | 0x01210BF2 | (no sentence) | The parent builds the CSoundSystem of libpk/CSoundSystemOwner.h. |
| 0x00C094A0 | 0x01210BFD | (no sentence) | The parent builds the CSoundSystem of libpk/CSoundSystemOwner.h. |
| 0x00C094A0 | 0x01210C08 | (no sentence) | The parent builds the CSoundSystem of libpk/CSoundSystemOwner.h. |
| 0x00C094A0 | 0x01210C13 | (no sentence) | The parent builds the CSoundSystem of libpk/CSoundSystemOwner.h. |
| 0x00C09920 | 0x01210C40 | `PKCAutoDelete<CUnprovenPKObject_00c099f0>::GetChecked` | `PKCAutoDelete<CStreamSoundBank>::GetChecked` |
| 0x00C099F0 | 0x01210C60 | `PKCAutoDelete<CUnprovenPKObject_00c099f0>::Release` | `PKCAutoDelete<CStreamSoundBank>::Release` |
| 0x00C0A3B0 | 0x01210D40 | `_unattributed::unattributed_Call00c0a3b0_00c0a3b0` | `PKCTRList<CStreamSoundBank>::ForEach` |
| 0x00C0E600 | 0x01210FE0 | `_unattributed::unattributed_TryActivate00c0e600_00c0e600` | `CStreamSoundBank::SetBinaryLocation` |
| 0x00C0E700 | 0x01210FF2 | `_unattributed::unattributed_Create00c0e700_00c0e700` | `CStreamSoundBank::CreateSample` |
| 0x00C0E770 | 0x01211007 | `_unattributed::unattributed_Create00c0e770_00c0e770` | `CStreamSoundBank::CreateMemorySample` |
| 0x00C0E7E0 | 0x0121101C | `_unattributed::unattributed_Create00c0e7e0_00c0e7e0` | `CStreamSoundBank::CreateBufferedSample` |
| 0x00C0E870 | 0x01211031 | `_unattributed::unattributed_Create00c0e870_00c0e870` | `CStreamSoundBank::CreateDriver` |
| 0x00C0E8E0 | 0x01211046 | `_unattributed::unattributed_Create00c0e8e0_00c0e8e0` | `CStreamSoundBank::CreateGroup` |
| 0x00C0E980 | 0x0121105B | `_unattributed::unattributed_Query00c0e980_00c0e980` | `CStreamSoundBank::GetAudioDriverCount` |
| 0x00C0EA70 | 0x0121106D | `CHobbeTorrent::CHobbeTorrent_Init_00c0ea70` | `CStreamSoundBank::GetDriver` |
| 0x00C0EB70 | 0x0121107F | `_unattributed::unattributed_GetAt00c0eb70_00c0eb70` | `CStreamSoundBank::GetAudioDriver` |
| 0x00C0ECE0 | 0x01211091 | `CCombatAbilityStrafeDef::CCombatAbilityStrafeDef_CCombatAbilityStrafeDef00c0ece0dtor_00c0ece0` | `CStreamSoundBank::~CStreamSoundBank` |
| 0x00C0ECE0 | 0x01211099 | `CCombatAbilityStrafeDef::CCombatAbilityStrafeDef_CCombatAbilityStrafeDef00c0ece0dtor_00c0ece0` | `CStreamSoundBank::~CStreamSoundBank` |
| 0x00C0ECE0 | 0x012110A4 | `CCombatAbilityStrafeDef::CCombatAbilityStrafeDef_CCombatAbilityStrafeDef00c0ece0dtor_00c0ece0` | `CStreamSoundBank::~CStreamSoundBank` |
| 0x00C0ECE0 | 0x012110AF | `CCombatAbilityStrafeDef::CCombatAbilityStrafeDef_CCombatAbilityStrafeDef00c0ece0dtor_00c0ece0` | `CStreamSoundBank::~CStreamSoundBank` |
| 0x00C0ECE0 | 0x012110BA | `CCombatAbilityStrafeDef::CCombatAbilityStrafeDef_CCombatAbilityStrafeDef00c0ece0dtor_00c0ece0` | `CStreamSoundBank::~CStreamSoundBank` |
| 0x00C0ECE0 | 0x012110C5 | `CCombatAbilityStrafeDef::CCombatAbilityStrafeDef_CCombatAbilityStrafeDef00c0ece0dtor_00c0ece0` | `CStreamSoundBank::~CStreamSoundBank` |
| 0x00C0ECE0 | 0x012110D0 | `CCombatAbilityStrafeDef::CCombatAbilityStrafeDef_CCombatAbilityStrafeDef00c0ece0dtor_00c0ece0` | `CStreamSoundBank::~CStreamSoundBank` |
| 0x00C0ECE0 | 0x012110DB | `CCombatAbilityStrafeDef::CCombatAbilityStrafeDef_CCombatAbilityStrafeDef00c0ece0dtor_00c0ece0` | `CStreamSoundBank::~CStreamSoundBank` |
| 0x00C0ECE0 | 0x012110E3 | `CCombatAbilityStrafeDef::CCombatAbilityStrafeDef_CCombatAbilityStrafeDef00c0ece0dtor_00c0ece0` | `CStreamSoundBank::~CStreamSoundBank` |
| 0x00C0ECE0 | 0x012110EB | `CCombatAbilityStrafeDef::CCombatAbilityStrafeDef_CCombatAbilityStrafeDef00c0ece0dtor_00c0ece0` | `CStreamSoundBank::~CStreamSoundBank` |
| 0x00C0ECE0 | 0x012110F3 | `CCombatAbilityStrafeDef::CCombatAbilityStrafeDef_CCombatAbilityStrafeDef00c0ece0dtor_00c0ece0` | `CStreamSoundBank::~CStreamSoundBank` |
| 0x00C0EDF0 | 0x01211105 | `CCombatAbilityStrafeDef::CCombatAbilityStrafeDef_CCombatAbilityStrafeDef00c0edf0ctor_00c0edf0` | `CStreamSoundBank::CStreamSoundBank` |
| 0x00C0EDF0 | 0x0121110D | `CCombatAbilityStrafeDef::CCombatAbilityStrafeDef_CCombatAbilityStrafeDef00c0edf0ctor_00c0edf0` | `CStreamSoundBank::CStreamSoundBank` |
| 0x00C0EDF0 | 0x01211118 | `CCombatAbilityStrafeDef::CCombatAbilityStrafeDef_CCombatAbilityStrafeDef00c0edf0ctor_00c0edf0` | `CStreamSoundBank::CStreamSoundBank` |
| 0x00C0EDF0 | 0x01211123 | `CCombatAbilityStrafeDef::CCombatAbilityStrafeDef_CCombatAbilityStrafeDef00c0edf0ctor_00c0edf0` | `CStreamSoundBank::CStreamSoundBank` |
| 0x00C0EDF0 | 0x0121112B | `CCombatAbilityStrafeDef::CCombatAbilityStrafeDef_CCombatAbilityStrafeDef00c0edf0ctor_00c0edf0` | `CStreamSoundBank::CStreamSoundBank` |
| 0x00C0EDF0 | 0x01211136 | `CCombatAbilityStrafeDef::CCombatAbilityStrafeDef_CCombatAbilityStrafeDef00c0edf0ctor_00c0edf0` | `CStreamSoundBank::CStreamSoundBank` |
| 0x00C0EDF0 | 0x0121113E | `CCombatAbilityStrafeDef::CCombatAbilityStrafeDef_CCombatAbilityStrafeDef00c0edf0ctor_00c0edf0` | `CStreamSoundBank::CStreamSoundBank` |
| 0x00C0EDF0 | 0x01211149 | `CCombatAbilityStrafeDef::CCombatAbilityStrafeDef_CCombatAbilityStrafeDef00c0edf0ctor_00c0edf0` | `CStreamSoundBank::CStreamSoundBank` |
| 0x00C0EDF0 | 0x01211151 | `CCombatAbilityStrafeDef::CCombatAbilityStrafeDef_CCombatAbilityStrafeDef00c0edf0ctor_00c0edf0` | `CStreamSoundBank::CStreamSoundBank` |
| 0x00C0EDF0 | 0x0121115C | `CCombatAbilityStrafeDef::CCombatAbilityStrafeDef_CCombatAbilityStrafeDef00c0edf0ctor_00c0edf0` | `CStreamSoundBank::CStreamSoundBank` |
| 0x00C0EDF0 | 0x01211164 | `CCombatAbilityStrafeDef::CCombatAbilityStrafeDef_CCombatAbilityStrafeDef00c0edf0ctor_00c0edf0` | `CStreamSoundBank::CStreamSoundBank` |
| 0x00C12140 | 0x012116A1 | `CTCHero::CTCHero_CTCHeroReleaseTarget00c12140_00c12140` | `CSoundEventManager::ReleaseBank` |
| 0x00C16310 | 0x01211CC0 | (no sentence) | It destroys the local PKCProtectionInstance (0x00C0FFE0). |
| 0x00C164B0 | 0x01211CD2 | (no sentence) | It destroys the local PKCProtectionInstance (0x00C0FFE0). |
| 0x00C165A0 | 0x01211CE4 | (no sentence) | It frees the memory of the CStreamSoundBank (operator delete 0x00BFE9BC). |
| 0x00C16CE0 | 0x01211DAC | `RunProcessor` | `RunBankProcessor` |
| 0x00C16D90 | 0x01211DC1 | (no sentence) | It destroys the local CBankData (0x00C2EF30). |
| 0x00C16F00 | 0x01211DE8 | (no sentence) | It destroys the local CSegmentFile (0x00C2DBE0). |
| 0x00C16F00 | 0x01211DF3 | (no sentence) | It destroys the CString of a segment name (0x00C0BA40). |
| 0x00C16F00 | 0x01211DFE | (no sentence) | It destroys the CString of a segment name (0x00C0BA40). |
| 0x00C17260 | 0x01211E13 | (no sentence) | It destroys the local CBankData (0x00C2EF30). |
| 0x00C172F0 | 0x01211E25 | `_global::Process_00c172f0` | `ExtractBankMetaData` |
| 0x00C172F0 | 0x01211E30 | `_global::Process_00c172f0` | `ExtractBankMetaData` |
| 0x00C17400 | 0x01211E45 | (no sentence) | It destroys the local owner of the CBankData (0x00C17910). |
| 0x00C174A0 | 0x01211E57 | `_global::LoadBankFile` | `LoadBankByFormat` |
| 0x00C174A0 | 0x01211E62 | `_global::LoadBankFile` | `LoadBankByFormat` |
| 0x00C174A0 | 0x01211E6D | `_global::LoadBankFile` | `LoadBankByFormat` |
| 0x00C17640 | 0x01211E82 | (no sentence) | It destroys the local CLoadLog (0x00C30940). |
| 0x00C196A0 | 0x01212100 | `CObjectMap_00c196a0::Find` | `PKCEventTriggers::Find` |
| 0x00C1E110 | 0x012125D0 | `_unattributed::unattributed_CUIComponent00c1e110ctor_00c1e110` | `CBufferedSample::CBufferedSample` |
| 0x00C1E180 | 0x012125E2 | `_unattributed::unattributed_CUIComponent00c1e180_00c1e180` | `CBufferedSample::~CBufferedSample` |
| 0x00C1E6D0 | 0x01212640 | `CSeaQuadElement::CSeaQuadElement_CSeaQuadElement_00c1e6d0` | `CDriverGroup::CDriverGroup` |
| 0x00C1E6D0 | 0x0121264B | `CSeaQuadElement::CSeaQuadElement_CSeaQuadElement_00c1e6d0` | `CDriverGroup::CDriverGroup` |
| 0x00C1E850 | 0x01212660 | `_unattributed::unattributed_CEngineScreenEffectOutlineGlow00c1e850dtor_00c1e850` | `CDriverGroup::~CDriverGroup` |
| 0x00C1E850 | 0x0121266B | `_unattributed::unattributed_CEngineScreenEffectOutlineGlow00c1e850dtor_00c1e850` | `CDriverGroup::~CDriverGroup` |
| 0x00C2C7E0 | 0x01213952 | `_unattributed::unattributed_CCombatEventSourceCreateParryBlockEvent00c2c7e0_00c2c7e0` | `CSoundAtmos::NewChannel` |
| 0x00C2C7E0 | 0x0121395A | `_unattributed::unattributed_CCombatEventSourceCreateParryBlockEvent00c2c7e0_00c2c7e0` | `CSoundAtmos::NewChannel` |
| 0x00C2E0C0 | 0x01213BF0 | (no sentence) | It destroys the driver map at +0x0C (0x00C3AC40). |
| 0x00C30E90 | 0x01214030 | `_global::HasWaveBankSegments` | `HasWaveBankSegments` |
| 0x00C30E90 | 0x01214049 | `_global::HasWaveBankSegments` | `HasWaveBankSegments` |
| 0x00C30F60 | 0x0121406C | `_global::ReadBankData` | `ReadBankData` |
| 0x00C30F60 | 0x01214077 | `_global::ReadBankData` | `ReadBankData` |
| 0x00C31DB0 | 0x01214170 | (no sentence) | It destroys the local CString (0x00C0BA40). |
| 0x00C3BB50 | 0x01214E60 | (no sentence) | It destroys the local CString (0x00C0BA40). |
| 0x00C3BCB0 | 0x01214E75 | (no sentence) | It destroys the local CString (0x00C0BA40). |

The tests of 0x01211DE8, 0x01211DF3, 0x01211DFE (unwind code of 0x00C16F00) and 0x01211E82 (of 0x00C17640) held a copy of the whole load chain on the old class. Each includes the test of its parent now, which runs the row's own code with the same cases. Built with /EHsc that test throws at each step; the lane compiles tests without it. All four passed both ways.

# Part 2: the list of the banks (PART_LIST.tsv)

This part was a kit of its own, C_SYSTEM_LIST_1. Its destructors 0x00C0A160 and 0x00C09DB0 are called by the unwind code of the sound system's constructor and destructor, which the rename part changes; in one kit each of the two addresses keeps one name.

| Table | Class | Name before |
|---|---|---|
| 0x012B1C98 | CSoundSystemList, member +0x04 of CSoundSystem | CVtable_012b1c98 |
| 0x012B1DE0 | PKCTRUnkeyedList<CStreamSoundBank> | CVtable_012b1de0 |
| 0x012B1C00 | PKCTRList<CStreamSoundBank> | CVtable_012b1c00, PKCTRList<CUnprovenListItem_012b1c00> |

The 21 rows are the functions in the slots of the three tables, and the constructor and the destructors of the list. At HEAD they were functions of CTCCreatureNavigation and CLandscapeBackgroundPatch, of the shared stand-in `T`, or had generated names. No caller could reach them by the name of the list.

The bank's constructor 0x00C0EDF0 adds itself to the list, its destructor 0x00C0ECE0 takes itself out, and DeleteAllBanks 0x00C08A00 deletes the first one until the list is empty. The list has no key: IsEqual and IsLess compare the addresses, and IsKeyEqual and IsKeyLess only report that a key object in a list cannot be resolved, with PKCTRList.h and the lines 39 and 44 as their place. The lists of the atmospheres (C_EVENT_LISTS_1) use the same class templates.

**Two homes on the MAY list.** Both are inline functions of libpk/CSoundSystemOwner.h and go from strong to pick-any (HOME_CHANGE.tsv):

| Home | Function | Expanded in Fable.exe | What refers to the home |
|---|---|---|---|
| 0x00C0A660 | `CSoundSystemList::CSoundSystemList` | 0x00C094C1 to 0x00C094E6, in the constructor 0x00C094A0 | nothing |
| 0x00C0A160 | `CSoundSystemList::~CSoundSystemList` | 0x00C09467 to 0x00C09485, in the destructor 0x00C09380 | the call at 0x00C0A473 (deleting destructor 0x00C0A470) and the jumps at 0x01210B8C and 0x01210BC4 (unwind code) |

**Two template members on the MAY list.** 0x00C0A250 and 0x00C0A300, `PKCTRUnkeyedList<CStreamSoundBank>::IsKeyEqual` and `IsKeyLess`, go from strong to pick-any as members of a class template. They have an EH frame, so each is the parent of an unwind row (0x01210D00, 0x01210D20), and HOME_CHANGE.tsv has a line for each. Both load the text 0x012B1D14 (...\libpk\PKCTRList.h), at 0x00C0A271 and 0x00C0A321; nothing calls them, and the only references are slots 2 and 3 of 0x012B1C98 and 0x012B1DE0.

**0x00C09DB0 does not stay strong.** `PKCTRUnkeyedList<CStreamSoundBank>::~PKCTRUnkeyedList` is a member of a class template, and VC7.1 always writes those pick-any. At HEAD the row was an ordinary destructor of the stand-in class `T`, hence strong. It has no EH frame and is the parent of no unwind row, so it needs no line in HOME_CHANGE.tsv.

**One file.** 0x00C0A660 holds the constructor, the destructors 0x00C0A160 and 0x00C09DB0 and the deleting destructors 0x00C0A470 and 0x00C0A530; the last four rows are thin rows of it. 0x00C0A470, 0x00C0A530 and 0x00C09DB0 take its flags: without /EHsc the two deleting destructors have the destructor expanded, with it they call it, as in Fable.exe.

**Tests.** At HEAD the tests of the 21 functions printed a line or ran a copy of the code. Now they run the row's own code, with the pass text of HEAD. The four unwind rows of this part (0x01210CE0, 0x01210D00, 0x01210D20, 0x01210DA0) keep their tests from HEAD, which run a copy.

0x00C09E20 and 0x00C0A510, the constructors of the two lower classes, have no row (see Open work).

The 4 unwind rows of this part change one line each as well:

| Parent | Unwind row | At HEAD | Now |
|---|---|---|---|
| 0x00C0A160 | 0x01210CE0 | `CVtable_012b1c98::CVtable012b1c98_CVtable012b1c98_00c0a160` | `CSoundSystemList::~CSoundSystemList` |
| 0x00C0A250 | 0x01210D00 | `_global::global_PKCTRListErrorHandler00c0a250_00c0a250` | `PKCTRUnkeyedList<CStreamSoundBank>::IsKeyEqual` |
| 0x00C0A300 | 0x01210D20 | `_global::global_PKCTRListErrorHandler200c0a300_00c0a300` | `PKCTRUnkeyedList<CStreamSoundBank>::IsKeyLess` |
| 0x00C0A660 | 0x01210DA0 | `CVtable_012b1c98::CVtable012b1c98_CVtable012b1c98_00c0a660` | `CSoundSystemList::CSoundSystemList` |

# For both parts

## Where the old name stays

**In symbols: nowhere.** I compiled every landed row outside the kit whose source, or a header it includes, still holds the word: 1,181 rows, with the kit's files in the tree. None defines or calls a symbol with `CScriptHost` in it. The same holds for the 281 objects of the kit (twelve hold the word in the name of their source file only), for self_symbols.tsv and reloc_bindings.tsv, and for the name column of descriptive_names.tsv. data_vas.tsv is rebuilt at the landing; I ran its script on the kit's tables, and the old name is gone from it (0x012B1D44).

The word itself stays in these places, and C_BANK_CLASS_2 clears them all:

- **Headers.** The typedef `CScriptHost` in five headers (CBankProcessor.h, CCustomDriver.h, CDriverGroup.h, CSoundSystemVisitors.h, PKCCustomDrivers.h, all in libpk), the old class in libpk/CScriptHost.h, and comments in libpk/CLoadLog.h and libpk/CStreamSoundBank.h.
- **Rows outside the kit, in code** (16): 0x00C0EEF0, 0x00C1D7F0, 0x00C1D9A0, 0x00C1E080, 0x00C1E090, 0x00C1E0C0, 0x00C1E0D0, 0x00C1E0E0, 0x00C1EA20, 0x00C1EA50, 0x00C1EA80, 0x00C1EB30, 0x00C1EBF0, 0x00C2E140, 0x00C308A0 and 0x00C3AB50. They include libpk/CScriptHost.h, check a member's offset, or declare the class; no symbol comes from it. The test of 0x00C097F0 uses the typedef.
- **Rows outside the kit, in a comment** (16): 0x00C0F110, 0x00C0F120, 0x00C0F130, 0x00C0F140, 0x00C0F150, 0x00C0F6E0, 0x00C0F8E0, 0x00C0FAE0, 0x00C12E50, 0x00C16E10, 0x00C2E4D0, 0x00C2E610, 0x00C2E7A0, 0x00C2EB00, 0x00C30BE0 and 0x00C3B0E0.
- **descriptive_names.tsv:** 22 notes end in `was:` and the name before this kit.
- **Naming lines and earlier notes:** the lines `Naming (kit C_BANK_CLASS_1 ...): the self was ...` in the rows, one comment in libpk/CStreamSoundBank.h, and the notes of earlier dates in the journals.
- **File names.** A row's file keeps its name when the class changes, as in every naming kit.

The script class NScript::CQ_HobbeCaveScript::CHobbeTorrent and NUISystem::CChangingStateComponent are real classes; their rows are untouched. The unwind rows 0x01211DC1 and 0x01211E45 had the name of ReadDeferredBank 0x00C16F00 in self_symbols.tsv. Their parents are ProcessBankEntry 0x00C16D90 and ReadMetadataBank 0x00C17400, whose code stands in the same file; each has its parent's name now.

The binding of the writer's class table 0x012B1AA0 keeps 0x00C09110 as its witness, the function that stores it (at 0x00C09177).

The descriptive lines of 0x00C091A0, 0x00C09B10, 0x00C09B20, 0x00C0E580 and 0x00C308A0 named the old class or its header in their notes; the kit replaces the notes, not the names.

**The visitor of 0x00C088C0.** 0x00C09B10 and 0x00C09B20, the destructor and the deleting destructor of `CPurgeOwnersVisitor`, keep their names. Their files write the class table 0x012B1B70, whose slot 0 (Visit, 0x00C088C0) has the bank as its parameter, so they set FABLE_RETAIL_BANK_CLASS and name the one class there.

## Names

The slot names of 0x012B25A8 are those of LHA::CBank, and CSoundSystem::LoadBank is that of LHA::CSystem (class records of Ego_r.pdb and FableWin.pdb). All other names are descriptive, since libpk has no PDB record and no RTTI; rebuild/oracles/descriptive_names.tsv has a line for each. No address has two names, and no name stands on two addresses.

Renamed functions of the kit:

- 0x00C088C0 `CPurgeOwnersVisitor::Visit` (at HEAD `?Visit@CPurgeOwnersVisitor@@UAEXPAVCScriptHost@@@Z`)
- 0x00C08940 `CSoundSystem::DeleteBank` (at HEAD `?Process@CEventQueue_00c08940@@QAEXPAUCEvent_00c08940@@@Z`)
- 0x00C08A00 `CSoundSystem::DeleteAllBanks` (at HEAD `?ProcessAll@CEventQueue_00c08a00@@QAEXXZ`)
- 0x00C08D40 `CSoundSystem::LoadBank` (at HEAD `?LoadBank@CSystem@@UAEPAVCUnprovenPKObject_00c099f0@@PBGABUCBankParams_00c08d40@@@Z`)
- 0x00C09860 `PKSerialiseCWriter::`scalar deleting destructor'` (at HEAD `??_GCRequest_00c09110@@UAEPAXI@Z`)
- 0x00C098D0 `PKCTRList<CStreamSoundBank>::~PKCTRList` (at HEAD `??1T@@QAE@XZ`)
- 0x00C098F0 `PKCAutoDelete<CStreamSoundBank>::~PKCAutoDelete` (at HEAD `??1CScopedObjectPointer@@QAE@XZ`)
- 0x00C09920 `PKCAutoDelete<CStreamSoundBank>::GetChecked` (at HEAD `?GetChecked@?$PKCAutoDelete@VCUnprovenPKObject_00c099f0@@@@QAEPAVCUnprovenPKObject_00c099f0@@XZ`)
- 0x00C099F0 `PKCAutoDelete<CStreamSoundBank>::Release` (at HEAD `?Release@?$PKCAutoDelete@VCUnprovenPKObject_00c099f0@@@@QAEPAVCUnprovenPKObject_00c099f0@@XZ`)
- 0x00C09DB0 `PKCTRUnkeyedList<CStreamSoundBank>::~PKCTRUnkeyedList` (at HEAD `??1T@@QAE@XZ`)
- 0x00C09E40 `PKCTRList<CStreamSoundBank>::MorphToArray` (at HEAD `?MorphToArray_00c09e40@T@@QAEXXZ`)
- 0x00C09E50 `PKCTRList<CStreamSoundBank>::MorphToTree` (at HEAD `?MorphToTree_00c09e50@T@@QAEXXZ`)
- 0x00C09E60 `PKCTRList<CStreamSoundBank>::Find` (at HEAD `?Find_00c09e60@T@@QAE_NPAX@Z`)
- 0x00C09E80 `PKCTRList<CStreamSoundBank>::Remove` (at HEAD `?Remove@?$PKCTRList@VCScriptHost@@@@UAEXPAVCScriptHost@@@Z`)
- 0x00C09EA0 `PKCTRList<CStreamSoundBank>::Add` (at HEAD `?Add_00c09ea0@T@@QAEXH@Z`)
- 0x00C09EC0 `PKCTRList<CStreamSoundBank>::GetFirst` (at HEAD `?GetFirst@?$PKCTRList@VCUnprovenListItem_012b1c00@@@@UAEPAVCUnprovenListItem_012b1c00@@XZ`)
- 0x00C09ED0 `PKCTRList<CStreamSoundBank>::GetLast` (at HEAD `?GetLast@?$PKCTRList@VCUnprovenListItem_012b1c00@@@@UAEPAVCUnprovenListItem_012b1c00@@XZ`)
- 0x00C09EE0 `PKCTRList<CStreamSoundBank>::GetItemByIndex` (at HEAD `?GetItemByIndex@?$PKCTRList@VCUnprovenListItem_012b1c00@@@@UAEPAVCUnprovenListItem_012b1c00@@J@Z`)
- 0x00C09EF0 `PKCTRList<CStreamSoundBank>::Reserve` (at HEAD `?Reserve@?$PKCTRList@VCUnprovenListItem_012b1c00@@@@UAEXJ@Z`)
- 0x00C09F00 `PKCTRList<CStreamSoundBank>::GetCount` (at HEAD `?GetCount@?$PKCTRList@VCUnprovenListItem_012b1c00@@@@UAEJXZ`)
- 0x00C09F10 `PKCTRList<CStreamSoundBank>::`scalar deleting destructor'` (at HEAD `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z`)
- 0x00C0A160 `CSoundSystemList::~CSoundSystemList` (at HEAD `??1CVtable_012b1c98@@QAE@XZ`)
- 0x00C0A1B0 `PKCTRUnkeyedList<CStreamSoundBank>::TransferAllFrom` (at HEAD `?TransferAllFrom@CSoundSystemList@@UAEXPAV?$PKCTRList@VCScriptHost@@@@@Z`)
- 0x00C0A220 `PKCTRUnkeyedList<CStreamSoundBank>::IsEqual` (at HEAD `?PKCTRList_IsEqual_00c0a220@@YG_NPAX0@Z`)
- 0x00C0A240 `PKCTRUnkeyedList<CStreamSoundBank>::IsLess` (at HEAD `?PKCTRList_IsLess_00c0a240@@YGHII@Z`)
- 0x00C0A250 `PKCTRUnkeyedList<CStreamSoundBank>::IsKeyEqual` (at HEAD `?PKCTRList_ErrorHandler_00c0a250@@YGJPAX0@Z`)
- 0x00C0A300 `PKCTRUnkeyedList<CStreamSoundBank>::IsKeyLess` (at HEAD `?PKCTRList_ErrorHandler_2_00c0a300@@YGJPAX0@Z`)
- 0x00C0A3B0 `PKCTRList<CStreamSoundBank>::ForEach` (at HEAD `?ForEach@?$PKCTRList@VCScriptHost@@@@UAEXPAX@Z`)
- 0x00C0A400 `PKCTRItemAdapter<CStreamSoundBank>::~PKCTRItemAdapter` (at HEAD `??1?$PKCTRItemAdapter@VCScriptHost@@@@UAE@XZ`)
- 0x00C0A410 `PKCTRItemAdapter<CStreamSoundBank>::Visit` (at HEAD `?Visit@?$PKCTRItemAdapter@VCScriptHost@@@@UAEXPAX@Z`)
- 0x00C0A430 `PKCTRItemAdapter<CStreamSoundBank>::`scalar deleting destructor'` (at HEAD `??_G?$PKCTRItemAdapter@VCScriptHost@@@@UAEPAXI@Z`)
- 0x00C0A470 `CSoundSystemList::`scalar deleting destructor'` (at HEAD `?VecDel@T@@QAEPAXI@Z`)
- 0x00C0A530 `PKCTRUnkeyedList<CStreamSoundBank>::`scalar deleting destructor'` (at HEAD `?ScalarDeletingDestructor_00c0a530@T@@QAEPAXI@Z`)
- 0x00C0A660 `CSoundSystemList::CSoundSystemList` (at HEAD `??0CVtable_012b1c98@@QAE@PAX@Z`)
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

libpk/CStreamSoundBank.h has the class now (`FABLE_RETAIL_BANK_CLASS`; `FABLE_RETAIL_BANK_LOAD_LOG` gives the load log and the request alone). 

**The old name in the headers.** libpk/CCustomDriver.h, CDriverGroup.h, CSoundSystemVisitors.h, PKCCustomDrivers.h and CBankProcessor.h still say `CScriptHost`. With FABLE_RETAIL_BANK_CLASS, off by default, the word is a typedef of `CStreamSoundBank` in the first four, and libpk/CBankProcessor.h includes libpk/CStreamSoundBank.h with the same typedef in place of libpk/CScriptHost.h. So the compiled names have one class, and no row outside the kit reads another text. libpk/CScriptHost.h, the sixth header, holds the class with the old name, and libpk/CLoadLog.h names it in a comment. C_BANK_CLASS_2 lands directly after this kit. It writes the one name into the headers, takes the typedef out and removes libpk/CScriptHost.h; it changes no name and no byte. FABLE_RETAIL_BANK_CLASS stays in libpk/CStreamSoundBank.h as an ordinary opt-in for the class. Account A agreed to this (log, 2026-12-26 14:15 and 16:29 UTC).

A file that sets the switch must not reach libpk/CScriptHost.h: a declaration of the old class after the typedef stops VC7.1 with an internal error. I followed the includes of all changed sources and tests with their switches: none that sets it reaches the header. Three files that do not set it still do, through libpk/CBankProcessor.h, as at HEAD: 0x00C17820 with its test, and 0x00C196A0. No symbol of their objects has the old name.

**No symbol has the old name after the kit.** "Where the old name stays" above has the check over all landed objects and the four oracle tables. A first run of it found two rows outside the kit that referred to the name, 0x00C09B10 and 0x00C09B20, through slot 0 of the class table of `CPurgeOwnersVisitor`; both are rows of the kit now.

**Changed without a switch:** libpk/CSoundSystemOwner.h. The list of banks is `CSoundSystemList m_banks` (was `CVtable_012b1c98 Tree`), the dispatcher `CItemDispatcher m_items`, and DeleteBank and DeleteAllBanks are declared. 43 rows are in the kit only because the text of this header changes for them; their own code is the same: 0x00C089F0 0x00C08B70 0x00C08C50 0x00C09270 0x00C092D0 0x00C0A550 0x00C0A560 0x00C0A570 0x00C0A580 0x00C0A590 0x00C0A5A0 0x00C0A5B0 0x00C15C70 0x00C1C110 0x00C34410 and the unwind rows 0x01210A77 0x01210A7F 0x01210B5A 0x01210B6C 0x01211C18 0x01212460; and, as rows that landed with the kits C_PKTABLES_7, C_EVENT_LISTS_1 and C_ATMOS_1, 0x00C088D0 0x00C08B80 0x00C09AD0 0x00C0AB60 0x00C0AF20 0x00C0B380 0x00C11180 0x00C111C0 0x00C14C30 0x00C15A70 0x00C15C00 0x00C16050 0x00C2CAD0 with the unwind rows 0x01210A00 0x01210A5A 0x01210A62 0x01210E3E 0x01210F03 0x01211C06 0x01211C72 0x01211C7A 0x012139B7.

Three more rows of C_PKTABLES_7 read libpk/PKCBinaryDataWriterStream.h, where the interface of the write stream takes its one name `PKSerialiseCWriter`: 0x00C088B0, 0x00C08D20 and 0x00C09AE0. The objects of 0x00C08D20, 0x00C09AD0 and 0x00C09AE0 hold the class table 0x012B1AA0 of that interface, so the name of the table changes in them; their code does not.

libpk/PKCBinaryDataWriterStream.h names the interface of the writer `PKSerialiseCWriter` (was `CRequest_00c09110`). Only rows of the kit include it.

libpk/CItem.h gets two additions, both in the `CItemDispatcher` of 0x20 bytes. Lock and Unlock (0x00C10100, 0x00C100F0) stand under the new switch FABLE_RETAIL_CITEMDISPATCHER_LOCK. FindItem (0x00C10140) stands under FABLE_RETAIL_CITEMDISPATCHER_FINDITEM, a switch that exists already for the other form of the class in the same header. Three files set it: 0x00C196A0 is a row of the kit, 0x00C10140 and 0x00C2E4D0 are not. The objects of all three were compiled with the header before and after the kit and are the same (objcmp.py).

By small switches that are off by default: engine/CString.h the one declaration of 0x00C0DF20 named above (FABLE_RETAIL_CSTRING_APPEND_POINTER), and libpk/CSoundSystemVisitors.h the driver visitors (FABLE_RETAIL_CDRIVERVISITOR_CLASSES).

Off by default, and set by 0x00C17640 alone: `FABLE_RETAIL_LIBPK_WORD_MEMBERS`. Under it libpk/PKCCriticalSection.h holds a CRITICAL_SECTION (engine/Win32Types.h) in place of 0x18 bytes, and the first 0x48 bytes of the reader in libpk/PKCBufferedReader.h are words, with the two known members by name. As byte arrays they gave our 0x00C16F00 a security cookie under /GS, which Fable.exe does not have. That shows only that no byte array stands there; the unnamed members of the reader are unknown.

Off by default: `FABLE_RETAIL_CAUDIOFORMAT_CTOR` (libpk/CAudioFormat.h), `FABLE_RETAIL_CSOUNDEVENTMANAGER_RELEASE_BANK` (libpk/CSoundEventManager.h), `FABLE_RETAIL_SAMPLE_CLASSES` (libpk/CCustomDriver.h) and `FABLE_RETAIL_PKSERIALISECPARSER_CONSTRUCTORS` (engine/PKSerialiseCParser.h: the two constructors, and the writer by its class).

Headers that another kit of account C changed before; all of these have landed: engine/PKSerialiseCParser.h (after C_BANKREC_1), libpk/CBankProcessor.h (after C_BANKREC_1), libpk/CItem.h (after C_PKTABLES_5), libpk/CDriverGroup.h (after C_PKLISTS_3), libpk/CSoundEventManager.h (after C_PKTABLES_4, C_PKTABLES_7), libpk/CSoundSystemOwner.h (after C_PKTABLES_7, C_EVENT_LISTS_1, C_ATMOS_1), engine/CString.h (after C_PKTABLES_7), libpk/CSoundAtmos.h (after C_EVENT_LISTS_1), libpk/CAudioFormat.h (after C_DRIVERTAB_1), libpk/PKCBinaryDataWriterStream.h (after C_PKTABLES_7).

**Four tables of base classes get a name.** Two belong to interface classes. The constructors of the kit hold them, and no row bound them: `LHA::CCustomDrivers` 0x012B2AA8 (two pure slots, stored at 0x00C16612 by its constructor 0x00C16610, which has no row; in the object of 0x00C165A0 and its unwind row 0x01211CE4) and `LHA::CDriver` 0x012B33DC (five pure slots, stored at 0x00C1E252 by its constructor 0x00C1E250, which has no row; in the object of 0x00C1E5A0). The other two belong to the list of the banks: `PKCTRList<CStreamSoundBank>` 0x012B1C00 (16 slots, the first four pure; stored at 0x00C09E28 by its constructor 0x00C09E20) and `PKCTRUnkeyedList<CStreamSoundBank>` 0x012B1DE0 (17 slots; stored at 0x00C0A51B by its constructor 0x00C0A510). Only a constructor or destructor that writes a table can bind it, and these two constructors have no row. The list's own constructor and destructors write both tables on the way, as do the unwind rows that include that code, so 20 rows hold the first and 19 the second. TABLE_CHANGES.tsv binds all four. Every slot was compared with Fable.exe, and behind each table the next one starts. 

**VT_ACCEPT.tsv has 20 records,** one for each row that holds the two list tables: 0x00C094A0, 0x00C09DB0, 0x00C09F10, 0x00C0A160, 0x00C0A470, 0x00C0A530, 0x00C0A660, 0x01210BAE, 0x01210BB6, 0x01210BBE, 0x01210BC9, 0x01210BD4, 0x01210BDC, 0x01210BE7, 0x01210BF2, 0x01210BFD, 0x01210C08, 0x01210C13, 0x01210CE0 and 0x01210DA0 (0x00C09F10 holds the first table only). The reason is the same in all: no landed row binds the address, and libpk has no type descriptors. A allowed them for this reason only (2026-12-26 22:37 UTC). The three rows with the interface tables need no record, because their verdict is the one of HEAD.

**0x00C0F010** (the deleting destructor of `CDriverVisitor`) makes the compiler write the table by a helper that calls the destructor. A first form with a derived class of its own would have left the table of that class in the object, which Fable.exe does not have.

**The load log.** libpk/CStreamSoundBank.h takes `CLoadLog` from libpk/CLoadLog.h, the landed header where the list is a member of the log. libpk/CScriptHost.h defines a class of the same name with the list as its base, so no file may include both. No file of the kit includes both (read from the includes of every changed source and test, with their switches), and with the switches left out of account no landed row from 0x00C00000 to 0x00C4FFFF or in the unwind block 0x0121xxxx includes both. At HEAD 0x00C172F0, 0x00C17640 and the caller that stands beside 0x00C17260 in its file name the destructor 0x00C30940 as a virtual one, `??1CLoadLog@@UAE@XZ`. Here all three name `??1CLoadLog@@QAE@XZ`, which is the name of its own row. That is the right one: the constructor 0x00C308F0 and the destructor write one class table, 0x012B4CC0 of the list at +0, and a log with a virtual destructor would have a class table of its own and write it in both.

**0x00C196A0.** This row joins because libpk/CSoundSystemOwner.h names the member at +0x3C `m_items` now, and the row reads it. Its code does not change.

## Compiler flags

19 rows get new flags in the catalog (CATALOG_EDITS.tsv):

- from `none` to `/O2 /Oy /W3 /EHsc`: 0x00C09DB0, 0x00C0A470, 0x00C0A530, 0x00C0F4B0, 0x00C0FFA0, 0x00C1E230, 0x00C0E580, 0x00C0E590, 0x00C1D8B0
- from `/O2 /Oy /W3 /EHsc` to `/O2 /Oy /W3 /EHsc /GS`: 0x00C16CE0, 0x00C16D90, 0x00C16F00, 0x00C17400, 0x01211DAC, 0x01211DC1, 0x01211DE8, 0x01211DF3, 0x01211DFE, 0x01211E45

**The load chain (ten rows).** 0x00C16CE0, 0x00C16D90, 0x00C16F00 and 0x00C17400 and their unwind rows 0x01211DAC, 0x01211DC1, 0x01211DE8, 0x01211DF3, 0x01211DFE and 0x01211E45 take the flags of the file they include, 0x00C17640: /GS is added. In Fable.exe only 0x00C174A0 and 0x00C17640 have a security cookie; the other four have no local byte array and need none.

**Nine rows with /EHsc.** Six of them belong to the rename part; the other three are named in part 2. Of the six, four are thin rows and take the flags of their files. 0x00C0FFA0 stands in slot 6 of 0x012B25A8 and 0x00C0E590 in slot 6 of 0x012B221C, which the file of 0x00C0ECE0 stores; 0x00C0E580 is the destructor of LHA::CBank, which that file defines. 0x00C1E230 stands in slot 0 of 0x012B33C0, which the file of 0x00C1E110 stores. 0x00C0F4B0, the deleting destructor of the visitor CFindDriverByIndex, calls the implicit destructor 0x00C0F000 in Fable.exe; VC7.1 writes that call only with /EHsc and expands the destructor without it. The same holds for 0x00C1D8B0, ~CStreamedSample: 0x00C1DD30 calls it, and without /EHsc the copy of the deleting destructor in its file had it expanded.

**The bank's file.** The file of 0x00C0ECE0 defines three functions in the order of Fable.exe: `LHA::CBank::~CBank` 0x00C0E580, `~CStreamSoundBank` 0x00C0ECE0 and the constructor 0x00C0EDF0. ~CBank is expanded in 0x00C0ECE0 (the store of 0x012B221C at 0x00C0EDDC) and in its deleting destructor 0x00C0E590; the table 0x012B221C is stored nowhere else but at 0x00C0E572, 0x00C0E580, 0x00C0E598 and 0x00C0EDDC. So it is an ordinary function of the same source file and stays strong. The rows 0x00C0E580, 0x00C0E590 and 0x00C0EDF0 are thin rows of that file.

The own function of each of these rows is byte-equal to Fable.exe with the flags, and no other function of the files changes. The flags stood in a local commit for the build only; the pre-check and the gate read them from CATALOG_EDITS.tsv.

## Callers

One landed row outside the kit calls a function of the kit by another name than its new one: 0x00C267E0 (OPEN_CALLERS.tsv). The class in its calls is right already; the types of the arguments and results differ.

| Function | Its name in the calls of 0x00C267E0 | Its name after the kit |
|---|---|---|
| 0x00C0E7E0 | `?CreateSample@CStreamSoundBank@@QAEPAVCSoundSample@@PAUSSampleFormat@@JJJ@Z` | `?CreateBufferedSample@CStreamSoundBank@@QAEPAUCSample@@PBUCAudioFormat@@KJJ@Z` |
| 0x00C0E870 | `?CreateDriver@CStreamSoundBank@@QAEPAVCSoundDriver@@PAVCSoundSample@@PBVCSoundPlayParameters@@@Z` | `?CreateDriver@CStreamSoundBank@@QAEPAUCDriver@@PAUCSample@@ABUCSoundPlayParameters@@@Z` |

It is so at HEAD too. The row holds no class table of the kit, so it waits for a kit of names after the table kits.

## Thin rows

These rows include the file that emits their function, and have no code of their own:

- 0x00C09860 of 0x00C09110
- 0x00C09DB0, 0x00C0A160, 0x00C0A470, 0x00C0A530 of 0x00C0A660
- 0x00C0EF10 of 0x00C0EB20
- 0x00C0E580, 0x00C0E590, 0x00C0EDF0, 0x00C0FFA0 of 0x00C0ECE0
- 0x00C16CE0, 0x00C16D90, 0x00C16F00, 0x00C17400, 0x00C174A0 of 0x00C17640
- 0x00C1DD30 of 0x00C1D880
- 0x00C1E230 of 0x00C1E110
- 0x00C1EC40 of 0x00C1EAA0

## Proof

- **Bytes.** Every row's own function was compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length. All are equal, and every call and data reference with a known name goes to the address it has in Fable.exe.
- **Tables.** 96 objects of the kit hold class tables; step 6 refuses none. In 70 every slot and every length agrees with Fable.exe (vtgate2.py). 20 have a VT_ACCEPT record, as described above; there too every slot is equal (vtnortti.py). 6 have the verdict of HEAD: the three with the interface tables, and 0x00C30F60 with its unwind rows 0x0121406C and 0x01214077, where the tables of two local classes, `Callback` and `CriteriaCallback`, have no binding, as at HEAD. Slot 0 of each table was read apart (slot0.py). Each table that leaves a row has its line in VT_GONE.tsv.
- **Copies that the rows use.** usedcopies.py: 0 used copies and 0 unused copies differ from their home.
- **Copies outside the kit (step 6b).** 0 clashes, 0 copies that differ.
- **Selection change (step 7d).** 23 homes, 0x00C098D0, 0x00C098F0, 0x00C09DB0, 0x00C09E40, 0x00C09E50, 0x00C09E60, 0x00C09EA0, 0x00C09F10, 0x00C0A160, 0x00C0A1B0, 0x00C0A220, 0x00C0A240, 0x00C0A250, 0x00C0A300, 0x00C0A470, 0x00C0A530, 0x00C0A660, 0x00C0F000, 0x00C0F4B0, 0x00C0FFA0, 0x00C1DD30, 0x00C1E230, 0x00C1EC40, go from strong to pick-any. 8 of them are deleting destructors (0x00C09F10 0x00C0A470 0x00C0A530 0x00C0F4B0 0x00C0FFA0 0x00C1DD30 0x00C1E230 0x00C1EC40), which VC7.1 always makes pick-any. 10 are members of class templates (0x00C098D0 0x00C098F0 0x00C09DB0 0x00C09E40 0x00C09E50 0x00C09E60 0x00C09EA0 0x00C0A1B0 0x00C0A220 0x00C0A240): the language rule makes them pick-any. 5 stand in HOME_CHANGE.tsv and on the MAY list of home_change.py (0x00C0A160 0x00C0A250 0x00C0A300 0x00C0A660 0x00C0F000). The 4 unwind rows of such a home change with it: 0x01210CE0 0x01210D00 0x01210D20 0x01210DA0. No other home changes.
- **Step 7b (owner link).** No unresolved name and no double definition is gained.
- **Tests.** 281 rows have a test and pass it with the text of the kit (kit_tests.log).
- **Rows that include the headers or a changed source (--headers).** 2374 landed rows outside the kit include one of the 16 changed headers. In none of them does the text after the preprocessor change (hdreq.py, the comparison of gate step 4b).
- **Local models.** local_models.py: 217 sources, 0 new models. No row lays a local class over another object by a cast (viewcheck: 0).

**Names closed.** EXPECTED_MOVES.tsv has 158 addresses that got a name: 93 end as agree_descriptive, 60 end as agree_std, 5 end as agree_unverified.

**NONAME lines** (calls to a name without a home, in the objects of the rows): none.

**Signature check** (pdb_sig_check.py): 0 names have another signature in a PDB.

**LEFT.tsv.** No line: all 281 rows proved.

**Open work.**

- C_BANK_CLASS_2 follows directly, with no kit between that uses these headers or the switch. After it the typedef, the switch and libpk/CScriptHost.h are gone and the old name stands nowhere under rebuild/src, include, tests and oracles; it changes no name and no byte.
- The two local classes `Callback` and `CriteriaCallback` in the file of 0x00C30F60 are stand-ins; their tables have no name of their own yet.
- 0x00C267E0, a row outside the kit, calls 0x00C0E7E0 and 0x00C0E870 by other names (OPEN_CALLERS.tsv).
- 0x00C098E0, the constructor of PKCAutoDelete<CStreamSoundBank> (11 bytes), has no row; nothing in Fable.exe refers to it.
- 0x00C09E20 and 0x00C0A510, the constructors of PKCTRList<CStreamSoundBank> and PKCTRUnkeyedList<CStreamSoundBank>, have no row. They store the tables 0x012B1C00 and 0x012B1DE0, which this kit binds by hand for that reason.
- The file manager at +0x5C of the sound system is still declared as `CProcessor_00c09110*`; it is a PKCFileManager (0x00C08D40 and 0x00C09110 cast it, as 0x00C08D40 did at HEAD). That goes with the kit of the sound system's start-up, together with its two derived classes.

**Not checked.** The game was not run.

**Gate.** The full gate passed on FullDecomp-C 5f3e7a38d9; stage sha 3117f97a9271ec7d8ad78fe4b6e9b9b9060ebcb7.

## Landing

- Queue subject: land: the sound bank is one class, CStreamSoundBank, and the sound system writes whole class tables, 281 rows
- Body: 281 rows, 134 of them edited. The class with table 0x012B25A8 had ten names in the tree. It is CStreamSoundBank now, and the functions that work with it have one name each. The constructors and destructors of the bank, its samples and the sound system stand on shared classes, so VC7.1 writes all slots of their class tables. The names are descriptive or those of the interfaces LHA::CBank and LHA::CSystem.
