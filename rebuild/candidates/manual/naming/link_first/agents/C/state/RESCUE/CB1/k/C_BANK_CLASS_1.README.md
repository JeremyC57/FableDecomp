# C_BANK_CLASS_1: the sound bank with table 0x012B25A8 is one class, CStreamSoundBank, and its functions have one name each

Account C link-first kit, 188 rows: 103 rows with code of their own, 80 rows that are unwind code of 41 of them, and five rows of which only the test changes. Built from account A's hand-over (NE4, agents/A/WIP/NE4/BANK_CLASS_1) and the reader's replay of it, on the landed C_BANK_LISTS_1, C_ATMOS_1, C_EVENT_LISTS_1 and C_ATMOS_2. Names and class models only: the function of every row keeps its bytes. A allowed the size (log of 2026-12-24, 13:59 and 14:32 UTC).

## What was wrong

The class with table 0x012B25A8 (0xA4 bytes) had these names in the tree: CScriptHost, CScriptHost_00c0e600, CUnprovenPKObject_00c099f0, CVtable_012b25a8, CCombatAbilityStrafeDef, CMemoryArena, CHobbeTorrent, CHTE_Executioner, CCollection and CFactory. Functions that work with it called each other under names that no row defines.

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
- **0x00C08940** was `CEventQueue_00c08940::Process`; the bank's DeleteMe and 0x00C08A00 called it by two more names. It is CSoundSystem::DeleteBank. 0x00C08A00, which the destructor 0x00C09380 called ProcessAll, is DeleteAllBanks.
- **PKCAutoFile**, the holder of an open file: its destructor 0x00C31D90 was `CChangingStateComponent::AddChildDynamically`, and GetChecked 0x00C31DB0 returned `void*` in its row and `CAudioFile*` for its callers.
- **0x00C2E0C0**, the constructor of the bank processor, had one spelling in its row and another in libpk/CBankProcessor.h.
- **The samples.** The classes of table 0x012B32A0 (CStreamedSample, the sample that stays in the file) and 0x012B33C0 (CBufferedSample, the one in memory that an event asked for) are complete in libpk/CCustomDriver.h, beside CSample and CMemorySample. Seven of their slots were `GetIntMember` / `ReturnZero` placeholders; 0x00C1D8C0, 0x00C1D950 and 0x00C1D820 were members of CScriptModuleTimer.
- **0x00C0DF20** is `CString::operator<<(const void*)`, which formats with "%p"; engine/CString.h declared it for `const unsigned short*`.

**One text for the load chain.** 0x00C16CE0, 0x00C16D90, 0x00C16F00, 0x00C17400, 0x00C174A0 and 0x00C17640 are functions of one retail source file. The rows had five different copies of it. All six have the same text now; each compiles to retail's bytes, 0x00C16F00 with its own flags (no /GS) as before.

## The 80 unwind rows

They have no code of their own: each includes the source of its parent. By parent:

| Parent | Unwind rows |
|---|---|
| 0x00C08940 | 0x01210A12 |
| 0x00C08A00 | 0x01210A24 |
| 0x00C08D40 | 0x01210A94, 0x01210A9F, 0x01210AAD, 0x01210AB8, 0x01210AC3, 0x01210ACE, 0x01210AF0 |
| 0x00C091A0 | 0x01210B36 |
| 0x00C09380 | 0x01210B7E, 0x01210B86, 0x01210B91, 0x01210B9C |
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

In 67 of them no line changes; they are in the kit because the object they share with the parent has the new names. In thirteen one line changes, a comment:
- the `// Leaf:` line, which names the parent: 0x01210A12, 0x01210D40, 0x01211007, 0x01211046, 0x01211DE8, 0x01211DF3, 0x01211DFE, 0x01211E82, 0x01212640, 0x0121264B;
- the first line, which names the parent in words: 0x01210C40, 0x01210C60, 0x0121106D.
The tests of six change with those of their parents: 0x01211DE8, 0x01211DF3, 0x01211DFE, 0x01211E82, 0x01213952, 0x0121395A.

## Five rows of which only the test changes

0x00C08B80, 0x00C08C50, 0x00C09110, 0x00C09270 and the unwind row 0x01213C1A. Their tests define functions of the classes that libpk/CSoundSystemOwner.h and libpk/CBankProcessor.h rename (`CVtable_012b1c98`, `CLockPair_00c10100`, the constructor of CBankProcessor), and would not compile any more. They define the same functions under the new names; what they check is unchanged. The rows' sources stay as they are.

## Where the old name stays

After this kit no other landed row, test, header or oracle line has an old name of the bank's class, except these:
- **The 35 rows of C_BANK_CLASS_2**, which still include libpk/CScriptHost.h or name the class in a comment. None of them has the class in its own name or in the name of a function that it calls, so no address has two names between the kits: 0x00C0EEF0, 0x00C0F110, 0x00C0F120, 0x00C0F130, 0x00C0F140, 0x00C0F150, 0x00C0F6E0, 0x00C0F8E0, 0x00C0FAE0, 0x00C12E50, 0x00C16E10, 0x00C17260, 0x00C1D7F0, 0x00C1D9A0, 0x00C1E080, 0x00C1E090, 0x00C1E0C0, 0x00C1E0D0, 0x00C1E0E0, 0x00C1EA20, 0x00C1EA50, 0x00C1EA80, 0x00C1EB30, 0x00C1EBF0, 0x00C2E140, 0x00C2E4D0, 0x00C2E610, 0x00C2E7A0, 0x00C2EB00, 0x00C308A0, 0x00C30BE0, 0x00C30CA0, 0x00C30D50, 0x00C3AB50, 0x00C3B0E0.
- **libpk/CScriptHost.h** itself, which those rows include.
- **"was" notes:** the lines `Naming (kit C_BANK_CLASS_1 ...): the self was ...` in the rows, one comment in libpk/CStreamSoundBank.h, and the notes of earlier dates in the journals.
- **File names.** A row's file keeps its name when the class changes (the catalog's Source and TestSource, for instance twelve `CScriptHost_...`), as in every naming kit.
- **Tables that the landing writes:** rebuild/oracles/data_vas.tsv names five class tables by the old witness names (0x012B1D44, 0x012B221C, 0x012B25A8, 0x012B32A0, 0x012B33C0), and link_order_first.tsv has one line (home 0x00C09920, row 0x00C08D40) with the old name of GetChecked. The kit does not edit them.
The script class NScript::CQ_HobbeCaveScript::CHobbeTorrent and NUISystem::CChangingStateComponent are real classes; their rows are untouched. The descriptive lines of 0x00C09B10, 0x00C09B20 and 0x00C0E580, rows outside the kit, named the old class in their notes; the kit replaces the notes, not the names.

## One home change on A's MAY list, and the selection changes by the language rule

The home 0x00C0F000 goes from strong to pick-any (HOME_CHANGE.tsv). HOMEX It is ~CFindDriverByIndex, the destructor of the visitor that GetDriver 0x00C0EA70 sends over the drivers. Read by A and C in Fable.exe: 0x00C0EA70 builds the visitor (table 0x012B2240) on its stack, sets state 0, calls slot 10 and returns at 0x00C0EAC3 without a call of the destructor, while its unwind code 0x01211070 jumps to 0x00C0F000; the other reference is the call at 0x00C0F4B3 in the deleting destructor 0x00C0F4B0; no data word names it. So the destructor is inline: at the end of 0x00C0EA70 its only store goes into a dead object and is dropped. This is the dead table store that inline_places.py names as the exception to MISSING. The copy in the object of 0x00C0EA70 equals the home.

**Why its seven bytes name 0x012B2238 and not 0x012B2240:** 0x012B2238 is the table of the base class CDriverVisitor (slot 0 pure, slot 1 its deleting destructor 0x00C0F010). The base's destructor is expanded in the derived one, whose own store before it is dropped. 0x00C0F000 is not the base's destructor.

SELX

## Headers

Thirteen files. libpk/CStreamSoundBank.h has the class now (`FABLE_RETAIL_BANK_CLASS`; `FABLE_RETAIL_BANK_LOAD_LOG` gives the load log and the request alone). These changes act without a switch, because the class has one name in all of them; the including rows are measured below:
- libpk/CCustomDriver.h, CDriverGroup.h, CBankProcessor.h, CSoundSystemVisitors.h, PKCCustomDrivers.h: CScriptHost becomes CStreamSoundBank.
- libpk/CSoundSystemOwner.h: the list of banks is `CSoundSystemList m_banks` (was `CVtable_012b1c98 Tree`), the dispatcher `CItemDispatcher m_items` (was `CLockPair_00c10100 Locks`); DeleteBank and DeleteAllBanks are declared.
- libpk/CItem.h: CItemDispatcher declares Lock and Unlock. libpk/CSoundAtmos.h: a comment.
- engine/CString.h: the one declaration of 0x00C0DF20 named above.
Off by default: `FABLE_RETAIL_LHA_CBANK_DTOR_INLINE` (engine/LHA_CBank.h; the unit of 0x00C0ECE0 has the base's destructor inline), `FABLE_RETAIL_CAUDIOFORMAT_CTOR` (libpk/CAudioFormat.h), `FABLE_RETAIL_CSOUNDEVENTMANAGER_RELEASE_BANK` (libpk/CSoundEventManager.h), `FABLE_RETAIL_SAMPLE_CLASSES` (libpk/CCustomDriver.h).

**Without users after this kit and C_BANK_CLASS_2:** libpk/CScriptHost.h. The file stays as it is; A decides whether it goes.

## Two slips in retail, kept

When a bank file does not open, 0x00C174A0 appends the wide path with the operator for pointers: the message shows an address, not the name. 0x00C100F0, called when a load is done, turns the first list of the dispatcher into an array and then the same list into a tree again; its counterpart 0x00C10100 handles both lists. The rows say so.

## Proof

- **Bytes.** Every row's own function was compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length. All are equal, and every call and data reference with a known name goes to the address it has in Fable.exe.
- **Class tables.** Every table that a row's own function stores was read against Fable.exe: 36 tables, 193 slots right, 19 pure slots; the deleting destructors in the objects have the bytes of the ones the tables name. 13 slots of five tables are not right yet. They are so at HEAD, the kit does not touch them, and they are open work:
  - 0x00C1E260 and 0x00C1E5A0, table 0x012B33F0 (CDriver), ten slots: the class has the SDK's names for the five functions, and the rows at 0x00C1E280, 0x00C1E300, 0x00C1E4D0 and after them still have stand-in names. The names of those rows are in a later kit of this lane.
  - 0x00C09380, tables 0x012B1C98 and 0x012B1AB0, two slots: the row has a class of its own for the list of banks, with one slot. Its copies of ??_GCSoundSystem and ??_GCActionBase_00c09380 differ from what Fable.exe has there, for the same reason. A later kit gives the row the shared class CSoundSystem.
  - 0x00C30F60, table 0x012B4D3C, one slot: the row declares CWaveDataReader::OnRecord with other parameter types than its home 0x00C31230.
- **Copies.** Used copies in the objects of the 103 rows were read against the full census: the only ones that differ from their homes are the two in 0x00C09380 named above. NONAME lines of the used-copies check for the kit's own rows: none.
- **Copies outside the kit (step 6b).** OUTSIDE
- **Tests.** TESTX
- **Including rows (--headers).** INCL
- **Local models.** LOCALS

**Names closed.** EXPECTED_MOVES.tsv: MOVES. No name of A's wait list.

**LEFT.tsv.** LEFTX

## Open work

- C_BANK_CLASS_2 (46 rows) follows: rows of the same family whose names do not change; it moves them to libpk/CStreamSoundBank.h.
- 0x00C098E0, the constructor of PKCAutoDelete<CStreamSoundBank> (11 bytes), has no row; nothing in Fable.exe refers to it.
- 0x00C172F0 and 0x00C09110 still call each other through `CProcessor_00c09110`, a view of PKCFileManager; that goes with the kit of the sound system's start-up.
- The class CSoundSystemList stands in libpk/CSoundSystemOwner.h now; its other rows follow in C_SYSTEM_LIST_1.
- 0x00C17740 (GetChecked of the owner of the bank data) and 0x00C1DF70 (the waiting read that 0x00C1D950 calls) keep their names.

**Not checked.** The game was not run.

## Landing

- Queue subject: land: the sound bank with table 0x012B25A8 is one class, CStreamSoundBank, 188 rows
- Body: 103 functions, 80 unwind rows and five tests. The class had ten names, among them CScriptHost; it implements LHA::CBank, whose type records give the slots their names. Functions of the load chain, the samples and the bank's owner get the one name that their callers use. 0x00C0F000 becomes pick-any (MAY list). Every own function still equals Fable.exe. Built from account A's hand-over (NE4).
