# C_SALTABS_1: the software mixer and its outputs write whole class tables

Account C link-first kit, 87 rows. 74 are edited. 13 are unwind rows that include an edited file; only comment lines change in them: the first names the parent function by its present name, or a sentence says which object the code destroys. @@THINJOIN@@

## Why

The software mixer of the audio library has three mixer classes (plain, MMX, SSE2), a limiter, and an output class for each way to the sound card: DirectSound, OpenAL, the Windows multimedia functions, and an empty one. At HEAD many of the constructors, destructors and deleting destructors stood on small local classes, and the functions in the slots had made-up names or names of other classes (`C3DAnimationUtil`, `CLandscapeBackgroundPatch`, `CVtable_012b8ed4`). So the class tables of these classes had too few slots or stand-in functions in them. This kit puts all of them on the shared classes of engine/CSalMixer.h, CSalOutputMM.h, CSalOutputNull.h and the new CSalOutputOpenAL.h.

## The class tables

Each table was read from Fable.exe, slot by slot; it ends before the first word that is no address of code, or before the next table that code stores. "At HEAD" is the number of slots that the landed rows write.

| Class | Table | Slots in Fable.exe | At HEAD | Now | Rows of the kit that write or store it |
|---|---|---|---|---|---|
| `CCodaObjectBase` | 0x012B5868 | 1 | not on the list | 1 | 0x00C577B0 0x00C5D790 0x00C5EEF0 |
| `CSalMixerLimiter` | 0x012B5BE0 | 11 | 1 | 11 | 0x00C3EFA0 |
| `CSalMixerLimiterMMX` | 0x012B5D40 | 11 | not on the list | 11 | 0x00C3F660 |
| `CSalMixerLimiterSSE2` | 0x012B5DE0 | 11 | not on the list | 11 | 0x00C3F7B0 |
| `CSalOutputOpenALReverb` | 0x012B8E20 | 10 | 1 | 10 | 0x00C573E0 0x00C57410 |
| `CSalOutputOpenAL` | 0x012B8ED4 | 10 | 1 | 10 | 0x00C57780 0x00C577B0 |
| `CSalMixer` | 0x012B8F38 | 11 | 1,10 | 11 | 0x00C591F0 |
| `CSalLimiter` | 0x012B8F64 | 1 | not on the list | 1 | 0x00C592C0 0x00C59570 0x00C595A0 |
| `CSalMutex` | 0x012B8FC8 | 1 | not on the list | 1 | 0x00C5D750 |
| `CSalOutputMM` | 0x012B8FCC | 10 | 1 | 10 | 0x00C5D750 0x00C5D790 |
| `CSalOutputNull` | 0x012B9174 | 10 | 1 | 10 | 0x00C5EEC0 0x00C5EEF0 |

The deleting destructor's slot holds a `??_E` name in our objects and the deleting destructor in Fable.exe: VC7.1 writes the table that way and the linker takes the `??_G` function for it.

Slots:

- `CCodaObjectBase` 0x012B5868: 0 0x00C3C840
- `CSalMixerLimiter` 0x012B5BE0: 0 0x00C3F090, 1 0x00C3F000, 2 0x00C57F00, 3 0x00C580C0, 4 0x00C58040, 5 0x00C58000, 6 0x00C57FC0, 7 0x00C57F60, 8 0x00C57F20, 9 0x00C58140, 10 0x00C591C0
- `CSalMixerLimiterMMX` 0x012B5D40: 0 0x00C3F690, 1 0x00C3F000, 2 0x00C5C050, 3 0x00C5C070, 4 0x00C58040, 5 0x00C58000, 6 0x00C57FC0, 7 0x00C57F60, 8 0x00C57F20, 9 0x00C5C090, 10 0x00C591C0
- `CSalMixerLimiterSSE2` 0x012B5DE0: 0 0x00C3F7D0, 1 0x00C3F000, 2 0x00C5C050, 3 0x00C5D510, 4 0x00C58040, 5 0x00C5D4B0, 6 0x00C57FC0, 7 0x00C57F60, 8 0x00C5D490, 9 0x00C5D530, 10 0x00C591C0
- `CSalOutputOpenALReverb` 0x012B8E20: 0 0x00C57440, 1 0x00C57460, 2 0x00C57490, 3 0x00C57800, 4 0x00C57420, 5 0x00C579C0, 6 0x00C57AF0, 7 0x00C574A0, 8 0x00C57D80, 9 0x00C57400
- `CSalOutputOpenAL` 0x012B8ED4: 0 0x00C57D60, 1 0x00C57460, 2 0x00C57490, 3 0x00C57800, 4 0x00C572C0, 5 0x00C579C0, 6 0x00C57AF0, 7 0x00C574A0, 8 0x00C57D80, 9 0x00C57400
- `CSalMixer` 0x012B8F38: 0 0x00C59250, 1 0x00C59240, 2 0x00C57F00, 3 0x00C580C0, 4 0x00C58040, 5 0x00C58000, 6 0x00C57FC0, 7 0x00C57F60, 8 0x00C57F20, 9 0x00C58140, 10 0x00C590E0
- `CSalLimiter` 0x012B8F64: 0 0x00C595A0
- `CSalMutex` 0x012B8FC8: 0 0x00C5D5B0
- `CSalOutputMM` 0x012B8FCC: 0 0x00C5DA40, 1 0x00C5D5F0, 2 0x00C5D600, 3 0x00C5D7F0, 4 0x00C572C0, 5 0x00C5D610, 6 0x00C5D690, 7 0x00C5D6A0, 8 0x00C5D6B0, 9 0x00C5D780
- `CSalOutputNull` 0x012B9174: 0 0x00C5EF40, 1 0x00C5EE10, 2 0x00C5EE20, 3 0x00C5EE30, 4 0x00C572C0, 5 0x00C5EE50, 6 0x00C5EE60, 7 0x00C5EEA0, 8 0x00C5EEB0, 9 0x00C5EEE0

**The base class.** The objects of 0x00C57780, 0x00C5D750 and 0x00C5EEC0 also hold the table of `CSalOutput`, their base class: 0x012B8DD0, ten slots, slot 0 0x00C572D0 (the deleting destructor), slot 4 0x00C572C0 (`CreateReverbBuffer`), the other eight pure. The class and its names are landed, but no row bound the table: its only store is at 0x00C572B2, in the constructor 0x00C572B0, which has no row. TABLE_CHANGES.tsv binds `??_7CSalOutput@@6B@` to it, so that the check of the class tables compares it as well.

**Rows outside the kit that hold one of these tables and are still wrong:**

None.



## What changes in the code

- **The mixers.** `CSalMixerLimiter` is `CSalMixer` with six limiters. The MMX class derives from it and has functions of its own in slots 0, 2, 3 and 9; the SSE2 class derives from that one and has its own in slots 0, 3, 5, 8 and 9. Slot 2 of the SSE2 table is the MMX function 0x00C5C050, as in Fable.exe.
- **`CSalPlatform::CreateSw`** 0x00C3F9D0 expands the constructors of the MMX and the SSE2 mixer in place, at 0x00C3FA44 and 0x00C3FA70. No other function stores their tables. The object of its file writes the two constructors, the destructors and the deleting destructors by itself; no helper was needed. Six rows are thin rows of it.
- **The OpenAL outputs.** 0x00C3EE10, called at 0x00C3FB45 for output device 5, builds `CSalOutputOpenAL` or `CSalOutputOpenALReverb`. At HEAD it was called `CreateSwBufferedDirectSound`; it builds no DirectSound output. The enumerator of device 5 in the platform header keeps its landed name `C_OUTPUTDEV_BUFFERED_DS`.
- **0x00C57460 and 0x00C5D490** also had an edit by an editor of account A (ED1), which has landed. 0x00C5D490 keeps it: the call goes to `AccumulateFloatBlockSSE2`. In 0x00C57460 HEAD casts the global to `CSalOpenAL`; the kit uses the object `g_OpenAL` of engine/CSalOpenAL.h itself, so no cast is left.
- **Members of one global.** In 0x00C3F9D0, 0x00C57460, 0x00C579C0, 0x00C57AF0, 0x00C57B60, 0x00C57C90 and 0x00C57D80 a data reference is the global plus an offset. The addresses are those of Fable.exe.

## Host-model tests

All 74 tests of these rows are models: they compile a copy of the function on the host and neither include nor link the row. That was so at HEAD for each of them. The proof of a row is the comparison with Fable.exe, not its test.

## The base part of the mixers

The object of 0x00C591F0 (and its thin row 0x00C59250) holds a copy of the deleting destructor of `CCodaObjectBase`, home 0x00C3C840. The row sets the switch FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR, which engine/CCodaObjectBase.h has at HEAD and which eight other rows of the kit set; with it the copy equals the home.

## Two old bindings of 0x012B8FCC

At HEAD rebuild/oracles/reloc_bindings.tsv binds two names to 0x012B8FCC: `??_7CCreatureAction_SummonerFlameSlice@@6B@` (witness 0x00C5D790) and `??_7CLockedHandler_00c5d750@@6B@` (witness 0x00C5D750). Both rows write `??_7CSalOutputMM@@6B@` now, no other row used either name for this address, and TABLE_CHANGES.tsv deletes both lines. The creature action has its own table 0x01264214 (witness 0x006F5B50); that line stays.

## Names

The names have three sources; each function has its line in rebuild/oracles/descriptive_names.tsv.

1. **GameCODA SDK 2.10** (one source, `one-source:gamecoda-sdk`): the file CODAApi.lib has the symbol. The object file in the library is given in the line: SalPlatform.obj, SalMixer.obj, SalLimiter.obj, SalMixerMMX.obj, SalMixerSSE2.obj, SalOutputMM.obj, SalOutputNull.obj. Only file, object and symbol are named; no text and no bytes of the SDK are in the kit. No PDB has these classes.
2. **SDK class, argument list from Fable.exe**: four functions (0x00C57F60, 0x00C57FC0, 0x00C58040, 0x00C591C0). The library has the function name in this class; the argument list was read from the instructions here.
3. **OpenAL output** (`style`): `CSalOutputOpenAL`, `CSalOutputOpenALReverb` and `CSalPlatform::CreateSwOpenAL`. Neither the SDK nor a PDB has an OpenAL output: the library has outputs for DirectSound, kernel streaming, the multimedia functions and an empty one, and Fable.exe was built with a later state of it. The names rest on the functions themselves: they load OpenAL and call it, their tables have the ten slots of `CSalOutput` in the same order, and `CreateSw` builds them where it builds the other outputs. The style is that of `CSalOutputDs` and `CSalOutputDsReverb`.

`~CSalMixerLimiterSSE2` 0x00C3F7F0 is no symbol of the library. The class is there, the compiler writes its destructor, and only 0x00C3F7D0 calls it.

Renamed functions of the kit:

- 0x00C3EE10 `CSalPlatform::CreateSwOpenAL` (at HEAD `?CreateNavigationLayer@CAnimationOwner_00c3ee10@@QAE_NPBUSGroupDesc_00c3ee10@@@Z`)
- 0x00C3EFA0 `CSalMixerLimiter::CSalMixerLimiter` (at HEAD `??0CLimitedMixBuffer@@QAE@XZ`)
- 0x00C3F000 `CSalMixerLimiter::Reset` (at HEAD `?Reset@CLimitedMixBuffer@@UAEXXZ`)
- 0x00C3F030 `CSalMixerLimiter::~CSalMixerLimiter` (at HEAD `??1CLimitedMixBuffer@@UAE@XZ`)
- 0x00C3F090 `CSalMixerLimiter::scalar_deleting_destructor` (at HEAD `?VecDel@T@@QAEPAXI@Z`)
- 0x00C3F660 `CSalMixerLimiterMMX::CSalMixerLimiterMMX` (at HEAD `??0C3DAnimationUtil@@QAE@XZ`)
- 0x00C3F680 `CSalMixerLimiterMMX::~CSalMixerLimiterMMX` (at HEAD `_Forward`)
- 0x00C3F690 `CSalMixerLimiterMMX::scalar_deleting_destructor` (at HEAD `?VecDel@T@@QAEPAXI@Z`)
- 0x00C3F7B0 `CSalMixerLimiterSSE2::CSalMixerLimiterSSE2` (at HEAD `??0C3DAnimationUtil@@QAE@XZ`)
- 0x00C3F7D0 `CSalMixerLimiterSSE2::scalar_deleting_destructor` (at HEAD `?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z`)
- 0x00C3F7F0 `CSalMixerLimiterSSE2::~CSalMixerLimiterSSE2` (at HEAD `_Forward`)
- 0x00C573E0 `CSalOutputOpenALReverb::CSalOutputOpenALReverb` (at HEAD `??0C3DAnimationUtil@@QAE@XZ`)
- 0x00C57400 `CSalOutputOpenAL::GetMinBufferSamples` (at HEAD `?ReturnConstant_00c57400@T@@QAEHXZ`)
- 0x00C57410 `CSalOutputOpenALReverb::~CSalOutputOpenALReverb` (at HEAD `??1CVtable_012b8e20@@UAE@XZ`)
- 0x00C57420 `CSalOutputOpenALReverb::CreateReverbBuffer` (at HEAD `?Create@CVtable_012b8e20@@UAE_NK@Z`)
- 0x00C57440 `CSalOutputOpenALReverb::scalar_deleting_destructor` (at HEAD `?ScalarDeletingDestructor_00c57440@T@@QAEPAXI@Z`)
- 0x00C57460 `CSalOutputOpenAL::Create` (at HEAD `?Initialize@CVtable_012b8ed4@@UAE_NPBXPAX_N@Z`)
- 0x00C57490 `CSalOutputOpenAL::Release` (at HEAD `?Close@CVtable_012b8ed4@@UAEXXZ`)
- 0x00C574A0 `CSalOutputOpenAL::FrameLock` (at HEAD `?LockChunk@CVtable_012b8ed4@@UAEPAXXZ`)
- 0x00C57780 `CSalOutputOpenAL::CSalOutputOpenAL` (at HEAD `??0CVtable_012b8ed4@@QAE@XZ`)
- 0x00C577B0 `CSalOutputOpenAL::~CSalOutputOpenAL` (at HEAD `??1CActionParamCountedPointer_00c577b0@@QAE@XZ`)
- 0x00C57800 `CSalOutputOpenAL::CreateBuffer` (at HEAD `?CreateAndPlay@CVtable_012b8ed4@@UAE_NKK@Z`)
- 0x00C579C0 `CSalOutputOpenAL::ReleaseBuffer` (at HEAD `?ReleaseBuffer@CVtable_012b8ed4@@UAEXXZ`)
- 0x00C57AF0 `CSalOutputOpenAL::FrameIsReady` (at HEAD `?IsChunkReady@CVtable_012b8ed4@@UAE_NXZ`)
- 0x00C57B60 `CSalOutputOpenAL::QueueFrame` (at HEAD `?QueueChunk@CVtable_012b8ed4@@QAEXXZ`)
- 0x00C57C90 `CSalOutputOpenAL::UnqueueFrame` (at HEAD `?UnqueueBuffer@COpenALVoice@@QAEXXZ`)
- 0x00C57D60 `CSalOutputOpenAL::scalar_deleting_destructor` (at HEAD `?ScalarDeletingDestructor_00c57d60@T@@QAEPAXI@Z`)
- 0x00C57D80 `CSalOutputOpenAL::FrameUnlock` (at HEAD `?UnlockChunk@CVtable_012b8ed4@@UAEXPAX@Z`)
- 0x00C57EF0 `CSalMixer::~CSalMixer` (at HEAD `??1CMixBuffer@@UAE@XZ`)
- 0x00C57F00 `CSalMixer::MixFrameClear` (at HEAD `?Clear@CUnprovenAudioBuffer_00C591F0@@UAEXXZ`)
- 0x00C57F20 `CSalMixer::MixFrame` (at HEAD `?MixAddFloat@CMixBuffer@@UAEXPBMPAJ@Z`)
- 0x00C57F60 `CSalMixer::MixFrame` (at HEAD `?MixAddFloatGain16@CMixBuffer@@UAEXPBMPAJG@Z`)
- 0x00C57FC0 `CSalMixer::MixFrame` (at HEAD `?MixAddFloatGain@CMixBuffer@@UAEXPBMPAJM@Z`)
- 0x00C58000 `CSalMixer::MixFrame` (at HEAD `?MixAdd32@CMixBuffer@@UAEXPBJPAJ@Z`)
- 0x00C58040 `CSalMixer::MixFrame` (at HEAD `?MixAdd32Gain@CMixBuffer@@UAEXPBJPAJG@Z`)
- 0x00C580C0 `CSalMixer::MixFrame` (at HEAD `?MixAdd16@CMixBuffer@@UAEXPBFPAJG@Z`)
- 0x00C58140 `CSalMixer::MixFrameFade` (at HEAD `?MixAdd16Ramp@CMixBuffer@@UAEXPBFPAJGF@Z`)
- 0x00C591C0 `CSalMixerLimiter::GetFrame` (at HEAD `?WriteChannel@CLimitedMixBuffer@@UAEXPAFK@Z`)
- 0x00C591F0 `CSalMixer::CSalMixer` (at HEAD `??0CMixBuffer@@QAE@XZ`)
- 0x00C59240 `CSalMixer::Reset` (at HEAD `?DoNothing_00c59240@T@@QAEXXZ`)
- 0x00C59250 `CSalMixer::scalar_deleting_destructor` (at HEAD `??_GCMixBuffer@@UAEPAXI@Z`)
- 0x00C592C0 `CSalLimiter::~CSalLimiter` (at HEAD `??1CLimiter@@UAE@XZ`)
- 0x00C592D0 `CSalLimiter::Reset` (at HEAD `?Clear@CLimiter@@QAEXXZ`)
- 0x00C592F0 `CSalLimiter::ProcessAGCSample` (at HEAD `?UpdateEnvelope@CLimiter@@QAEXXZ`)
- 0x00C593C0 `CSalLimiter::ProcessFrame` (at HEAD `?Process@CLimiter@@QAEXPAFKPBJJ@Z`)
- 0x00C59570 `CSalLimiter::CSalLimiter` (at HEAD `??0CLimiter@@QAE@XZ`)
- 0x00C595A0 `CSalLimiter::scalar_deleting_destructor` (at HEAD `??_GCVtable_012b8f64@@UAEPAXI@Z`)
- 0x00C5C050 `CSalMixerLimiterMMX::MixFrameClear` (at HEAD `?Clear@CUnprovenMMXAudioBuffer_00C3F660@@UAEXXZ`)
- 0x00C5C070 `CSalMixerLimiterMMX::MixFrame` (at HEAD `?MixShortGain@CUnprovenMMXAudioBuffer_00C3F660@@UAEXPBFPAHG@Z`)
- 0x00C5C090 `CSalMixerLimiterMMX::MixFrameFade` (at HEAD `?MixAdd16Ramp@CVtable_012b5d40@@UAEXPBFPAJFF@Z`)
- 0x00C5D490 `CSalMixerLimiterSSE2::MixFrame` (at HEAD `?MixAddFloat@CVtable_012b5de0@@UAEXPBMPAJ@Z`)
- 0x00C5D4B0 `CSalMixerLimiterSSE2::MixFrame` (at HEAD `?AddInt128Block_00c5d4b0@@YGXPBJPAJ@Z`)
- 0x00C5D510 `CSalMixerLimiterSSE2::MixFrame` (at HEAD `?MixShortGain@CUnprovenSSEAudioBuffer_00C3F7B0@@UAEXPBFPAHG@Z`)
- 0x00C5D530 `CSalMixerLimiterSSE2::MixFrameFade` (at HEAD `?MixAdd16Ramp@CVtable_012b5de0@@UAEXPBFPAJFF@Z`)
- 0x00C5D5F0 `CSalOutputMM::Create` (at HEAD `?Initialize@CAudioWaveOut@@UAE_NPBXPAX_N@Z`)
- 0x00C5D600 `CSalOutputMM::Release` (at HEAD `?ForwardToVirtual_00c5d600@T@@QAEXXZ`)
- 0x00C5D610 `CSalOutputMM::ReleaseBuffer` (at HEAD `?Close@CWaveOutDevice@@UAEXXZ`)
- 0x00C5D690 `CSalOutputMM::FrameIsReady` (at HEAD `?IsBelow_00c5d690@CClass_00c5d690@@QAEJXZ`)
- 0x00C5D6A0 `CSalOutputMM::FrameLock` (at HEAD `?LockChunk@CAudioWaveOut@@UAEPAXXZ`)
- 0x00C5D6B0 `CSalOutputMM::FrameUnlock` (at HEAD `?WriteWaveBuffer@CAudioWaveOut@@QAEXJ@Z`)
- 0x00C5D720 `CSalOutputMM::WaveCallback` (at HEAD `?WaveOutProc@@YGXPAXIKKK@Z`)
- 0x00C5D750 `CSalOutputMM::CSalOutputMM` (at HEAD `??0CLockedHandler_00c5d750@@QAE@XZ`)
- 0x00C5D780 `CSalOutputMM::GetMinBufferSamples` (at HEAD `?ReturnConstant_00c5d780@T@@QAEHXZ`)
- 0x00C5D790 `CSalOutputMM::~CSalOutputMM` (at HEAD `??1CCreatureAction_SummonerFlameSlice@@QAE@XZ`)
- 0x00C5D7F0 `CSalOutputMM::CreateBuffer` (at HEAD `?Initialize@CAudioWaveOut@@QAE_NKK@Z`)
- 0x00C5DA40 `CSalOutputMM::scalar_deleting_destructor` (at HEAD `?ScalarDeletingDestructor@CCreatureAction_SummonerFlameSlice@@QAEPAXI@Z`)
- 0x00C5EE10 `CSalOutputNull::Create` (at HEAD `?Get@T@@QAE_NHHH@Z`)
- 0x00C5EE50 `CSalOutputNull::ReleaseBuffer` (at HEAD `?M@C00c5ee50@@QAEXXZ`)
- 0x00C5EEA0 `CSalOutputNull::FrameLock` (at HEAD `?GetMemberAddress_00c5eea0@T@@QAEPAUSub@@XZ`)
- 0x00C5EEC0 `CSalOutputNull::CSalOutputNull` (at HEAD `??0CVtable_012b9174@@QAE@XZ`)
- 0x00C5EEE0 `CSalOutputNull::GetMinBufferSamples` (at HEAD `?ReturnConstant_00c5eee0@T@@QAEHXZ`)
- 0x00C5EEF0 `CSalOutputNull::~CSalOutputNull` (at HEAD `??1CActionParamCountedPointer_00c5eef0@@QAE@XZ`)
- 0x00C5EF40 `CSalOutputNull::scalar_deleting_destructor` (at HEAD `?VecDel@T@@QAEPAXI@Z`)

## Headers

New: engine/CSalOutputOpenAL.h. Changed, by switches that are off by default: engine/CSalOutputMM.h (FABLE_RETAIL_CSALOUTPUTMM_WAVECALLBACK, FABLE_RETAIL_CSALOUTPUTMM_WAVEHDR), engine/CSalMixer.h (FABLE_RETAIL_CSALMIXERLIMITER_IMPLICIT_CTOR) and engine/CSalPlatform.h (FABLE_RETAIL_CSALPLATFORM_CREATE_SW_OPENAL).

The new headers stood in a local commit for the build only (`add` lines in FILES.tsv).

## Compiler flags

7 rows get new flags in the catalog (CATALOG_EDITS.tsv):

- from `none` to `/O2 /Oy /W3 /EHsc`: 0x00C3F090
- from `none` to `/O2 /Oy /W3 /EHsc /GS`: 0x00C3F660, 0x00C3F680, 0x00C3F690, 0x00C3F7B0, 0x00C3F7D0, 0x00C3F7F0

Each row takes the whole flag set of the file it is a thin row of: 0x00C3F090 /O2 /Oy /W3 /EHsc (as 0x00C3EFA0), and 0x00C3F660, 0x00C3F680, 0x00C3F690, 0x00C3F7B0, 0x00C3F7D0, 0x00C3F7F0 /O2 /Oy /W3 /EHsc /GS (as 0x00C3F9D0).

- The three deleting destructors stand in slot 0 of the table that the file stores: 0x00C3F090 in 0x012B5BE0, 0x00C3F690 in 0x012B5D40, 0x00C3F7D0 in 0x012B5DE0. The two destructors 0x00C3F680 and 0x00C3F7F0 are called only by them.
- The two constructors 0x00C3F660 and 0x00C3F7B0 are expanded in 0x00C3F9D0 (see above).

The own function of each of these rows is byte-equal to Fable.exe with the flags, and no other function of the files changes. The flags stood in a local commit for the build only; the pre-check and the gate read them from CATALOG_EDITS.tsv.

## Callers

No landed row outside the kit calls one of the renamed functions by its old name (callkit.py: 74 renamed homes, 32 call sites).

## Thin rows

These rows include the file that emits their function, and have no code of their own:

- 0x00C3F030, 0x00C3F090 of 0x00C3EFA0
- 0x00C3F660, 0x00C3F680, 0x00C3F690, 0x00C3F7B0, 0x00C3F7D0, 0x00C3F7F0 of 0x00C3F9D0
- 0x00C57440 of 0x00C573E0
- 0x00C57D60 of 0x00C57780
- 0x00C59250 of 0x00C591F0
- 0x00C592C0, 0x00C595A0 of 0x00C59570
- 0x00C5DA40 of 0x00C5D750
- 0x00C5EF40 of 0x00C5EEC0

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

**Open work.** The kernels `ScaleAccumulate16MMX_00c5be20` and `Row00c5d150::ScaleAccumulate16` keep their landed names with an address. 0x00C5ED80, slot 9 of the kernel-streaming output, keeps its stand-in name. The enumerator `C_OUTPUTDEV_BUFFERED_DS` stands for the OpenAL device. Five inline functions of `CSalOpenAL` stand strong in the row of their own address and pick-any in a row of this kit, as at HEAD and unchanged: 0x00C4D910 BufferData in 0x00C57B60, 0x00C57500 DeleteSources in 0x00C579C0, 0x00C4D870 GenBuffers in 0x00C57800, 0x00C57690 SourceQueueBuffers in 0x00C57B60, 0x00C576E0 SourceUnqueueBuffers in 0x00C57C90. The five homes are no rows of this kit; they become inline functions of the shared header in a later one.

**Not checked.** The game was not run.

## Landing

- Queue subject: land: the software mixer and its outputs write whole class tables, 87 rows
- Body: 87 rows, 74 of them edited. The mixer classes, the limiter and the OpenAL, multimedia and empty outputs of the audio library stand on shared classes, so VC7.1 writes all slots of their class tables. The names come from the GameCODA SDK 2.10 where it has them; those of the OpenAL output are descriptive. Seven rows get the flags of the file they stand in.
