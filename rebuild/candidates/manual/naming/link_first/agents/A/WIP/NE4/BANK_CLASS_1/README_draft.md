# NE3_BANK_CLASS_1: the sound bank is one class, CStreamSoundBank, and its functions have one name each

Built at BASE with `respell_batch.py prep / build --headers` (row and header edits: `logs/edits.patch`). Names and class models; no function byte changes and no behaviour change is known.

**For the coordinator to decide: six rows change their selection, NODUPLICATES to ANY** (home changes; they are not in HOME_CHANGE.tsv, because home_change.py does not name them): 0x00C0F000, 0x00C0F4B0, 0x00C0FFA0, 0x00C1DD30, 0x00C1E230, 0x00C1EC40. 0x00C0F000 is the written destructor ~CFindDriverByIndex; the other five are deleting destructors, which the compiler always emits pick-any.

**The class.** The class with table 0x012B25A8 (0xA4 bytes) had these names in the tree: CScriptHost, CStreamSoundBank, CUnprovenPKObject_00c099f0, CVtable_012b25a8, CCombatAbilityStrafeDef, CMemoryArena, CHobbeTorrent, CHTE_Executioner, CCollection, CScriptBase and a few more. It is CStreamSoundBank everywhere now (the name that CSoundEventManager::PlayEvent 0x00C12E50 and its neighbours have). It implements LHA::CBank: the type records of FableWin.pdb and Ego_r.pdb give the interface seven slots, the table has seven, and PlayEvent receives the object as LHA::CBank&.

| slot | function | self at HEAD | the name now |
|---|---|---|---|
| 0 | 0x00C0E970 | `CScriptHost::Post` | DeleteMe |
| 1 | 0x00C0E980 | `CHTE_Executioner_00c0e980::Query` | GetAudioDriverCount |
| 2 | 0x00C0EB70 | `CCollection_00c0eb70::GetAt` | GetAudioDriver |
| 3 | 0x00C0EA10 | `CScriptHost::ClearEvents` | RemoveDeferredTriggerTable |
| 4 | 0x00C0E6B0 | `CScriptHost::GetQueuedEvent` | GetDeferredTriggerParams |
| 5 | 0x00C0E600 | `CScriptHost_00c0e600::TryActivate` | SetBinaryLocation |
| 6 | 0x00C0FFA0 | `CLandscapeBackgroundPatch_vector_deleting_destructor` | the deleting destructor |

`libpk/CStreamSoundBank.h` takes over `libpk/CScriptHost.h`, which is deleted: opt-in FABLE_RETAIL_BANK_CLASS gives the class, FABLE_RETAIL_BANK_LOAD_LOG the load log and the request alone. Members that rested on the idea of a script host have new names, all descriptive: AddDeferredTrigger (was QueueEvent), DeleteAllDrivers (DeleteAllScripts), DeleteSample (DestroyOwner), DeleteAllSamples (ClearAll), DeleteUnreferencedSamples (PurgeUnreferencedOwners), GetDriver, CreateBufferedSample, Lock, Unlock, GetAlignment.

**Calls that named something else.**
- 0x00C08D40 (CSoundSystem::LoadBank, slot 10 of LHA::CSystem) called 0x00C17640 as `CProcessor_00c09110::Load`; it is OpenBankFile. It called the constructor 0x00C0EDF0 and the owner's two accessors 0x00C09920 / 0x00C099F0 with a class of its own, CUnprovenPKObject_00c099f0, and 0x00C10100 / 0x00C100F0 as `CLockPair_00c10100::Lock / Unlock`, while their rows were `C::Act` and a free function `Activate`: they are CItemDispatcher::Lock and Unlock.
- 0x00C16CE0 was RunProcessor in its row and RunBankProcessor in the functions that call it; 0x00C174A0 was LoadBankFile in its row and LoadBankByFormat in 0x00C17640. One name each now, the callers'. The three unwind rows 0x01211E57, 0x01211E62 and 0x01211E6D still had the parent's older name LoadLookupTableBank; they follow the parent.
- 0x00C08940 was `CEventQueue_00c08940::Process`; the bank's DeleteMe and 0x00C08A00 called it by two more names. It is CSoundSystem::DeleteBank; 0x00C08A00, which the destructor 0x00C09380 called ProcessAll, is DeleteAllBanks.
- The holder of an open file, PKCAutoFile: its destructor 0x00C31D90 was `CChangingStateComponent::AddChildDynamically`, and GetChecked 0x00C31DB0 returned void* in its row and CAudioFile* for the callers.
- The constructor of the bank processor 0x00C2E0C0 had one spelling in its row and another in `libpk/CBankProcessor.h`.
- `engine/CString.h` declared 0x00C0DF20 as operator<<(const unsigned short*); its row is operator<<(const void*) and formats with "%p".
- 0x00C1D8C0, 0x00C1D950 and 0x00C1D820 were members of CScriptModuleTimer.

**One text for the load chain.** 0x00C16CE0, 0x00C16D90, 0x00C16F00, 0x00C17400, 0x00C174A0 and 0x00C17640 are functions of one retail source file. The rows had five different copies of it. All six have the same text now; each compiles to the retail bytes, 0x00C16F00 with its own flags (no /GS) as before.

**The samples.** The classes of tables 0x012B32A0 (CStreamedSample: the sample that stays in the file) and 0x012B33C0 (CBufferedSample: the one in memory that an event asked for) are complete in `libpk/CCustomDriver.h`, beside CSample and CMemorySample. Seven of their slots were `GetIntMember` / `ReturnZero` placeholders.

**Two slips in retail, kept.** When a bank file does not open, 0x00C174A0 appends the wide path with the operator for pointers: the message shows an address, not the name. 0x00C100F0, called when a load is done, turns the first list of the dispatcher into an array and then the same list into a tree again; its counterpart 0x00C10100 handles both lists. The rows say so.

**Not in this kit.** The list of banks in the sound system (table 0x012B1C98 and the two tables below it): the class CSoundSystemList stands in `libpk/CSoundSystemOwner.h` now, its rows follow in their own kit. 0x00C17740 (GetChecked of the owner of the bank data, held by account B). 0x00C1DF70, the waiting read that 0x00C1D950 calls, keeps its name.

**Headers of account B.** `engine/CString.h`: the one declaration above. All 173 rows outside this kit and in it that set the opt-in of that part of the header were compiled again: 173 of 173 equal to retail, and no object refers to the old spelling. `libpk/CSoundEventManager.h` gets a three-line opt-in (FABLE_RETAIL_CSOUNDEVENTMANAGER_RELEASE_BANK, the declaration of ReleaseBank 0x00C12140, which the file has already in its other view); nothing else in it changes but the class name in one declaration.

**Tests.** The 59 rows of the bank, its samples, the load chain and the file holder run their own code now; before, all tested a copy. MUTN wrong bodies were tried and none passes (logs/mutants.log).

**Tracker.** MOVES

## Landing
- Queue subject: `land: the sound bank with table 0x012B25A8 is one class, CStreamSoundBank, ROWN rows (NE3_BANK_CLASS_1)`
- Body: `It had ten names, among them CScriptHost; six functions called others under names that no row defines. No byte changes.`
