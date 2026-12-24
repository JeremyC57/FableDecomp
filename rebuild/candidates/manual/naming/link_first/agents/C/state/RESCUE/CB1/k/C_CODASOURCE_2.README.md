# C_CODASOURCE_2: the setters and the play control of the GameCODA sources, and four functions of its C API, get their SDK names

Account C link-first kit: 32 rows and four add-only opt-ins in shared headers. It follows C_CODASOURCE_1, which brought the shared class into this family.

## What changes

**20 functions get their name and stand on the shared classes:**

| Row | Was | Is |
|---|---|---|
| 0x00C35AF0 | `CODA_SetSourceVolume` | `CODA_SourceSetGain` |
| 0x00C35B30 | `New_c35af0` | `CODA_SourceSetLevelEnvelope` |
| 0x00C35C30 | `ForwardIfStateMask217` | `CODA_SourceStop` |
| 0x00C35C50 | `DispatchNavigationUpdate_00c35c50` | `CODA_SourceReleaseEnvelopes` |
| 0x00C3EAA0 | `CThingStateCounter_00c3eaa0::Count` | `CSalPlatform::IncPlayingVoices` |
| 0x00C42F50 | `CAudioObject::SetGain` | `CCodaSource::SetGain` |
| 0x00C42FB0 | `CAudioObject::SetMillibels` | `CCodaSource::SetLevel` |
| 0x00C43000 | `CAudioObject::SetFilterParams` | `CCodaSource::SetLevelEnvelope` |
| 0x00C430E0 | `CAudioObject::SetEightFloatParams` | `CCodaSource::SetMultiFuncEnvelope` |
| 0x00C431A0 | `CAudioObject::SetVectorParam` | `CCodaSource::SetPitchLFO` |
| 0x00C43230 | `CAudioObject::SetFourFloatParams` | `CCodaSource::SetMultiFuncLFO` |
| 0x00C43330 | `CAudioObject::SetStateCallback` | `CCodaSource::SetPlayCallback` |
| 0x00C43350 | `CAudioObject::SetUnprovenPairE4` | `CCodaSource::SetBufferCallback` |
| 0x00C43370 | `CAudioObject::StopVoice` | `CCodaSource::ReleaseEnvelopes` |
| 0x00C43570 | `CAudioObject::SetState` | `CCodaSource::SetPlayMode` |
| 0x00C43890 | `CAudioObject::Devirtualize` | `CCodaSource::SetPreMixCallback` |
| 0x00C43980 | `CAudioObject::Stop` | `CCodaSource::Stop` |
| 0x00C43A10 | `CAudioObject::Update` | `CCodaSource::Process` |
| 0x00C43DE0 | `CAudioObject::AcquireVoice` | `CCodaSource::AllocateVoice` |
| 0x00C43FD0 | `CDrawAutoPickups::OnVisibilityChange` | `CCodaSource::Play` |

The local classes of these 20 rows are gone.

**Seven callers of the four C functions** take the new names: 0x00C271F0, 0x00C27620, 0x00C279E0, 0x00C27A20, 0x00C49420, 0x00C49650, 0x00C49820. In Fable.exe 0x00C35AF0 is called five times, 0x00C35B30 once, 0x00C35C30 twice and 0x00C35C50 once, all from these seven. 0x00C271F0 fills the SDK record `_CLEVELENVELOPE` in place of a local struct of six floats.

**Two rows get the shared class and keep their function name.** 0x00C43390 `CAudioObject::CanAcquireVoice` and 0x00C43910 `CAudioObject::CanPlay` become members of `CCodaSource`.

**0x00C35D10, `CCodaBufferQueue::GetPlayBuffer`, becomes pick-any.** The name stays. It is an inline function of the SDK's class. Fable.exe has it out of line, called at 0x00C5B40A only, and inline in 0x00C43910 (from 0x00C43927), 0x00C43DE0 (0x00C43DE7) and 0x00C44090 (0x00C440A2): the number of slots tested, then the entry at the play index. The objects of 0x00C43910 and 0x00C43DE0 get a copy of it with this kit, and a strong home would clash with them. In the SDK's CODAApi.lib it stands in five objects (CodaSource, ApiSource, SalBaseVoice, SalSwBaseVoice, SalOpenALVoice), each time as a 19-byte pick-any COMDAT. The home 0x00C35D10 goes from strong to pick-any (HOME_CHANGE.tsv; on A's MAY list). Four landed objects outside the kit also define it, 0x00C35E30, 0x00C44090, 0x00C44100 and 0x00C59BC0; each copy is pick-any and identical to the home.

**Two rows only lose an old name.** 0x00C276B0 declared `CODA_SetSourceVolume` and never called it; the declaration is gone. In 0x00C35CC0 one comment line changes.

0x00C27620 and 0x00C276B0 use libpk/CCodaPlayback.h now; both had a local copy of that class.

## Where the names come from

No PDB and no RTTI cover GameCODA. The source of all 20 names is GameCODA SDK 2.10, CODA/lib/Win32/CODAApi.lib: one source, so each has a line in descriptive_names.tsv with its object file and what fits. The lines of the old names are replaced, not doubled. The repository gets only file, line and symbol of the SDK, no text and no bytes.

**The 15 members of CCodaSource (CodaSource.obj) and `CSalPlatform::IncPlayingVoices` (SalPlatform.obj).** Most have the length of the SDK function and make the same calls in the same order. Three points do not fit:
- `Stop` has 117 bytes in the SDK and 130 in Fable.exe, which also calls `SetPlayMode(0)`.
- `Play` returns void in the SDK and an error number in Fable.exe.
- `AllocateVoice()` returns the voice in the SDK; in Fable.exe it returns the error and stores the voice itself. So the result type `int` of these two names is read from Fable.exe. Class, name, access and parameters are the SDK's.

**0x00C43390, 0x00C43910: the class is the SDK's, the method name is a guess** (basis `style`). They use the members, the class table 0x012B5A88 and the voice records of `CCodaSource`, and 0x00C43390 makes the same tests as `CCodaSource::AllocateVoice` 0x00C43B30. The SDK has no such functions. CanAcquireVoice and CanPlay say what they do and stay as landed. Each has one reference in Fable.exe: the calls at 0x00C43975 and at 0x00C35DBD (no row yet).

**The four C functions (ApiSource.obj; prototypes in CODA/include/CODA.h).** What fits:

| Row | SDK symbol | CODA.h | What fits |
|---|---|---|---|
| 0x00C35C30 | `_CODA_SourceStop@12` | line 733 | tests the status at +0x10 against 0x217, then calls `CCodaSource::Stop` with the 64-bit time |
| 0x00C35C50 | `_CODA_SourceReleaseEnvelopes@12` | line 847 | tests the status at +0x10 against 0x13 and the pointers at +0x2C and +0x30, then calls `Stop` or `ReleaseEnvelopes` |
| 0x00C35AF0 | `_CODA_SourceSetGain@8` | line 778 | hands the second argument to `CCodaSource::SetGain` |
| 0x00C35B30 | `_CODA_SourceSetLevelEnvelope@8` | line 816 | hands the second argument to `CCodaSource::SetLevelEnvelope` |

What does not fit: the SDK functions first check the handle through slot 7 of its class table. Fable.exe has no such check, so none of the four has the SDK's bytes. **0x00C35AF0 and 0x00C35B30 are the weaker pair:** they only pass a value on, so the function they call is their only mark, and their names are as good as the names of those two members.

## Headers

All switches are off by default and only add.
- engine/CCodaSource.h: `FABLE_RETAIL_CCODASOURCE_CANPLAY` declares 0x00C43390 and 0x00C43910.
- engine/CCodaSource.h: `FABLE_RETAIL_CCODASOURCE_PLAYBACK` declares the 15 members and four small inline functions of the SDK (`GetPlayMode`, `GetPlayStatus`, `IsPlaying`, `GetParams`).
- engine/CSalPlatform.h: `FABLE_RETAIL_CSALPLATFORM_INCPLAYINGVOICES`.
- engine/CodaPositionApi.h: `FABLE_RETAIL_CODA_SOURCE_API` declares the four C functions.

## Proof

- **Bytes.** Every row's own function was compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length. All 32 are equal, and every call and data reference with a known name goes to the address it has in Fable.exe.
- **0x00C42FB0** holds the landed body of its callee 0x00C42C90 a second time, as before: Fable.exe keeps `this` in ecx across that call, and VC7.1 does so only when it has seen the callee. Step 6b lists the second copy as HEAD debt, unchanged. The `// Retail-asm:` and `// Helper:` lines of 0x00C42F50 stand as at HEAD.
- **Copies.** usedcopies.py finds no used copy in the objects that differs from its home and no name without a home (NONAME: none). One unused copy differs, `ceil(float)` (home 0x0057A2D0) in the object of 0x00C271F0 and its unwind row 0x012133C0. Nothing refers to it, and it is the same as before the kit.
- **Copies outside the kit (step 6b).** None that differs: 0 clashes, 0 outside copies listed. The other HEAD debt entry is `ceil` in 0x00C271F0.
- **Selection change (step 7d).** 32 homes measured, one changed: 0x00C35D10, named above.
- **Tests.** The tests of 0x00C43390, 0x00C43910 and 0x00C35D10, the 16 tests of the other members, the four of the C functions and those of 0x00C27620, 0x00C276B0, 0x00C279E0 and 0x00C27A20 are new and run the row's own source; the old ones ran models of their own or only printed their line. The tests of 0x00C49420, 0x00C49650 and 0x00C49820 ran the row's source before and take the new names. Those of 0x00C271F0 and 0x00C35CC0 stay as they are, models of their own. All pass (logs/kit_tests.log).
- **Rows that include the headers or a changed source (--headers).** 358 landed rows include one of the changed headers. For 315 the text after the preprocessor is the same as before. The other 43 get a changed text; each was compiled and proved the same or stands in the kit. 14 of them are the unwind rows of 0x00C271F0 (0x012133C0), 0x00C49650 (0x01215B9A, 0x01215BA2, 0x01215BAD, 0x01215BB8, 0x01215BC3, 0x01215BCB) and 0x00C49820 (0x01215BDD, 0x01215BE5, 0x01215BF0, 0x01215BFB, 0x01215C06, 0x01215C0E, 0x01215C19), which include the source of their parent; their own functions are the same and their tests pass. The thin row 0x012133E4 includes 0x00C276B0 and changes with it.
- **One name, two rows.** 0x00C271F0 gets its own line in self_symbols.tsv; its unwind row 0x012133C0 has carried the same name from before (SELF_MULTI_OK.tsv, PLAN5 section 0.4).
- **Local models.** None new in the 32 rows (local_models.py).

**Names closed.** EXPECTED_MOVES.tsv: 17 moves, all to `agree_descriptive`: 12 from `split_unknown`, 4 from `standin`, 1 from `agree_unverified`. No name of A's wait list.

**LEFT.tsv.** Empty.

**Open work.** The other functions of the C API that the game calls keep their present names until a later kit (SDK_1), for example 0x00C35B10, 0x00C35CA0, 0x00C35CC0, 0x00C35D50 and 0x00C35F20. 0x00C271F0 keeps its local classes; they go with the sound event kits.

**Not checked.** The game was not run.

**Gate.** The full gate passed on FullDecomp-C 5571740ef8; stage sha db5c68bc2f7f2019ac1ad04115dbd88cbaaee8bc.

## Landing

- Queue subject: land: the setters and the play control of the GameCODA sources get their SDK names
- Body: 15 members of CCodaSource, CSalPlatform::IncPlayingVoices and four functions of the C API stand on the shared classes under the names of the GameCODA SDK 2.10 (one source, descriptive lines that say what fits and what does not). Seven callers follow, two rows lose an old name. Every own function still equals Fable.exe. Four add-only opt-ins in three shared headers.
