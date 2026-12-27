# C_PKTABLES_7: the mixer, the sound player and the stream instance of the audio library write whole class tables

Account C link-first kit, 134 rows. 80 are edited. 53 are unwind rows that include an edited file; only comment lines change in them: the first names the parent function by its present name, or a sentence says which object the code destroys. 0x00C09860 is not edited: it includes the file of 0x00C09110, which is.

## Why

Classes of the audio library (libpk) that build and play streams stood on small local classes at HEAD, most of them with names made up from an address, so their class tables had one slot, or no slot of the right name.

- **`CAudioParamBlock`** is libpk's implementation of `LHA::CMixer`. Its table 0x012B1E84 has nine slots.
- **`CSoundPlayer`** is libpk's implementation of `LHA::CMusicSystem`. Its table 0x012B2A74 has 13 slots, and so has the table of the interface, 0x012B2A40, which its destructor puts back.
- **`PKCBinaryDataWriterStream`** (0x012B1B40), the write stream over `LHA::CBinaryDataWriter`, has two slots, like its interface 0x012B1AA0.
- **`PKCOneShotQueue`**, the queue of one message, has a table of four slots for each of the five messages of a stream instance (0x012B5484, 0x012B5494, 0x012B54A4, 0x012B54B4, 0x012B54C4).
- **`CTestToneAudioStream`** (0x012BF014) has six slots.

## The class tables

Each table was read from Fable.exe, slot by slot; it ends before the first word that is no address of code, or before the next table that code stores. "At HEAD" is the number of slots that the landed rows write.

| Class | Table | Slots in Fable.exe | At HEAD | Now | Rows of the kit that write or store it |
|---|---|---|---|---|---|
| `CRequest_00c09110` | 0x012B1AA0 | 2 | not on the list | 2 | 0x00C08D20 0x00C09110 0x00C09860 0x00C09AD0 0x00C09AE0 |
| `PKCBinaryDataWriterStream` | 0x012B1B40 | 2 | 1 | 2 | 0x00C08D20 0x00C09AE0 |
| `CAudioParamBlock` | 0x012B1E84 | 9 | 1 | 9 | 0x00C0A9A0 0x00C0B200 |
| `LHA::CMusicSystem` | 0x012B2A40 | 13 | 1 | 13 | 0x00C16050 0x00C16130 0x00C162C0 |
| `CSoundPlayer` | 0x012B2A74 | 13 | 1 | 13 | 0x00C16050 0x00C16130 0x00C162C0 |
| `PKCOneShotQueue<CInstanceFinalMessage>` | 0x012B5484 | 4 | 1 | 4 | 0x00C39D30 |
| `PKCOneShotQueue<CInstanceFormatMessage>` | 0x012B5494 | 4 | 1 | 4 | 0x00C39F10 |
| `PKCOneShotQueue<CInstanceFrameMessage>` | 0x012B54A4 | 4 | 1 | 4 | 0x00C3A110 |
| `PKCOneShotQueue<SInstanceStartMessage>` | 0x012B54B4 | 4 | 1 | 4 | 0x00C3A310 |
| `PKCOneShotQueue<CInstanceStopMessage>` | 0x012B54C4 | 4 | 1 | 4 | 0x00C3A520 |
| `CTestToneAudioStream` | 0x012BF014 | 6 | 1 | 6 | 0x00C73EF0 0x00C73F80 |

The deleting destructor's slot holds a `??_E` name in our objects and the deleting destructor in Fable.exe: VC7.1 writes the table that way and the linker takes the `??_G` function for it.

Slots:

- `CRequest_00c09110` 0x012B1AA0: 0 0x00BFEA08, 1 0x00C09860
- `PKCBinaryDataWriterStream` 0x012B1B40: 0 0x00C088B0, 1 0x00C09AE0
- `CAudioParamBlock` 0x012B1E84: 0 0x00C0B380, 1 0x00C0AF90, 2 0x00C0B060, 3 0x00C0AA10, 4 0x00C0AA40, 5 0x00C0AB60, 6 0x00C0AAD0, 7 0x00C0AC00, 8 0x00C0AC30
- `LHA::CMusicSystem` 0x012B2A40: 0 0x00C15A50, 1 0x00BFEA08, 2 0x00BFEA08, 3 0x00BFEA08, 4 0x00BFEA08, 5 0x00BFEA08, 6 0x00BFEA08, 7 0x00BFEA08, 8 0x00BFEA08, 9 0x00BFEA08, 10 0x00BFEA08, 11 0x00BFEA08, 12 0x00BFEA08
- `CSoundPlayer` 0x012B2A74: 0 0x00C162C0, 1 0x00C161A0, 2 0x00C15CD0, 3 0x00C15E30, 4 0x00C15EA0, 5 0x00C15F10, 6 0x00C15D50, 7 0x00C15F30, 8 0x00C15F60, 9 0x00C15F90, 10 0x00C15FC0, 11 0x00C15FF0, 12 0x00C16020
- `PKCOneShotQueue<CInstanceFinalMessage>` 0x012B5484: 0 0x00C39D50, 1 0x00C39E20, 2 0x00C39EF0, 3 0x00C39F00
- `PKCOneShotQueue<CInstanceFormatMessage>` 0x012B5494: 0 0x00C39F30, 1 0x00C3A010, 2 0x00C3A0F0, 3 0x00C3A100
- `PKCOneShotQueue<CInstanceFrameMessage>` 0x012B54A4: 0 0x00C3A130, 1 0x00C3A210, 2 0x00C3A2F0, 3 0x00C3A300
- `PKCOneShotQueue<SInstanceStartMessage>` 0x012B54B4: 0 0x00C3A330, 1 0x00C3A420, 2 0x00C3A500, 3 0x00C3A510
- `PKCOneShotQueue<CInstanceStopMessage>` 0x012B54C4: 0 0x00C3A540, 1 0x00C3A610, 2 0x00C3A6E0, 3 0x00C3A6F0
- `CTestToneAudioStream` 0x012BF014: 0 0x00C73F80, 1 0x00C73EB0, 2 0x00C73EC0, 3 0x00C73F10, 4 0x00C73ED0, 5 0x00C73EE0

**Rows outside the kit that hold one of these tables and are still wrong:**

None.

No landed row outside the kit holds one of these tables with a wrong slot.

## What changes in the code

- **The mixer.** The eight functions of 0x012B1E84 that had other names take name, order and prototype from the class record of `LHA::CMixer` in both PDBs; the ninth, `SetPitchSendFader`, was at HEAD a function of a game class.
- **Two functions of the event manager.** `SetPitchSendFader`, `SetGainSendFader` and `Update` 0x00C0AF20 of the mixer call 0x00C111C0 and 0x00C11180, which only set one bit of the word at +0x7C8 of the event manager; both stood on a class with an address in its name. They are members of `CSoundEventManager` now, `MarkPitchChanged` (bit 0) and `MarkGainChanged` (bit 1). The names are descriptive. What the bits mean is read in Fable.exe: `CSoundEventManager::Update` 0x00C12880 loads the word at 0x00C128D5 and passes it to `CSoundEvent::Update` 0x00C21A50; there 0x00C21A94 tests mask 2 and sends the gain (0x00C34440) to the player, and 0x00C21AAF tests mask 1 and sends the pitch (0x00C34410).
- **The sound player.** Constructor 0x00C16050, destructor 0x00C16130, `Play` 0x00C161A0 and `Stop` 0x00C15CD0 stand on the class of the new header libpk/CSoundPlayer.h. The names of the slots are those of `LHA::CMusicSystem`. The helpers `GetGain`, `UpdateGain` and `UpdatePitch` had names of game classes at HEAD. The deleting destructor 0x00C162C0 is a thin row of the destructor's file.
- **The two streams of the player.** The player owns a `CInstanceManager` (the name stands in libpk's trace text), and that holds two `CInstance`. Constructor and destructor of both classes (0x00C2D2F0, 0x00C2D3B0, 0x00C39130, 0x00C38B20) use the new headers libpk/CInstanceManager.h and libpk/CInstance.h. The state machine `CInstance::Update` 0x00C38D60 takes the same class in place of a local one. It writes no class table; it is here because it and the destructor both call 0x00C48560, and an address must not get two names.
- **The five channels of a stream instance.** Each channel is a queue of one message with a mailbox. The constructors of the queues, their four virtual functions and the constructors of the mailboxes and channels stand on two shared templates and classes, so that the five tables have all four slots.
- **The frame that a stream instance holds** is a `CCodaFrame` of the landed header libpk/CCodaFrameStreamer.h; the destructor of the instance no longer casts itself to a local class.
- **Two slots of `CCoda3DSource`** (table 0x012B5AB0) get their names, those that the sister class `CCoda2DSource` has: slot 1 `Is3D` 0x00C3D990 and slot 5 `GetEffectiveGain` 0x00C412D0. The row that writes the table, 0x00C3DB80, is not in this kit (see open work).
- **The test tone.** The stream that plays a tone of 440 Hz takes the six slots of the interface `IAudioStream`.

## Two ordinary destructors that become pick-any

HOME_CHANGE.tsv has a line for each; both stand on the MAY list of home_change.py.

- **0x00C09AD0, `~PKCBinaryDataWriterStream`**, is compiler-generated: the class declares no destructor, and VC7.1 makes one because the interface has a virtual one (7 bytes; it puts the class table 0x012B1AA0 of the interface back). It stands behind the members of the class template `PKCAutoDelete` (0x00C09920, 0x00C099F0) and directly before its own deleting destructor 0x00C09AE0, and 0x00C09110 has it expanded at 0x00C09173.
- **0x00C162A0, `~SThemeRequest`**, is compiler-generated: the class has no destructor of its own, and VC7.1 makes one that adjusts to the file name at +0x04 and jumps to its destructor 0x00C167C0 (8 bytes). It is expanded in `CSoundPlayer::Play` 0x00C161A0 at 0x00C1624B and in `~CInstanceManager` 0x00C2D3B0 at 0x00C2D3E7. Only the unwind rows 0x01211CA9, 0x01213AD9 and 0x01213B0A call 0x00C162A0 itself. The two functions stand about 94 KB apart and belong to two classes; that they come from two source files is inferred from this, not proven. At HEAD the row had the made-up name `_Cons_val_fwd@AllocOuter`.

## Names

The names of the slots of `LHA::CMixer` and `LHA::CMusicSystem` are those of the class records in FableWin.pdb and Ego_r.pdb. libpk itself has no PDB record and no RTTI, so the names of its own classes are descriptive; rebuild/oracles/descriptive_names.tsv has a line for each function. No address has two names, and no name stands on two addresses.

`CCoda3DSource::Is3D` is a name of the GameCODA library (CODAApi.lib, symbol only). `CCoda3DSource::GetEffectiveGain` rests on the sister function of `CCoda2DSource`, 0x00C445B0, in the same slot of its table.

Renamed functions of the kit:

- 0x00C088B0 `PKCBinaryDataWriterStream::Write` (at HEAD `?Invoke@CVtable_012b1b40@@UAEXXZ`)
- 0x00C08D20 `PKCBinaryDataWriterStream::PKCBinaryDataWriterStream` (at HEAD `??0CVtable_012b1b40@@QAE@PAX@Z`)
- 0x00C09AD0 `PKCBinaryDataWriterStream::~PKCBinaryDataWriterStream` (at HEAD `??1T@@QAE@XZ`)
- 0x00C09AE0 `PKCBinaryDataWriterStream::`scalar_deleting_destructor'` (at HEAD `?ScalarDeletingDestructor_00c09ae0@T@@QAEPAXI@Z`)
- 0x00C0AA10 `CAudioParamBlock::GetGainSendFaderCount` (at HEAD `?GetElementCount@CAudioObject_00c0aa10@@QAEJXZ`)
- 0x00C0AA40 `CAudioParamBlock::SetGainSendFaderName` (at HEAD `?SetName@CNameTable_00c0aa40@@QAEXKPBD@Z`)
- 0x00C0AAD0 `CAudioParamBlock::GetPitchSendFader` (at HEAD `?GetElement@CCombatAbilityDef_00c0aad0@@QAEMK@Z`)
- 0x00C0AB60 `CAudioParamBlock::SetPitchSendFader` (at HEAD `?SetElement@CCombatAbilityDef_00c0ab60@@QAEXKM@Z`)
- 0x00C0AC00 `CAudioParamBlock::GetPitchSendFaderCount` (at HEAD `?GetSecondTableCount@CAudioObject_00c0ac00@@QAEJXZ`)
- 0x00C0AC30 `CAudioParamBlock::SetPitchSendFaderName` (at HEAD `?SetName@CNameTable_00c0ac30@@QAEXKPBD@Z`)
- 0x00C0AF90 `CAudioParamBlock::GetGainSendFader` (at HEAD `?GetGainTarget@CAudioParamBlock@@UAEMK@Z`)
- 0x00C0B060 `CAudioParamBlock::GetInstantaneousGainSendFader` (at HEAD `?GetGainValue@CAudioParamBlock@@UAEMK@Z`)
- 0x00C0B380 `CAudioParamBlock::SetGainSendFader` (at HEAD `?SetSlot@CAudioParamBlock@@QAEXKPAX0@Z`)
- 0x00C11180 `CSoundEventManager::MarkGainChanged` (at HEAD `?SetFlagBit1@CLockedFlagOwner_00c11180@@QAEXXZ`)
- 0x00C111C0 `CSoundEventManager::MarkPitchChanged` (at HEAD `?SetFlagBit0@CLockedFlagOwner_00c111c0@@QAEXXZ`)
- 0x00C15A70 `CSoundPlayer::GetGain` (at HEAD `?ApplyScaledOwnerValue@CUnattributed_00c15a70@@QAEXXZ`)
- 0x00C15B90 `CSoundPlayer::UpdateGain` (at HEAD `?Update@CTCGraphicAppearanceSprite_00c15b90@@QAEXXZ`)
- 0x00C15C00 `CSoundPlayer::UpdatePitch` (at HEAD `?Update@CTCGraphicAppearanceSprite_00c15c00@@QAEXXZ`)
- 0x00C16050 `CSoundPlayer::CSoundPlayer` (at HEAD `??0C3DMeshObject_00c16050@@QAE@PAUCMeshOwner_00c16050@@PBUCMeshDesc_00c16050@@PAX@Z`)
- 0x00C16130 `CSoundPlayer::~CSoundPlayer` (at HEAD `??1CAInputProcess_00c16130@@QAE@XZ`)
- 0x00C161A0 `CSoundPlayer::Play` (at HEAD `?LoadVolumeData@CMesh_00c161a0@@QAEXPBUCBuffer_00c161a0@@PBUCVolumeSource_00c161a0@@@Z`)
- 0x00C16280 `CInstanceManager::`scalar_deleting_destructor'` (at HEAD `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z`)
- 0x00C162A0 `SThemeRequest::~SThemeRequest` (at HEAD `?_Cons_val_fwd@AllocOuter@@QAEXPAUPair@@0@Z`)
- 0x00C162C0 `CSoundPlayer::`scalar_deleting_destructor'` (at HEAD `?ScalarDeletingDestructor_00c162c0@T@@QAEPAXI@Z`)
- 0x00C167C0 `PKCWideString::~PKCWideString` (at HEAD `?ReleaseAndFreeBuffer_00c167c0@@YIXPAUCActiveFile@@@Z`)
- 0x00C2D1A0 `SThemeRequest::SThemeRequest` (at HEAD `??0SPKVoiceSettings@@QAE@XZ`)
- 0x00C2D1E0 `CInstanceManager::SetScale` (at HEAD `?SetBanksUpdateStatus@CFontBankStateBlock@@QAEXJ@Z`)
- 0x00C2D2F0 `CInstanceManager::CInstanceManager` (at HEAD `??0C3DMeshVolume_00c2d2f0@@QAE@PAXPBUC3DVector_00c2d2f0@@0000@Z`)
- 0x00C2D3B0 `CInstanceManager::~CInstanceManager` (at HEAD `??1CArtResourceSet_00c2d3b0@@QAE@XZ`)
- 0x00C38A40 `CInstance::Query` (at HEAD `?ReceiveStatus@CStreamPlayer_00c38a40@@QAE_NPA_NPAUCStreamRange_00c38a40@@@Z`)
- 0x00C38AC0 `CInstance::Current` (at HEAD `?ReceiveMessage@CMessageReceiver_00c38ac0@@QAEJXZ`)
- 0x00C38AF0 `CInstance::Stop` (at HEAD `?CComponent_GetCurrentState@@YIPAUCUIState@@PAUCComponent@@@Z`)
- 0x00C38B10 `CInstance::Final` (at HEAD `?Final@CActivationReceptor_00c38b20@@QAEXXZ`)
- 0x00C38B20 `CInstance::~CInstance` (at HEAD `??1CActivationReceptor_00c38b20@@QAE@XZ`)
- 0x00C39130 `CInstance::CInstance` (at HEAD `??0CActivationReceptor_00c38b20@@QAE@XZ`)
- 0x00C39290 `CInstanceFinalMailbox::CInstanceFinalMailbox` (at HEAD `??0CScriptEntry_00c39290@@QAE@PAX0@Z`)
- 0x00C39450 `CInstanceFormatMailbox::CInstanceFormatMailbox` (at HEAD `??0CScriptEntry_00c39450@@QAE@PAX0@Z`)
- 0x00C39610 `CInstanceFrameMailbox::CInstanceFrameMailbox` (at HEAD `??0CScriptEntry_00c39610@@QAE@PAX0@Z`)
- 0x00C397D0 `CInstanceStartMailbox::CInstanceStartMailbox` (at HEAD `??0CScriptEntry_00c397d0@@QAE@PAX0@Z`)
- 0x00C39990 `CInstanceStopMailbox::CInstanceStopMailbox` (at HEAD `??0CScriptEntry_00c39990@@QAE@PAX0@Z`)
- 0x00C39D30 `PKCOneShotQueue<CInstanceFinalMessage>::PKCOneShotQueue` (at HEAD `??0CUnprovenBase_00c39d30@@QAE@XZ`)
- 0x00C39EF0 `PKCOneShotQueue<CInstanceFinalMessage>::HasValue` (at HEAD `?IsMemberNotNull_00c39ef0@T@@QAE_NXZ`)
- 0x00C39F00 `PKCOneShotQueue<CInstanceFinalMessage>::Count` (at HEAD `?GetIntMember_00c39f00@T@@QAEHXZ`)
- 0x00C39F10 `PKCOneShotQueue<CInstanceFormatMessage>::PKCOneShotQueue` (at HEAD `??0CSlotTable_00c39f10@@QAE@XZ`)
- 0x00C3A0F0 `PKCOneShotQueue<CInstanceFormatMessage>::HasValue` (at HEAD `?IsMemberNotNull_00c3a0f0@T@@QAE_NXZ`)
- 0x00C3A100 `PKCOneShotQueue<CInstanceFormatMessage>::Count` (at HEAD `?GetIntMember_00c3a100@T@@QAEHXZ`)
- 0x00C3A110 `PKCOneShotQueue<CInstanceFrameMessage>::PKCOneShotQueue` (at HEAD `??0CSlotTable_00c3a110@@QAE@XZ`)
- 0x00C3A2F0 `PKCOneShotQueue<CInstanceFrameMessage>::HasValue` (at HEAD `?IsMemberNotNull_00c3a2f0@T@@QAE_NXZ`)
- 0x00C3A300 `PKCOneShotQueue<CInstanceFrameMessage>::Count` (at HEAD `?GetIntMember_00c3a300@T@@QAEHXZ`)
- 0x00C3A310 `PKCOneShotQueue<SInstanceStartMessage>::PKCOneShotQueue` (at HEAD `??0CSlotTable_00c3a310@@QAE@XZ`)
- 0x00C3A330 `PKCOneShotQueue<SInstanceStartMessage>::Take` (at HEAD `?Pop@?$PKCOneShotQueue@USInstanceStartMessage@@@@UAEPAUSInstanceStartMessage@@PAU2@@Z`)
- 0x00C3A420 `PKCOneShotQueue<SInstanceStartMessage>::Put` (at HEAD `?Push@?$PKCOneShotQueue@USInstanceStartMessage@@@@UAEXPBUSInstanceStartMessage@@@Z`)
- 0x00C3A500 `PKCOneShotQueue<SInstanceStartMessage>::HasValue` (at HEAD `?IsMemberNotNull_00c3a500@T@@QAE_NXZ`)
- 0x00C3A510 `PKCOneShotQueue<SInstanceStartMessage>::Count` (at HEAD `?GetIntMember_00c3a510@T@@QAEHXZ`)
- 0x00C3A520 `PKCOneShotQueue<CInstanceStopMessage>::PKCOneShotQueue` (at HEAD `??0CUnprovenBase_00c3a520@@QAE@XZ`)
- 0x00C3A6E0 `PKCOneShotQueue<CInstanceStopMessage>::HasValue` (at HEAD `?IsMemberNotNull_00c3a6e0@T@@QAE_NXZ`)
- 0x00C3A6F0 `PKCOneShotQueue<CInstanceStopMessage>::Count` (at HEAD `?GetIntMember_00c3a6f0@T@@QAEHXZ`)
- 0x00C3A7A0 `CInterpolatedFloat::~CInterpolatedFloat` (at HEAD `?M@C00c3a7a0@@QAEXXZ`)
- 0x00C3D990 `CCoda3DSource::Is3D` (at HEAD `?ReturnTrue_00c3d990@T@@QAE_NXZ`)
- 0x00C412D0 `CCoda3DSource::GetEffectiveGain` (at HEAD `?GetEffectiveGain@CLibpkObject1D8@@UAEMXZ`)
- 0x00C48290 `CASyncDecoder::~CASyncDecoder` (at HEAD `??1CAInputProcess_00c48290@@QAE@XZ`)
- 0x00C73EB0 `CTestToneAudioStream::GetLength` (at HEAD `?GetLength@CVtable_012bf014@@UAEJXZ`)
- 0x00C73EC0 `CTestToneAudioStream::Seek` (at HEAD `?Seek@CVtable_012bf014@@UAEJK_N@Z`)
- 0x00C73ED0 `CTestToneAudioStream::GetRate` (at HEAD `?GetIntMember_00c73ed0@T@@QAEHXZ`)
- 0x00C73EE0 `CTestToneAudioStream::GetState` (at HEAD `?GetIntMember_00c73ee0@T@@QAEHXZ`)
- 0x00C73EF0 `CTestToneAudioStream::CTestToneAudioStream` (at HEAD `??0CVtable_012bf014@@QAE@J@Z`)
- 0x00C73F10 `CTestToneAudioStream::Read` (at HEAD `?Read@CVtable_012bf014@@UAEJPAUSAudioBuffer@@K@Z`)
- 0x00C73F80 `CTestToneAudioStream::`scalar_deleting_destructor'` (at HEAD `?ScalarDeletingDestructor_00c73f80@T@@QAEPAXI@Z`)

## Headers

New: libpk/CInstance.h (the instance, its five channels, `CASyncDecoder` and `CInterpolatedFloat`), libpk/CInstanceManager.h (with `SThemeRequest`), libpk/CSoundPlayer.h, libpk/PKCBinaryDataWriterStream.h (the write stream and its interface), libpk/PKCOneShotQueue.h and libpk/PKCWideString.h.

Changed, by switches that are off by default: libpk/CAudioParamBlock.h gets FABLE_RETAIL_AUDIOPARAMBLOCK_TABLE, libpk/CSoundSystemOwner.h FABLE_RETAIL_CSOUNDPLAYER_CLASS and FABLE_RETAIL_PKCBINARYDATAWRITERSTREAM, libpk/CInstanceMailboxes.h FABLE_RETAIL_CINSTANCEMAILBOX_CTOR, libpk/IAudioStream.h FABLE_RETAIL_LIBPK_TESTTONE_MEMBERS, libpk/PKCAutoDeleteArray.h FABLE_RETAIL_PKCAUTODELETEARRAY_CTOR_DECL, libpk/CSoundEventManager.h FABLE_RETAIL_CSOUNDEVENTMANAGER_CHANGE_BITS, engine/CCoda3DSource.h FABLE_RETAIL_CCODA3DSOURCE_EFFECTIVEGAIN and engine/CString.h FABLE_RETAIL_CSTRING_DEFAULT_CTOR_DECL.

No row outside the kit changes through a header. libpk/CSoundSystemOwner.h has at HEAD a stand-in of the write stream, two classes with an address in their name (`CRequest_00c09110`, `CVtable_012b1b40`). They stay there for the rows that do not set FABLE_RETAIL_PKCBINARYDATAWRITERSTREAM; only 0x00C09110 and its test set it, and with it the header includes libpk/PKCBinaryDataWriterStream.h in their place. Taking the old pair out of the header is open work for a clean-up after the tables.

`CSoundPlayer` stands as a whole class in libpk/CSoundPlayer.h. libpk/CSoundSystemOwner.h takes it from there under FABLE_RETAIL_CSOUNDPLAYER_CLASS and keeps its short form for the other rows. The third form, in libpk/CSoundSystem.h, is the caller's side of the class at HEAD, with three of its slots; it does not change. The rows of this kit that include that header set FABLE_RETAIL_SOUND_SYSTEM_OWNER_PASS33, and with it the header takes libpk/CSoundSystemOwner.h instead.

The kit uses headers of C_PKLISTS_1, C_PKTABLES_2, C_PKLISTS_2, C_PKTABLES_3, C_BANKREC_1, C_PKTABLES_5, C_SOUNDMGR_1 and C_PKTABLES_4, which have landed.

Headers that another kit of account C changes too, with the order: libpk/PKCAutoDeleteArray.h (after C_BANKREC_1), libpk/CSoundEventManager.h (after C_PKTABLES_4; before C_BANK_CLASS_1), libpk/CSoundSystemOwner.h (before C_EVENT_LISTS_1, C_ATMOS_1, C_BANK_CLASS_1), engine/CString.h (before C_BANK_CLASS_1), libpk/PKCBinaryDataWriterStream.h (before C_BANK_CLASS_1).

**The table of the interface.** The object of 0x00C0B200, and with it those of its unwind rows 0x01210EB9, 0x01210ED1, 0x01210EE9 and 0x01210EF1, also hold the table of `LHA::CMixer`, the base class: 0x012B1E60, nine pure slots, stored at 0x00C0A992 by its constructor 0x00C0A990, which has no row. No row bound it at HEAD. TABLE_CHANGES.tsv binds `??_7CMixer@LHA@@6B@` to it, and VT_ACCEPT.tsv has the record for the five rows: no landed row binds the address, there is no type descriptor, and every slot was read and is equal.

The new headers stood in a local commit for the build only (`add` lines in FILES.tsv).

## Compiler flags

4 rows get new flags in the catalog (CATALOG_EDITS.tsv):

- from `none` to `/O2 /Oy /W3 /EHsc`: 0x00C08D20, 0x00C09AD0, 0x00C09AE0, 0x00C162C0

Four rows get the flags /O2 /Oy /W3 /EHsc of the file they stand in. 0x00C08D20, 0x00C09AD0 and 0x00C09AE0 stand in the file of `CSoundSystem::ExtractMetaData` 0x00C09110, which builds the write stream on its stack and destroys it in its unwind code. 0x00C162C0 stands in the file of the destructor 0x00C16130. None of the four has an EH frame of its own.

The own function of each of these rows is byte-equal to Fable.exe with the flags, and no other function of the files changes. The flags stood in a local commit for the build only; the pre-check and the gate read them from CATALOG_EDITS.tsv.

## Callers

OPEN_CALLERS.tsv names the landed callers outside the kit that bind another name for a function of this kit, and the functions that a row of this kit calls by a stand-in name. These names stood there at HEAD, with one exception: 0x00C38D60 called the count 0x00C39AF0 of the stop mailbox `HasMessage` of a local class and calls it `GetCount` now (see open work).

## Thin rows

These rows include the file that emits their function, and have no code of their own:

- 0x00C09AE0 of 0x00C08D20
- 0x00C09860, 0x00C09AD0 of 0x00C09110
- 0x00C162C0 of 0x00C16130
- 0x00C3A700, 0x00C3A720, 0x00C3A740, 0x00C3A760, 0x00C3A780 of 0x00C39130
- 0x00C73F80 of 0x00C73EF0

## Proof

- **Bytes.** Every row's own function was compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length. All are equal, and every call and data reference with a known name goes to the address it has in Fable.exe.
- **Tables.** 27 objects of the kit hold class tables. Every slot and every length agrees with Fable.exe (vtgate2.py, vtown.py), and slot 0 of each table was read apart (slot0.py). Each table that leaves a row has its line in VT_GONE.tsv.
- **Copies that the rows use.** usedcopies.py: 0 used copies and 0 unused copies differ from their home.
- **Copies outside the kit (step 6b).** 0 clashes, 0 copies that differ.
- **Selection change (step 7d).** 21 homes, 0x00C09AD0, 0x00C09AE0, 0x00C16280, 0x00C162A0, 0x00C162C0, 0x00C39D30, 0x00C39EF0, 0x00C39F00, 0x00C39F10, 0x00C3A0F0, 0x00C3A100, 0x00C3A110, 0x00C3A2F0, 0x00C3A300, 0x00C3A310, 0x00C3A500, 0x00C3A510, 0x00C3A520, 0x00C3A6E0, 0x00C3A6F0, 0x00C73F80, go from strong to pick-any. 4 of them are deleting destructors (0x00C09AE0 0x00C16280 0x00C162C0 0x00C73F80), which VC7.1 always makes pick-any. 15 are members of class templates (0x00C39D30 0x00C39EF0 0x00C39F00 0x00C39F10 0x00C3A0F0 0x00C3A100 0x00C3A110 0x00C3A2F0 0x00C3A300 0x00C3A310 0x00C3A500 0x00C3A510 0x00C3A520 0x00C3A6E0 0x00C3A6F0): the language rule makes them pick-any. 2 stand in HOME_CHANGE.tsv and on the MAY list of home_change.py (0x00C09AD0 0x00C162A0). No other home changes.
- **Step 7b (owner link).** No unresolved name and no double definition is gained.
- **Tests.** 134 rows have a test and pass it with the text of the kit (kit_tests.log). Of the 133 rows with a staged source, the tests of 131 are host models: they check the behaviour of a model and do not link the object of the row. The tests of 0x00C09110 and 0x00C167C0 link it. The bytes of every row are proved by the comparison with Fable.exe, not by its test.
- **Rows that include the headers or a changed source (--headers).** 2018 landed rows outside the kit include one of the 8 changed headers. In none of them does the text after the preprocessor change (hdreq.py, the comparison of gate step 4b).
- **Local models.** local_models.py: 133 sources, 1 new model with a line to look at, `CASyncDecoder` in 0x00C48290. It is the class that the row has at HEAD, under its right name; see open work.

**Names closed.** EXPECTED_MOVES.tsv has 122 addresses that got a name: 71 end as agree_descriptive, 40 end as agree_std, 10 end as agree_unverified, 1 end as standin.

**NONAME lines** (calls to a name without a home, in the objects of the rows): none.

**Signature check** (pdb_sig_check.py): 0 names with another signature in the PDBs.

**LEFT.tsv.** No line: all 134 rows proved.

**Open work.**

- The interface of the write stream (0x012B1AA0) keeps its name with an address here, `CRequest_00c09110`; it gets its one name, `PKSerialiseCWriter`, in the kit C_BANK_CLASS_1, together with 0x00C172F0, 0x00C17820 and 0x00C31990.
- 0x00C3DB80 creates a `CCoda3DSource` and writes the class table 0x012B5AB0 with four slots in place of nine. It is cured in C_ATMOS_1, not here, together with its unwind row 0x01215000, whose comment had to take the usual form before a kit could grade it. That comment is at HEAD now.
- 0x00C39AF0, the message count of the stop mailbox, still has the made-up name `CV_StatueMasterScript_00c39af0::Query` at its own row. 0x00C38D60 calls it `CInstanceStopMailbox::GetCount`, like the four sister functions; at HEAD the two names differed too. The home and its unwind row 0x01214A10 take the name in a later names kit.
- Three functions of `CASyncDecoder` keep at their own rows the names they have at HEAD: `RequestExit` 0x00C48430, `RequestRead` 0x00C483A0 and `RequestClose` 0x00C48560. The rows of this kit that call them use the names given here.
- 0x00C09830, the deleting destructor of the mixer (nothing in Fable.exe refers to it), still calls 0x00C0A9A0 by a stand-in name, as at HEAD.
- `CASyncDecoder` has no header of its own yet. libpk/CInstance.h declares its size, its constructor, its destructor and the three functions that an instance calls, because it is a member of `CInstance`. 0x00C48290 (its destructor) takes only the name of the class here and keeps a class of its own, as at HEAD; the landed rows 0x00C47F10 and 0x00C48640 have one each too. These rows go together into a later names kit, which gives the class a shared header.

**Not checked.** The game was not run.

**Gate.** The full gate passed on FullDecomp-C a5f4f9f2a7; stage sha 9ee4df581d90526665823be5ae309a498d602c67.

## Landing

- Queue subject: land: the mixer, the sound player and the stream instance of the audio library write whole class tables, 134 rows
- Body: 134 rows, 80 of them edited. The mixer, the sound player, the stream instance with its five message queues, the write stream and the test tone of the audio library stand on shared classes, so VC7.1 writes all slots of their class tables. The slots of the mixer and of the sound player have the names of LHA::CMixer and LHA::CMusicSystem from both PDBs; the other names are descriptive, since the library has no PDB. 4 rows get the /EHsc flag of the file they stand in.
