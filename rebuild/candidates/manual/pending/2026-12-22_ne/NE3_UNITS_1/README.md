# NE3_UNITS_1: the sound system's last four slots and four more rows take their names

9 rows, 21 tracker moves: 5 standin -> agree_descriptive, 1 split_unknown -> standin, 5 split_unknown -> agree_descriptive, 10 standin -> agree_std (7 descriptive lines, 0 placement lines).

**Problem.** The class table 0x012B1E24 of libpk's sound system overrides LHA::CSystem, and ten of its slots are landed under the names of the PDB record. Slots 0, 1, 2 and 4 were still functions of invented classes (CTCInventoryExperience_, CInventorySetup_, CDiceHost_, CList_). Four more rows had such names while their landed callers or class tables already use the right one.

**Names.** Codex pass 32 and 33, checked again for each row by this lane.
- **CSoundSystem**, slots 0, 1, 2, 4: Process, ExtractMetaData, EnableAtmosSystem, EnableMusicSystem, in the order and with the types that FableWin.pdb and Ego_r.pdb give for LHA::CSystem. libpk/CSoundSystemOwner.h, landed, declares the class with all 15 slots; it is used as it is.
- **CSoundEventManager::PlayEvent** 0x00C12D50 is slot 15 of the class table 0x012B2748, the driver overload of LHA::CEngine::PlayEvent. The library has three functions of that name; the other two are landed as slot 14 (bank, 0x00C12E50) and slot 16 (LHA::CET, 0x00C133D0). This one takes a driver: it returns -1 without one and passes it to StartEvent.
- **CRenderManagerCore::WaitWhileResourceIsBusy** 0x00A0AA70 has an empty body in retail (`ret 8`). FableWin.pdb and Ego_r.pdb have the name with this signature. 0x00A68060 calls the same address as CRenderStatistics::RemoveTexture; the linker folds equal functions, so that call may be another empty function. It is not changed here.
- CScriptHost::CreateMemorySample and CAmbientEmitter::UpdateVolume: the names that the landed callers bind.
- The texts are the units of Codex pass 32 and 33, held back then for other rows; each name was checked again against the exe and the tables or callers above.
- 0x00C08B80 calls the constructor 0x00C14E40 and 0x00C08C50 the constructor 0x00C16050 under the names that the header declares; those two rows still have other names (the first is in GEN5's kit GEN_CTR_1, the second belongs to the music system's own class).

- Rows outside the kit that settle, because the kit respells their last wrong caller; their own names were right already: 0x00C1E050, 0x00C44D80, 0x00C45940, 0x01210A5A, 0x01210A62, 0x01210A77, 0x01210A7F, 0x01210B1C, 0x01210B24, 0x01210B5A, 0x01211007, 0x01211793, 0x01215345.
- Rows outside the kit whose callers now give the right name while their own is still wrong (`split_fixable`, for a later kit): 0x00C08D20.

**Edit.** No header changes. The rows drop their local models and take the landed libpk headers. The request that ExtractMetaData keeps on its frame has the base class table 0x012B1AA0. Its class had two landed names: CRequest_00c09110 (the header, 0x00C172F0, 0x00C17260) and CVtable_012b1aa0 (the deleting destructor 0x00C09860 alone). 0x00C09860 takes the first, from the file of 0x00C09110, so slot 1 of the table now agrees.

**Funclets of edited parents.** The ten EH unwind funclet rows among the settled addresses above only include the source of a row that this kit edits: 0x01210A5A and 0x01210A62 (0x00C08B80), 0x01210A77 and 0x01210A7F (0x00C08C50), 0x01210B1C and 0x01210B24 (0x00C09110), 0x01210B5A (0x00C09270), 0x01211007 (0x00C0E770), 0x01211793 (0x00C12D50), 0x01215345 (0x00C44DC0). They are in INCL.tsv and THIN.tsv: the own function equals HEAD's and the whole object equals the parent's new object.

**Class tables.** Read with the vtgate2.py / vtbetter.py of 8d2fcbe635 beforehand (vtb.py: the tree with this kit's class-table bindings): 6 objects define a class table; 6 are OK slot by slot. VT_ACCEPT.tsv has no line: the tables without type records are found by their landed bindings.

**Tests.** Seven of the nine tests are replaced. HEAD's versions carried a copy of the function inside the test, so they never ran the row's own source; the new ones (from the Codex units) compile the row's source in and stub the callees. Every check of HEAD's versions is kept:

| test | checks at HEAD | new checks |
|---|---|---|
| 00c08b80 | no map: nothing made; map: made once with host, options and limit; second call stores the map; lock balanced | the same through the class table, a second call with a null map, 4,096 rounds |
| 00c08c50 | made once with host, options and 44100; second call makes none; lock balanced | the same through the class table, 4,096 rounds |
| 00c09110 | file name, context and request value passed; result; lock balanced | the same, the loader, both results, the lock held during the call, 4,096 rounds |
| 00c09270 | the update runs only when the word at +0x74 is null; lock balanced | the same through the class table, the lock held during the update, 4,096 rounds |
| 00c0e770 | owner and three arguments in the right places | the same, the format copied, a failed allocation gives null, 8,192 rounds |
| 00c12d50 | no driver gives -1 without a start; the record built once and loaded; start arguments; the id, or -1 when nothing starts; lock balanced | the same, every field of the fresh record, the float passed bit for bit, 8,192 rounds |
| 00c44dc0 | visitor gets volume times level and is sent once | the same, the order of the two reads, 65,536 values |

The tests of 00a0aa70 and 00c09860 are unchanged. All pass against the new objects.

| address | verdict | name | evidence |
|---|---|---|---|
| 0x00A0AA70 | proven | `?WaitWhileResourceIsBusy@CRenderManagerCore@@QAEXPAUIDirect3DResource9@@M@Z` | CRenderManagerCore::WaitWhileResourceIsBusy in FableWin.pdb and Ego_r.pdb, with this signature; empty in retail; the landed caller 0x009FA450 spells it so |
| 0x00C08B80 | descriptive | `?EnableAtmosSystem@CSoundSystem@@UAEXABVCInitialiseAtmosOptions@LHA@@@Z` | slot 2 of the class table 0x012B1E24 of the sound system, which overrides LHA::CSystem; EnableAtmosSystem is member 2 of LHA::CSystem in FableWin.pdb and Ego_r.pdb, with this type; ten other slots of the table are landed under their record names |
| 0x00C08C50 | descriptive | `?EnableMusicSystem@CSoundSystem@@UAEXABVCInitialiseMusicOptions@LHA@@@Z` | slot 4 of the class table 0x012B1E24 of the sound system, which overrides LHA::CSystem; EnableMusicSystem is member 4 of LHA::CSystem in FableWin.pdb and Ego_r.pdb, with this type; ten other slots of the table are landed under their record names |
| 0x00C09110 | descriptive | `?ExtractMetaData@CSoundSystem@@UAE_NPBGAAVCBinaryDataWriter@LHA@@@Z` | slot 1 of the class table 0x012B1E24 of the sound system, which overrides LHA::CSystem; ExtractMetaData is member 1 of LHA::CSystem in FableWin.pdb and Ego_r.pdb, with this type; ten other slots of the table are landed under their record names |
| 0x00C09270 | descriptive | `?Process@CSoundSystem@@UAEXXZ` | slot 0 of the class table 0x012B1E24 of the sound system, which overrides LHA::CSystem; Process is member 0 of LHA::CSystem in FableWin.pdb and Ego_r.pdb, with this type; ten other slots of the table are landed under their record names |
| 0x00C09860 | proven | `??_GCRequest_00c09110@@UAEPAXI@Z` | slot 1 of the class table 0x012B1AA0; the landed libpk/CSoundSystemOwner.h, 0x00C172F0 and 0x00C17260 call the class CRequest_00c09110 |
| 0x00C0E770 | descriptive | `?CreateMemorySample@CScriptHost@@QAEPAUCSample@@ABUCAudioFormat@@PAXI@Z` | allocates a CMemorySample (landed constructor 0x00C1E050) of this script host from data, format and encoding; the landed caller 0x00C16310 spells it so |
| 0x00C12D50 | descriptive | `?PlayEvent@CSoundEventManager@@UAEHPAVCDriver@LHA@@MABVCEventPlayOptions@3@@Z` | slot 15 of the class table 0x012B2748 (word 0x012B2784): the driver overload of LHA::CEngine::PlayEvent, between the bank overload 0x00C12E50 and the CET overload 0x00C133D0, which are landed |
| 0x00C44DC0 | descriptive | `?UpdateVolume@CAmbientEmitter@@QAEXXZ` | sends the CAmbientVolumeVisitor with adjusted volume times cube level over the channels of the emitter; the landed caller 0x00C44E80 spells it so, and CAmbientTrigger::UpdateVolume 0x00C624C0 is the same step of the trigger |

**Copies.** Every draft object was checked for pick-any copies that differ from their retail home, with the corrected check (pk.sh from 2026-12-22 02:40 UTC on, which names the row's own function): 9 rows, none new.

**Callers left behind.** lostcall.py (census of HEAD plus bindnow.py on the present texts) looked for callers outside the kit that still use a name a row of the kit drops: none.

## Landing
- Queue subject: `land: the sound system's last four slots and four more rows take their names, 21 tracker moves (kit NE3_UNITS_1)`
- Body: `Four LHA::CSystem overrides of libpk's sound system, PlayEvent, CreateMemorySample, UpdateVolume and WaitWhileResourceIsBusy.`
