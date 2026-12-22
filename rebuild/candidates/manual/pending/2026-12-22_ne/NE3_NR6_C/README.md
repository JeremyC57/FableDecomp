# NE3_NR6_C: the libpk rows of the NR6 list take class names

50 rows, 40 tracker moves: 1 generated_linkonly -> agree_descriptive, 3 split_unknown -> agree_descriptive, 26 standin -> agree_descriptive, 2 standin -> agree_std, 2 split_unknown -> agree_unverified, 2 standin -> split_unknown, 2 agree_unverified -> standin, 1 generated_linkonly -> standin, 1 split_unknown -> standin (39 descriptive lines, 0 placement lines).

**Problem.** The rows were stand-ins (`T`, `CVtable_<address>`) or catalog guesses, so a class table, its destructor and its deleting destructor had three class names.

**Names.** From the reviewed research list NR6 (link_first/agents/NR/NR6), checked again for each row.
- libpk has no PDB and no RTTI, so nearly every name here is descriptive; each row's header gives its basis.
- 0x00C2A260 is `PKCThread::ProcessNextRequest`: slot 1 of the class table 0x012B4148, where the two derived tables hold the landed PKCWorkerThread (0x00C26B20) and PKCStreamWorkerThread (0x00C26F80) overrides. Its generated line in descriptive_names.tsv is replaced.
- Class tables: 18 rows and the two funclets 0x0121477F and 0x01214787 of 0x00C38570 have a VT_ACCEPT line. Each was read slot by slot against retail (logs/vtnortti_<row>.txt) and every slot agrees.
- Six rows take their name but stay `split_unknown` until callers of other lanes follow (list below): 0x00C26AA0, 0x00C26F00, 0x00C393F0, 0x00C395B0, 0x00C39770, 0x00C39930.
- 0x00C1E080, 0x00C2A640, 0x00C2BC10 and 0x00C36140 settle because their last wrong caller is in the kit; the funclet rows 0x01215CB0 and 0x01215E70 follow their parents 0x00C4BAB0 and 0x00C4BC20.
- 0x00C38410, 0x00C38600 and 0x00C38400 are slots 0 to 2 of the table 0x012B53B0 that 0x00C38570 stores: DeleteMe, SetGain(float, float) and GetMixerConfiguration of the LHA::CChannel type record. They carried stand-in names. The class keeps the address of its destructor as a name (CConstraintRepeat_00c38470). 0x00C38410 calls 0x00C2C8F0 by its landed name, a stand-in with three other callers; a later kit names it.
- 0x00C17940 PKSerialiseLoad<CBankData> (account B's row, edited with B's agreement) keeps its local model of PKCAutoDelete; only the destructor changes: it did not clear the pointer, so the copy had 25 bytes where retail's 0x00C17910 has 35.
  The row is unchanged at 393 bytes; the copies of ~PKCAutoDelete, GetChecked and Release equal the homes. The shared libpk/PKCAutoDelete.h was tried and left out: with it the object gains a pick-any copy of `??0CString@@QAE@XZ`, which the home 0x00C08880 defines without pick-any.
- 0x00C19F60 and 0x00C383A0 emit their destructor from the class's inline body, as pick-any, because other units emit the same copy (0x00C1A230 and 0x00C1AC40; 0x00C38570).
- Callers of other lanes that still bind an old name, with the spelling they need:
  0x00C0ECE0 and 0x00C0EDF0 (LF2) `??1?$CPtrArray@PAUCSample@@@@QAE@XZ`; 0x00C26A80 `??1PKCWorkerThread@@UAE@XZ`; 0x00C26EE0 `??1PKCStreamWorkerThread@@UAE@XZ`; 0x00C38D60 `?GetCount@CInstance{Final,Format,Frame,Start}Mailbox@@QAEJXZ`;
  0x00C17400 (account B) `??1?$PKCAutoDelete@UCBankData@@@@QAE@XZ`; 0x00C28870 (account B) `??1?$vector@PAVCHeader@PKCHandleBasedMemoryPool@@V?$allocator@PAVCHeader@PKCHandleBasedMemoryPool@@@std@@@std@@QAE@XZ`; 0x00C38470 (GEN1) `??1CChannel@LHA@@UAE@XZ`.

**Funclets.** 18 more rows are EH unwind funclets whose source is nothing but the include of a row above. Eight of them carry the name of their parent and take its new name (SELF_MULTI_OK.tsv, one line per pair): 0x01214750, 0x0121479C, 0x01214890, 0x012148F0, 0x01214950, 0x012149B0, 0x01215CB0, 0x01215E70. The other ten keep their self and only use new names of functions that they call. Every one of the 18 keeps the grade RELOCATION_MATCH. Four funclets of the same parents are not in the kit: 0x01212660, 0x0121266B, 0x01215DB0, 0x01215DBB. Their self does not change, and pk_all grades a funclet that is not the first of its block against the wrong bytes; they compile the staged parents, so the census fill has to read them again after landing (`fill_changed.sh 01212660 0121266b 01215db0 01215dbb`).

**Edit.** **Headers.** Nine new headers under libpk/ hold classes that two or more files of this kit need, or a kit that follows: CConstraintRepeat_00c38470, CInstanceMailboxes, CMessageQueue, CPtrArray, DinkumwareVector, LHA_CChannel, PKCAutoDeleteArray, PKCThread (with the two worker threads) and PKCWideString_00c16820 (class not known, hence the address). Four shared headers change: libpk/CEventScript.h gets the opt-in FABLE_RETAIL_FLAG_OVERRIDE_DESTRUCTOR_DECLARED (used by 0x00C38570 only: ~CFlagOverride 0x00C147D0 is declared, not defined, as in the row's old text), libpk/CFader.h gets the opt-in FABLE_RETAIL_CRAMPEDPARAM_DEFAULT_CTOR (used by CConstraintRepeat_00c38470.h only), libpk/PKCFileManager.h gets the opt-in FABLE_RETAIL_PKCFILEMANAGER_INLINE_DTOR (used by 0x00C19F60 only), and libpk/CCustomDriver.h takes CPtrArray from its new header. Of the landed rows outside the kit that reach them, the preprocessed text changes for 13 (HDR_AS_HEAD.txt); those 13 are graded with the kit and compile as at HEAD. The 70 users of the headers that include a changed one compile to identical objects (logs/header_users.log).

**Tests.** Unchanged unless the kit replaces one; all pass against the new objects.

| address | verdict | name | evidence |
|---|---|---|---|
| 0x00C09770 | descriptive | `??1CSystem@LHA@@UAE@XZ` | Ego_r.pdb and FableWin.pdb type records of LHA::CSystem: 14 pure virtuals, then the destructor at slot 14; vftable store only. |
| 0x00C09780 | descriptive | `??_GCSystem@LHA@@UAEPAXI@Z` | slot 14 of the class table 0x012B1A64; the class is that of the destructor 0x00C09770. Compiler-generated: the copy of that unit. |
| 0x00C0E580 | descriptive | `??1CBank@LHA@@UAE@XZ` | Ego_r.pdb and FableWin.pdb type records of LHA::CBank: 6 pure virtuals, then the destructor at slot 6; vftable store only. |
| 0x00C0E590 | descriptive | `??_GCBank@LHA@@UAEPAXI@Z` | slot 6 of the class table 0x012B221C; the class is that of the destructor 0x00C0E580. Compiler-generated: the copy of that unit. |
| 0x00C0EF40 | descriptive | `??1?$CPtrArray@PAUCSample@@@@QAE@XZ` | descriptive (the sound library has no PDB): destructor of the member at +0x2C of the bank objects 0x00C0ECE0 / 0x00C0EDF0; its elements are CSample (0x00C0ECB1 calls CSample::IsUnreferenced on them), as in |
| 0x00C14460 | descriptive | `??1?$vector@PAUPKCStreamRequest@@V?$allocator@PAUPKCStreamRequest@@@std@@@std@@QAE@XZ` | standard library (Dinkumware) spelling: destructor of the member at +0x18 of the stream worker queue 0x00C14560 / 0x00C27070; its _Insert_n is the landed 0x00C14080. |
| 0x00C14490 | descriptive | `??1?$vector@PAUPKCRequest@@V?$allocator@PAUPKCRequest@@@std@@@std@@QAE@XZ` | standard library (Dinkumware) spelling: destructor of the member at +0x18 of the worker queue 0x00C14630 / 0x00C26C10; its _Insert_n is the landed 0x00C14270. |
| 0x00C14770 | descriptive | `??1CAtmosSystem@LHA@@UAE@XZ` | Ego_r.pdb and FableWin.pdb type records of LHA::CAtmosSystem: the virtual destructor is slot 17; vftable store only. |
| 0x00C14780 | descriptive | `??_GCAtmosSystem@LHA@@UAEPAXI@Z` | slot 17 of the class table 0x012B27E0; the class is that of the destructor 0x00C14770. Compiler-generated: the copy of that unit. |
| 0x00C14A50 | descriptive | `?DeleteAtmos@PKCDeferredBank@@QAEXPAVCAtmos@LHA@@@Z` | descriptive: the argument is deleted through slot 7, which is ~CAtmos in the LHA::CAtmos type record of both PDBs (slot 0 there is DeleteMe, the caller 0x00C2C750); PKCDeferredBank |
| 0x00C14F90 | caller | `??1PKCDeferredBank@@UAE@XZ` | calls 0x00C14A50 by name |
| 0x00C15A40 | descriptive | `??1CMusicSystem@LHA@@UAE@XZ` | Ego_r.pdb and FableWin.pdb type records of LHA::CMusicSystem: the virtual destructor is slot 0; vftable store only. |
| 0x00C15A50 | descriptive | `??_GCMusicSystem@LHA@@UAEPAXI@Z` | slot 0 of the class table 0x012B2A40; the class is that of the destructor 0x00C15A40. Compiler-generated: the copy of that unit. |
| 0x00C168B0 | caller | `??0CIntelligentPointer_00c168b0@@QAE@PAVCThing@@@Z` | calls 0x00C16820 by name |
| 0x00C16900 | caller | `??0CIntelligentPointer_00c16900@@QAE@ABU0@@Z` | calls 0x00C16800, 0x00C16820 by name |
| 0x00C169A0 | descriptive | `??1?$PKCAutoDeleteArray@G@@QAE@XZ` | descriptive: the class of libpk\PKCAutoDeleteArray.h, which the assertions of 0x00C169D0 and 0x00C16B10 on the same object name; base of the string 0x00C168B0 / 0x00C16900 (unsigned short). |
| 0x00C17910 | descriptive | `??1?$PKCAutoDelete@UCBankData@@@@QAE@XZ` | descriptive: the class of libpk\PKCAutoDelete.h (libpk/PKCAutoDelete.h); its other CBankData members are 0x00C17740 and 0x00C17850. The object is destroyed by ~CBankData 0x00C2EF30. |
| 0x00C17940 | caller | `??$PKSerialiseLoad@UCBankData@@@@YIPAUCBankData@@PAUIRemoteSource@@@Z` | its copy of 0x00C17910 becomes the retail body; uses 0x0143BB2C by its name `g_pfnAssertHook` |
| 0x00C19F60 | descriptive | `??1PKCFileManager@@UAE@XZ` | libpk/PKCFileManager.h: the base of PKCDefaultFileManager (retail file name .\PKCDefaultFileManager.cpp); class table 0x012B2FB8 = Open (pure), deleting destructor 0x00C19F70. |
| 0x00C19F70 | descriptive | `??_GPKCFileManager@@UAEPAXI@Z` | slot 1 of the class table 0x012B2FB8; the class is that of the destructor 0x00C19F60. Compiler-generated: the copy of that unit. |
| 0x00C1E0F0 | descriptive | `??_GCMemorySample@@UAEPAXI@Z` | slot 0 of the class table 0x012B33A4; the class is that of the destructor 0x00C1E080. Compiler-generated: the copy of that unit. |
| 0x00C1E600 | descriptive | `??1?$CPtrArray@PAUCBlendEntry@@@@QAE@XZ` | descriptive (the sound library has no PDB): destructor of the two pointer arrays (+0x08, +0x14) of the driver group 0x00C1E6D0 / 0x00C1E850; the landed CPtrArray<CBlendEntry*>::Add 0x00C1E8D0 works on them. |
| 0x00C1E6D0 | caller | `??0CSeaQuadElement@@QAE@PAUCSeaQuadOwner_00c1e6d0@@PAX@Z` | its clean-up code calls 0x00C1E600 `??1?$CPtrArray@PAUCBlendEntry@@@@QAE@XZ` by name |
| 0x00C1E850 | caller | `??1CEngineScreenEffectOutlineGlow_00c1e850@@QAE@XZ` | its two members are CPtrArray<CBlendEntry*>; the copy of the destructor it emits is 0x00C1E600 under the same name |
| 0x00C26AA0 | descriptive | `??1PKCWorkerThread@@UAE@XZ` | descriptive: ProcessNextRequest 0x00C26B20 is landed as a member of PKCWorkerThread, the thread object that 0x00C26C10 builds with the class table 0x012B4010. |
| 0x00C26C10 | caller | `??0CPredicateChain_00c26c10@@QAE@PAX@Z` | its clean-up code calls the vector destructor 0x00C14490 by name |
| 0x00C26F00 | descriptive | `??1PKCStreamWorkerThread@@UAE@XZ` | descriptive: ProcessNextRequest 0x00C26F80 is landed as a member of PKCStreamWorkerThread, the thread object that 0x00C27070 builds with the class table 0x012B4024. |
| 0x00C27070 | caller | `??0CPredicateChain_00c27070@@QAE@PAX@Z` | its clean-up code calls the vector destructor 0x00C14460 by name |
| 0x00C29AF0 | descriptive | `??1?$vector@PAVCHeader@PKCHandleBasedMemoryPool@@V?$allocator@PAVCHeader@PKCHandleBasedMemoryPool@@@std@@@std@@QAE@XZ` | standard library (Dinkumware) spelling: destructor of the local vector of PKCHandleBasedMemoryPool::PartialDefragment 0x00C28870, its only caller; the class is nested in the pool, as both PDBs have it for CHandleBasedMemoryPool. |
| 0x00C2A260 | descriptive | `?ProcessNextRequest@PKCThread@@UAEJXZ` | descriptive (libpk has no PDB or RTTI): slot 1 of the PKCThread class table 0x012B4148; the tables of the two derived threads, 0x012B4010 and |
| 0x00C2A2D0 | descriptive | `??1PKCThread@@UAE@XZ` | descriptive: base of the two worker threads (their destructors 0x00C26AA0 and 0x00C26F00 jump here); landed units call this class PKCThread. Slot 0 of its table is 0x00C2A2E0. |
| 0x00C2A2E0 | descriptive | `??_GPKCThread@@UAEPAXI@Z` | slot 0 of the class table 0x012B4148; the class is that of the destructor 0x00C2A2D0. Compiler-generated: the copy of that unit. |
| 0x00C2C750 | caller | `?Register@CParticleProgram_00c2c750@@QAEXXZ` | calls 0x00C14A50 by name |
| 0x00C34D00 | descriptive | `??1?$CPtrArray@PAVCPlaybackEntry@@@@QAE@XZ` | descriptive (the sound library has no PDB): destructor of the row pointer array at +0x04 of CRowTable; its growth function 0x00C34D40 is the one the landed CPtrArray<CPlaybackEntry*>::Add 0x00C35050 calls. |
| 0x00C383A0 | descriptive | `??1CChannel@LHA@@UAE@XZ` | Ego_r.pdb and FableWin.pdb type records of LHA::CChannel: DeleteMe, SetGain(float, float), GetMixerConfiguration, ~CChannel in slot 3; class table 0x012B53A0 = three pure slots and |
| 0x00C383B0 | descriptive | `??_GCChannel@LHA@@UAEPAXI@Z` | slot 3 of the class table 0x012B53A0; the class is that of the destructor 0x00C383A0. Compiler-generated: the copy of that unit. |
| 0x00C38400 | descriptive | `?GetMixerConfiguration@CConstraintRepeat_00c38470@@UAEPAXXZ` | slot 2 of the class table 0x012B53B0; the slot is GetMixerConfiguration in the LHA::CChannel type records of Ego_r.pdb and FableWin.pdb; the class token is the address of its destructor. |
| 0x00C38410 | descriptive | `?DeleteMe@CConstraintRepeat_00c38470@@UAEXXZ` | slot 0 of the class table 0x012B53B0; the slot is DeleteMe in the LHA::CChannel type records of Ego_r.pdb and FableWin.pdb; the class token is the address of its destructor. |
| 0x00C38570 | caller | `??0CConstraintRepeat_00c38470@@QAE@PAUCProgram_00c38470@@PAXM@Z` | its base class is LHA::CChannel (0x00C383A0) instead of a local model |
| 0x00C38600 | descriptive | `?SetGain@CConstraintRepeat_00c38470@@UAEXMM@Z` | slot 1 of the class table 0x012B53B0; the slot is SetGain(float, float) in the LHA::CChannel type records of Ego_r.pdb and FableWin.pdb; the class token is the address of its destructor. |
| 0x00C393F0 | descriptive | `?GetCount@CInstanceFinalMailbox@@QAEJXZ` | descriptive: CInstance::Update 0x00C38D60 calls it on the final mailbox at +0x0C before it receives; the queue behind it returns its count from slot 2. |
| 0x00C395B0 | descriptive | `?GetCount@CInstanceFormatMailbox@@QAEJXZ` | descriptive: CInstance::Update 0x00C38D60 calls it on the format mailbox at +0x40 before it receives; the queue behind it returns its count from slot 2. |
| 0x00C39770 | descriptive | `?GetCount@CInstanceFrameMailbox@@QAEJXZ` | descriptive: CInstance::Update 0x00C38D60 calls it on the frame mailbox at +0x74 before it receives; the queue behind it returns its count from slot 2. |
| 0x00C39930 | descriptive | `?GetCount@CInstanceStartMailbox@@QAEJXZ` | descriptive: CInstance::Update 0x00C38D60 calls it on the start mailbox at +0xAC before it receives; the queue behind it returns its count from slot 2. |
| 0x00C4B270 | caller | `??1PKCBufferedReader@@QAE@XZ` | its members are the shared libpk/PKCMailbox.h and libpk/PKCStaticQueue.h classes; the local `PKCReadSignal` and `PKCReadRequestQueue` are gone, so it calls 0x00C4BB00 ~PKCStaticQueue<SReadRequest> by its name. That row stays split in the tracker until the census reads the unwind funclet 0x01215DB0 again, which compiles this same source |
| 0x00C4B300 | caller | `??0PKCBufferedReader@@QAE@PAXABUSStreamSegment@@@Z` | calls 0x00C4BC20 by name |
| 0x00C4BAB0 | descriptive | `??1PKCMailbox@@QAE@XZ` | libpk/PKCMailbox.h (retail header name in the assertions); the member at +0x48 of PKCBufferedReader, built by 0x00C4BC20. |
| 0x00C4BC20 | descriptive | `??0PKCMailbox@@QAE@PAXJ@Z` | libpk/PKCMailbox.h declares this constructor at this address; PKCBufferedReader 0x00C4B300 builds its member at +0x48 with it, and the destructor is 0x00C4BAB0. HEAD had the stand-in CScriptEntry_00c4bc20. |
| 0x00C73E60 | descriptive | `??1IAudioStream@@UAE@XZ` | libpk/IAudioStream.h: the base of COggVorbisStream 0x00C885C0; class table 0x012BEFFC = deleting destructor and five pure slots. |
| 0x00C73E70 | descriptive | `??_GIAudioStream@@UAEPAXI@Z` | slot 0 of the class table 0x012BEFFC; the class is that of the destructor 0x00C73E60. Compiler-generated: the copy of that unit. |

**Copies.** Every draft object was checked for pick-any copies that differ from their retail home, with the corrected check (pk.sh from 2026-12-22 02:40 UTC on, which names the row's own function): 50 rows, none new.

**Definers.** The new selves were compared with every landed object that defines one of them (gate step 6b's reading). After the edit of 0x00C17940 every used copy is identical to its home; 0x00C3AAC0 (not in the kit, unchanged) holds an unreferenced 19-byte copy of ~PKCMailbox 0x00C4BAB0 that is in HEAD already.

**Names still open at the link.** No row: every name a caller takes in this kit is defined by its row.

**Callers left behind.** lostcall.py (census of HEAD plus bindnow.py on the present texts) looked for callers outside the kit that still use a name a row of the kit drops: none.

## Landing
- Queue subject: `land: the libpk rows of the NR6 list take class names, 40 tracker moves (kit NE3_NR6_C)`
- Body: `libpk systems, banks, channels, threads, auto-delete arrays and pointer arrays; names descriptive (no PDB or RTTI).`
