# CXD_C8_CodaSources_1

Base: 627fbf6284c706e9573b0fe13c09b03a2f2efc89

## Scope and checks

This return covers the CCodaSource family and its 2D and 3D filter and voice overrides. The tracker classified 15 addresses as split_unknown and 10 as standin. The pending validator accepted 25 decisions against 45 ledger lines. The reservation check returned RESERVED_OK. All 25 have names. There are no staged files or header claims.

## Application boundary

The slot 4 release function at 00c44170 belongs to lane C in C9_unknown_audio_sdk.tsv. It calls the old Shutdown and Cleanup names for 00c43810 and 00c436c0 respectively. It shares the queue and resource declarations of 00c43ec0. Coordinate this caller with the queue changes. The two derived classes also use separate headers. Keep the status-returning native AllocateVoice interface intact across all three owners. The rows require a coordinated port.

## Evidence

Method evidence appears in DECISIONS.tsv. Unqualified section numbers refer to GameCODA 2.10 CODAApi.lib Release/CodaSource.obj. The four derived filters and two derived voice methods refer to the 2D or 3D source object. I read these slots directly from retail Fable.exe.

| Table | Class | 3 Create | 4 Release | 6 SetLPFilter | 7 SetEQFilter | 8 AllocateVoice |
|---|---|---|---|---|---|---|
| 012b5a88 | CCodaSource | 00c42dd0 | 00c44170 | 00c43780 | 00c437a0 | 00bfea08 |
| 012b5ab0 | CCoda3DSource | 00c41060 | 00c44170 | 00c41880 | 00c418a0 | 00c418c0 |
| 012b7b88 | CCoda2DSource | 00c449c0 | 00c44170 | 00c44720 | 00c44760 | 00c448a0 |

Thirteen bodies match the SDK after normalizing relocation fields. Another three differ only in displacement bytes at virtual calls through m_pVoice. Each such displacement is 20h lower in retail. The remaining nine use the SDK declaration or layout together with retail calls and hand-checked slots. Their evidence describes the native differences.

At 00c418c0 and 00c448a0 both wrappers push the voice output, two capability records, flags and a source buffer. Each calls 00c43b30, returns its status and pops eight bytes. The four AllocateVoice spellings use SDK names and access with native return and argument conventions. VC7.1 confirmed the mangled spellings in an isolated declaration check. Play uses the existing int-returning declaration from CCodaSource.h and the API consumer at 00c35dd0. Preserve the three current assignment sets for 00c43810, 00c43980 and 00c43e20 when porting their callers.

## Additional address references

- 00c43000  `?SetLevelEnvelope@CCodaSource@@QAEXPBU_CLEVELENVELOPE@@@Z`  
  sdk:vendor signature. Section 77 matches all 218 bytes. The source's +7ch _CLEVELENVELOPE is the first envelope after its buffer pointer, as in CCodaSource.h.
- 00c430e0  `?SetMultiFuncEnvelope@CCodaSource@@QAEXPBU_CMULTIFUNCENVELOPE@@@Z`  
  sdk:vendor signature. Section 79 matches all 189 bytes. Copies the second envelope into m_MultiFuncEnv in the native CCodaSource layout.
- 00c431a0  `?SetPitchLFO@CCodaSource@@QAEXPBU_CPITCHLFO@@@Z`  
  sdk:vendor signature. Section 81 matches all 138 bytes. This is the pitch LFO immediately after the two envelopes in CCodaSource.h.
- 00c43230  `?SetMultiFuncLFO@CCodaSource@@QAEXPBU_CMULTIFUNCLFO@@@Z`  
  sdk:vendor signature. Section 83 matches all 189 bytes. The destination after m_PitchLFO is m_MultiFuncLFO, not a second envelope.
- 00c43350  `?SetBufferCallback@CCodaSource@@QAEXP6GXPAX0PBU_CBUFFERDESC@@PAPAX@ZI@Z`  
  sdk:vendor signature. Section 89 matches all 23 bytes. The callback at +e4h and maximum buffer size at +e8h are consecutive members of CCodaSource.h.
- 00c43370  `?ReleaseEnvelopes@CCodaSource@@QAEX_J@Z`  
  sdk:vendor signature. Section 91 matches 20 of 21 bytes. It uses the same +50h voice and passes a single 64-bit time. Only the voice call displacement differs, SDK +50h to native +30h, matching the shift in Process and SetNotPlaying.
- 00c43a10  `?Process@CCodaSource@@QAEX_J@Z`  
  sdk:vendor signature. Section 129 matches after four relocations except four voice call offsets, each 20h lower in retail. Native CCodaContext::Process at 00c3d470 already calls this spelling with elapsed time.
- 00c43de0  `?AllocateVoice@CCodaSource@@AAEHXZ`  
  one-source:CCodaSource.h and 00c43fd0. Section 135 identifies the private AllocateVoice overload with no arguments. Native passes the current or queued buffer to slot 8 with &m_pVoice and returns its int status to Play at 00c43fd0.
- 00c43f80  `?QueueBuffer@CCodaSource@@QAE_NPAVCSalBuffer@@_J@Z`  
  sdk:vendor signature. Section 141 matches all 71 bytes after relocation, including buffer validation 00c43d30, Use 00c3c750, error state 0143bb58, SetError 00c3d090 and AddBuffer 00c44460.
- 00c43fd0  `?Play@CCodaSource@@QAEH_N@Z`  
  one-source:CCodaSource.h and 00c35dd0. CODA_SourcePlay at 00c35dd0 already uses the native int CCodaSource::Play(bool) from CCodaSource.h. The loop flag and error from 00c43de0 distinguish this from the SDK 2.10 void-returning Play in section 143.
