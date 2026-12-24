# C_CODASOURCE_1: the GameCODA sound sources get their SDK names and stand on the shared classes

Account C link-first kit: 12 rows, the unwind row that belongs to one of them, and six add-only opt-ins in five shared headers.

## What changes

| Row | Was | Is |
|---|---|---|
| 0x00C42DD0 | `CAudioObject::Open` | `CCodaSource::Create` |
| 0x00C43B30 | `CAudioObject::AttachConfiguredBackend` | `CCodaSource::AllocateVoice` (the helper with the voice records) |
| 0x00C44580 | `CAIStateGroup_Derived_00c44580` constructor | `CCoda2DSource::CCoda2DSource` |
| 0x00C448A0 | `CUnprovenCurveAudioObject_00C3D8B0::AttachBackend` | `CCoda2DSource::AllocateVoice` |
| 0x00C448D0 | `C2DAudioObject::InitSpeakerMaps` | `CCoda2DSource::CreateParams` |
| 0x00C449A0 | `CLandscapeBackgroundPatch_vector_deleting_destructor` | ``CCoda2DSource::`scalar deleting destructor'`` |
| 0x00C449C0 | `C2DAudioObject::Open` | `CCoda2DSource::Create` |
| 0x00C418C0 | `CUnprovenExclusiveAudioObject_00C3D910::AttachBackend` | `CCoda3DSource::AllocateVoice` |
| 0x00C3D2D0 | `CVtable_012B5870::GetPair80` | `CCodaContext::GetPlayCallback` |
| 0x00C3D2F0 | `CVtable_012B5870::SetWord88` | `CCodaContext::SetHFReference` |
| 0x00C3C4A0 | `C_00c3c4a0::M` | `CSalBufferBase::GetDesc` |
| 0x00C3F510 | `CSalSwBaseVoice::GetPlayCursor` | the same name; it called 0x00C3C4A0 through casts to a local class |

All local classes of the 12 rows are gone. 0x01215310 is the unwind code of 0x00C42DD0: its row includes that source, so its Leaf line and its test follow.

**Class table 0x012B7B88.** It has the name `??_7CCoda2DSource@@6B@` now. All nine slots are right: 0x00C3D8B0, 0x00C3CFA0, 0x00C3CFB0, 0x00C449C0, 0x00C44170, 0x00C445B0, 0x00C44720, 0x00C44760, 0x00C448A0. C_LAST_1 left this table and 0x00C449A0 to this kit.

## Where the names come from

No PDB and no RTTI cover GameCODA. The source of all names is the GameCODA SDK 2.10, library CODAApi.lib. That is one source, so 11 rows have a line in descriptive_names.tsv (DESCRIPTIVE.tsv; 0x00C3F510 has its line already). The lines of the old names of 0x00C448D0 and 0x00C449C0 are replaced, not doubled.

- **0x00C3D2D0, 0x00C3D2F0.** The SDK functions have the same bytes (27 and 31), but the members stand 8 bytes higher there. The SDK's `CCodaSource::Create` calls `GetPlayCallback` at the same place as 0x00C42DD0 calls 0x00C3D2D0.
- **0x00C42DD0.** The SDK function makes the same calls in the same order: GetPlayCallback, CreateEAX, the EAX record, the EAX buffer and its constructor.
- **0x00C449C0, 0x00C448D0.** The SDK's `CCoda2DSource::Create` ends with the call of `CreateParams`, as 0x00C449C0 ends with 0x00C448D0.
- **0x00C44580, 0x00C449A0.** `CCodaContext::Create` 0x00C3DFD0 builds each 2D source with 0x00C44580, which stores the table 0x012B7B88. 0x00C449A0 calls `~CCoda2DSource` 0x00C3D0D0.
- **The three AllocateVoice functions.** Class, name, access and the leading parameters are the SDK's: `?AllocateVoice@CCodaSource@@IAEPAVCSalVoice@@PBVCSalBuffer@@IABU_CVOICECAPS@@1@Z`, and `?AllocateVoice@CCoda2DSource@@MAEPAVCSalVoice@@PBVCSalBuffer@@@Z` with its 3D twin. **Not from the SDK:** in the SDK they return the voice; in Fable.exe they return an error number and store the voice through one more parameter. So the result type `int` and the last parameter `CSalVoice**` are read from Fable.exe, and the end of the mangled names is ours.

- **0x00C3C4A0.** CODAApi.lib calls `CSalBufferBase::GetDesc` where Fable.exe calls 0x00C3C4A0, for example in `CCodaSource::CanPlayBuffer` 0x00C43D30. Landed rows (0x00C35E30, 0x00C43D30) bind this name already; the two other names of the address go.

**References in Fable.exe to 0x00C3D2F0.** One: the jump at 0x00C335F5 in the wrapper 0x00C335F0. The wrapper has no row yet.

## Headers

All switches are off by default and only add.
- engine/CCodaSource.h: `FABLE_RETAIL_CCODASOURCE_ALLOCATEVOICE` declares the helper 0x00C43B30. Behind the same switch the pure slot 8 stands in the SDK's form (protected, `const CSalBuffer*`); without it the old line stays.
- engine/CCoda2DSource.h: `FABLE_RETAIL_CCODA2DSOURCE_ALLOCATEVOICE` (override of slot 8), `FABLE_RETAIL_CCODA2DSOURCE_CREATEPARAMS`.
- engine/CCoda3DSource.h: `FABLE_RETAIL_CCODA3DSOURCE_ALLOCATEVOICE` (override of slot 8).
- engine/CCodaContext.h: `FABLE_RETAIL_CCODACONTEXT_PLAYCALLBACK` declares 0x00C3D2D0 and 0x00C3D2F0.
- engine/CCodaEAX.h: `FABLE_RETAIL_CCODAEAX_GETEAXLISTENER`, the SDK's inline accessor. 0x00C42DD0 needs it: with the member read directly, two instructions change places.

## Proof

- **Bytes.** Every row's own function was compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length. All 12 are equal, and every call and data reference with a known name goes to the address it has in Fable.exe.
- **Class tables.** vtgate2.py compares every slot with Fable.exe: the tables in 0x00C44580 and 0x00C449A0 are complete and right.
- **Copies.** usedcopies.py finds no used copy in the objects that differs from its home.
- **Copies outside the kit (step 6b).** None. No landed object outside the kit defines one of the twelve names.
- **Selection change (step 7d).** The home 0x00C449A0 goes from strong to pick-any: a deleting destructor, which the compiler writes with the class table. No landed object outside the kit defines it; the object of 0x00C44580, a row of this kit, has an identical pick-any copy.
- **Scaffolding.** 0x00C449A0 has a constructor use that is not from Fable.exe (marked in the source), so that the compiler writes the class table and with it the function.
- **Tests.** All 13 are new and run the row's own source; the old ones ran models of their own or only printed their line. All pass (logs/kit_tests.log). The test of 0x01215310 runs its parent; the unwind path itself is proven by the bytes, not by the test.
- **Rows that include the headers (--headers).** The builder compiled the 350 rows that include one of the ten changed headers and sources with the old and the new texts. 11 objects differ, all of rows of this kit, and all are proven; the others are unchanged.
- **Local models.** None new.

**Names closed.** EXPECTED_MOVES.tsv: 14 lines, none to a worse state. Six addresses leave a stand-in name (0x00C3D2D0, 0x00C3D2F0, 0x00C418C0, 0x00C448A0, 0x00C449A0 and the table 0x012B7B88). Seven had two spellings and have one now: 0x00C3D0D0, 0x00C42DD0, 0x00C44580 and the four voice functions 0x00C4D440, 0x00C4D4B0, 0x00C4D520 and 0x00C4D5F0, which 0x00C43B30 calls with their own types now. The unwind row 0x01215310 follows its parent. No name of A's wait list.

**LEFT.tsv.** Empty.

**Open work.** 0x00C43390 (CanAcquireVoice) and 0x00C43910 (CanPlay) go into C_CODASOURCE_2: the object of 0x00C43910 gets a pick-any copy of `CCodaBufferQueue::GetPlayBuffer`, whose home 0x00C35D10 is strong at present. 14 more rows stand on the local class `CAudioObject` or its stand-ins (0x00C42F50 to 0x00C43DE0) as well. They need the same header and go into C_CODASOURCE_2.

**Not checked.** The game was not run.

**Gate.** The full gate passed on FullDecomp-C 977f866ed7; stage sha 523c55f1649b550e47351b3c4e938cd99ba5c367 (31 files, all in FILES.tsv; four left-over files of 0x00C43390 and 0x00C43910, which FILES.tsv never listed and the gate never applied, were taken out of the folder after it).

## Landing

- Queue subject: land: the GameCODA sound sources get their SDK names and stand on the shared classes
- Body: CCodaSource, CCoda2DSource, CCoda3DSource, CCodaContext and CSalBufferBase: 12 functions stand on the shared classes, 11 of them get the names of the GameCODA SDK 2.10 (one source, descriptive lines). They leave their invented classes, and the class table of CCoda2DSource gets its name and all nine slots. Every own function still equals Fable.exe. Six add-only opt-ins in five shared headers.
