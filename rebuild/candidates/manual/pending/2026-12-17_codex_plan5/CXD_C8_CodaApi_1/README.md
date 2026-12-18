# CXD_C8_CodaApi_1

Base: 7aa33cdb17841824cd2ef4383dda9f340d77b3a5

## Scope and checks

The audio API, global context and platform helpers account for 60 CODEX records. The 54 decisions cover 42 split_unknown and 12 standin records. Five more standin cleanups inherit parent symbols under RP-1. The three-slot table at 00c3a110 remains unresolved. The pending validator accepted 54 decisions against 383 ledger lines. The reservation check returned RESERVED_OK. No staged files or header claims.

## Why decisions only

CCodaContext's global initializer at 01224ba0 belongs to lane C. The CCodaObjectBase allocation paths have parked deleting-destructor callers including 00c33170 and 00c3cbb0. The libpk sound-loop destructor has a parked 00c2aab0 caller and C's 00c2a600. The chunk reader has B's 00c26090 caller. The API rows require consistent ports of the context, source, listener and environment types. The two CodaSource filter and voice tables have separate decisions in CXD_C8_CodaSources_1.

## Reading the evidence

DECISIONS.tsv gives each retail target, complete spelling and witness. An object name and number identify the corresponding section of GameCODA 2.10 CODAApi.lib, Release. I compared the relevant sections to retail Fable.exe, checked relocation targets at matching offsets and distinguished wrappers by their callees. The API names follow the C stdcall exports. Native implementations often omit SDK handle validation. A shared signature alone does not establish instruction equality.

The ApiGlobal entries for GetCaps, GetPlatformDefaults, Create, GetOutputConfig, SetCoordinateSystem, SetMacroFXFactor and Process match after relocation. At 00c33670 the two relocations lead to CODA at 0143bb58 and SetMacroFxFactor at 00c3d3e0. This setter writes the field at +9ch and marks bit 800000h. The two field references and the update word are eight bytes earlier than in CodaContext.obj section 127. The neighboring 00c33690 thunk dispatches to Commit at 00c3d460.

The source and listener wrappers retain their native argument counts and the SDK operation names. In particular, the build must preserve the live stack argument of SourceRelease at 00c35980 and the float argument of the 2D pan setter at 00c35f20. Some current stand-ins express a stack word as a Boolean or omit the forwarded stack argument.

## Cross-checks for application

| Retail address | Evidence |
|---|---|
| 012b5870 | Constructor 00c3d7d0 and destructor 00c3cb30 install the same context table. Slot 0 calls the destructor through 00c3cbb0. The four CCodaObjectList members start at +1ch, +30h, +44h and +58h. |
| 00c3df10 | Confirmation chain for the EAX factory is 00c3eba0, 00c4e2a0 and 00c52840. The first matches all 14 bytes of the SDK support test. The last already has its CCodaEAX::Create name. |
| 012b5be0 | The base mixer-limiter table uses 00c3f090 for deletion and 00c3f000 for Reset. Both derived tables share Reset. |
| 012b5d40 | The MMX table invokes 00c3f690 and uses 00c5c050 and 00c5c070 in slots 2 and 3. |
| 012b5de0 | The SSE2 table invokes 00c3f7d0 and uses 00c5d510 and 00c5d490 in slots 3 and 8. Its destructor spelling is inferred from this table and the MMX destructor. |

Carry 01214fa0, 01214fa8, 01214fb3 and 01214fbe with 00c3d7d0. Carry 01215060 with 00c3df10. The descriptive libpk names and inferred SSE2 destructor have no independently established PDB or RTTI names.

## Sound resource identity

The earlier PKCSoundLoop label at 00c37930 described only its voice handling. The resource lifetime and package 03 callbacks identify CSoundResource as the same object. At 00c2a404 the factory allocates 14h bytes after a miss on the registry's +38h list. It moves the allocation to ECX at 00c2a420 and calls 00c37770 at 00c2a422. The constructor sets the owner at +0, voice at +4 to -1 and key at +8, clears the peak at +0ch and the reference count at +10h, and inserts the original pointer into the owner's list at 00c37795. The factory increments its +10h count at 00c2a42b.

The reset and update visitors at 00c2a450 and 00c2a460 pass the same item pointer directly to 00c377a0 and 00c37840. The former is CSoundResource::ResetPeak in package 03. At 00c2a605 the release routine decrements the same +10h reference count. It passes the unadjusted pointer at 00c2a60c to 00c37930. The destructor checks the voice at +4, invokes manager slot 22 when needed and removes that same pointer through +38h list slot 8 at 00c3795f. The +38h offset is on the owner. There is no offset between the resource and the voice receiver.

Keep the CSharedEntry constructor model and the release callers coordinated with this resource spelling when applying the decision. No additional owners are claimed.

## Later evidence in this run

The counts above describe the original screening. The following LEFT entries have newer evidence. Use the listed folder for each current disposition.

- 00c3a110  CXD_C8_InstanceLifetime_1 (proposal only).

## Cleanup dependencies

- 01214310 follows 00c347b0 under the assignment ledger. Carry it with the parent and check its existing unwind association.
- 01215120 follows 00c3ebb0 under the assignment ledger. Carry it with the parent and check its existing unwind association.
- 01215260 follows 00c3f970 under the assignment ledger. Carry it with the parent and check its existing unwind association.

These cleanup entries have no independent decision or verified move.

## Additional address references

- 00c33400  `_CODA_GetCaps@4`  
  sdk:vendor signature. ApiGlobal 71 matches 23 bytes with the caps address 0139c988. The 00c1c1a0 caller passes one output pointer, irrespective of the unused ECX in the current model.
- 00c33470  `_CODA_GetPlatformDefaults@4`  
  sdk:vendor signature. ApiGlobal 81 matches 14 bytes and calls SAL_GetPlatformDefaults at 00c3e260.
- 00c334d0  `_CODA_Create@8`  
  sdk:vendor signature. ApiGlobal 88 matches all 32 bytes after relocations to the CODA instance 0143bb58 and CCodaContext::Create at 00c3dfd0.
- 00c33590  `_CODA_GetOutputConfig@8`  
  sdk:vendor signature. ApiGlobal 98 matches all 47 bytes after the two 0143bb5c references and calls to GetOutputConfig 00c3ea60 and GetSpeakerSeparation 00c3ea80.
- 00c33600  `_CODA_SetCoordinateSystem@4`  
  sdk:vendor signature. ApiGlobal 106 tail-calls CCodaContext::SetCoords at 00c3d310 on CODA at 0143bb58. The native setter selects the Z-axis sign.
- 00c336a0  `_CODA_Process@0`  
  sdk:vendor signature. ApiGlobal 126 tail-calls the named CCodaContext::Process at 00c3d470 with CODA at 0143bb58.
- 00c33810  `_CODA_ListenerCreate@0`  
  sdk:vendor signature. ApiListener 15 targets 00c3dcd0, the listener factory feeding the 00c1c700 caller. All ten bytes match after the CODA address and CreateListener displacement.
- 00c33820  `_CODA_ListenerRelease@4`  
  sdk:vendor signature. ApiListener 17 names the wrapper for ReleaseListener. The retail version tail-calls 00c3d660 without the SDK validation. The 00c1c230 caller releases the listener and environment separately.
- 00c338c0  `_CODA_ListenerSetPosition@8`  
  sdk:vendor signature. ApiListener 23 passes a listener and position to SetPosition. The caller 00c1c280 supplies the position and 00c40450 receives its vector after copying.
- 00c33920  `_CODA_ListenerSetOrientation@12`  
  sdk:vendor signature. ApiListener 27 uses the two vectors supplied by 00c1c280. The wrapper copies each and calls 00c404f0 with both.
- 00c33990  `_CODA_EnvironmentRelease@4`  
  sdk:vendor signature. ApiEnvironment 9 calls CCodaContext::ReleaseEnvironment. The native thunk goes to 00c3d6a0, which returns the environment to the pool used by 00c3dde0.
- 00c33dc0  `_CODA_3DSourceCreate@4`  
  sdk:vendor signature. Api3DSource 39 validates flags and dispatches to Create3DSource at 00c3db80. Native mask fe0fc000h distinguishes the 3D path. The returned handle is consumed by 00c271f0.
- 00c33f20  `_CODA_3DSourceSetDistanceCallback@12`  
  sdk:vendor signature. Api3DSource 45 calls SetDistanceCallback. Retail checks Is3D and forwards the callback and data to 00c417a0, storing +1d0h and +1d4h and marking commit bit 40000h.
- 00c34630  `?DecodeAdpcmToPcm@@YIJPAUCAudioFormat@@PBXPAXK@Z`  
  one-source:00c1e300 sound loader. Keep the existing fastcall self. The 00c1e300 path checks codec 1, expands Xbox ADPCM into the destination and updates the PCM format.
- 00c35990  `_CODA_SourceSetBuffer@8`  
  sdk:vendor signature. ApiSource 33 has a source and buffer argument. The retail success arm calls 00c43e20, with the error path writing to 0143bb58.
- 00c359e0  `_CODA_SourceCreateQueue@16`  
  sdk:vendor signature. ApiSource 35 forwards the source, capacity, callback and data word to 00c43ec0. The caller is 00c49820.
- 00c35b10  `_CODA_SourceSetPitch@8`  
  sdk:vendor signature. ApiSource 49 identifies the float setter. The current _New_c35b10@8 calls 00c42fe0, and the caller at 00c271f0 already labels this operation SetSourcePitch.
- 00c35b30  `_CODA_SourceSetLevelEnvelope@8`  
  sdk:vendor signature. ApiSource 51 dispatches to the envelope setter at 00c43000, whose 218 bytes match CodaSource section 77. The input is the six-float record.
- 00c35c30  `_CODA_SourceStop@12`  
  sdk:vendor signature. ApiSource 67 checks the play-state mask and dispatches to 00c43980. The two stack words after the source form the signed 64-bit reference time.
- 00c35c50  `_CODA_SourceReleaseEnvelopes@12`  
  sdk:vendor signature. ApiSource 69 branches between Stop and ReleaseEnvelopes. Retail reaches the same two methods at 00c43980 and 00c43370.
- 00c35ca0  `_CODA_SourceIsPlaying@4`  
  sdk:vendor signature. ApiSource 73 tests play status. The 00c49470 caller already binds this exact spelling and the self checks bits 217h at +10h.
- 00c35d50  `_CODA_SourceReleaseQueue@4`  
  sdk:vendor signature. ApiSource 89 dispatches to ReleaseQueue and clears the source buffer. Retail calls 00c43810 and tail-jumps to 00c43e20 with a null buffer.
- 00c35ea0  `?Get2D@CCodaSource@@QBEPAVCCoda2DSource@@XZ`  
  sdk:vendor signature. CodaContext 84 matches 17 of 18 bytes. The Is3D call moves from SDK slot 11 to retail slot 1. Returns this when false and null otherwise, as in CCodaSource.h.
- 00c35ec0  `_CODA_2DSourceCreate@4`  
  sdk:vendor signature. Api2DSource 7 validates caps and creates a 2D source. Retail uses mask fff8c000h and calls 00c3da60. The 00c49820 caller retains the returned source.
- 00c36090  `_CODA_BufferRelease@4`  
  sdk:vendor signature. ApiBuffer 13 calls CodaReleaseBuffer. Native 00c36095 directly calls 00c3cde0 and pops the single stdcall argument.
- 00c3c360  `_CodaMalloc`  
  sdk:vendor signature. Memory 4 matches all 12 bytes after relocation to CODA_MemAlloc at 0139c97c. Retain the current C self and align its callers.
- 00c3c370  `_CodaFree`  
  sdk:vendor signature. Memory 6 matches all 12 bytes after relocation to CODA_MemFree at 0139c980. Retain the current C self and align its callers.
- 00c3c390  `?DefMemFree@@YGXPAX@Z`  
  sdk:vendor signature. Memory 10 is the file-local default free callback. All 14 bytes match after the free call relocation to 00bfea14.
- 00c3cde0  `?CodaReleaseBuffer@@YAXPAVCSalBuffer@@@Z`  
  sdk:vendor signature. Global 64 matches 58 of 59 bytes after relocation. The virtual release offset changes from 28h to 4. The global CODA_Buffers at 0143bc00 uses Remove 00c3c9e0 and AddFree 00c3ca00.
- 00c3d090  `?SetError@CCodaContext@@QAEXH@Z`  
  sdk:vendor signature. CodaContext 96 references CODA_Error 0143bb48 twice. The native implementation preserves the first error and calls the registered callback. The 00c35e30 caller already binds this spelling.
- 00c3d160  `?Release@CCodaContext@@UAEXXZ`  
  sdk:vendor signature. CodaContext 110 identifies the release method. Native tears down the four lists and their backing arrays. The CCodaContext destructor at 00c3cb30 calls this before the list destructors.
- 00c3d310  `?SetCoords@CCodaContext@@QAEXW4CCOORDINATES@@@Z`  
  sdk:vendor signature. CodaContext 118 selects between the same -1 and +1 constants at 0122dee0 and 0122ded8 as retail. The CODA_SetCoordinateSystem thunk at 00c33600 reaches this method.
- 00c3d610  `?ReleaseSource@CCodaContext@@QAEXPAVCCodaSource@@@Z`  
  sdk:vendor signature. CodaContext 137 uses Remove at 00c3c9e0 and AddFree at 00c3ca00. The source-release API 00c35980 and the existing typed binder agree on the source argument.
- 00c3d660  `?ReleaseListener@CCodaContext@@QAEXPAVCCodaListener@@@Z`  
  sdk:vendor signature. CodaContext 139 uses the same Remove and AddFree as native. ListenerCreate at 00c3dcd0 releases a failed listener here. API 00c33820 forwards a listener.
- 00c3d6a0  `?ReleaseEnvironment@CCodaContext@@QAEXPAVCCodaEnvironment@@@Z`  
  sdk:vendor signature. CodaContext 141 removes and recycles an environment. Native factory 00c3dde0 and API 00c33990 both release that object here.
- 00c3e260  `_SAL_GetPlatformDefaults`  
  sdk:vendor signature. SALApiWin32 3 matches all 45 bytes after three caps relocations to 0139c9b8, 0139c9d0 and 0139c9f4. The API at 00c33470 calls this cdecl function.
- 00c3ea80  `?GetSpeakerSeparation@CSalPlatform@@QBEHXZ`  
  sdk:vendor signature. SalPlatform 93 matches the three-byte stub. ApiGlobal 98 identifies this precise address as the second call in GetOutputConfig 00c33590.
- 00c3efa0  `??0CSalMixerLimiter@@QAE@XZ`  
  sdk:vendor signature. SalPlatform 176 identifies the constructor with a CSalMixer base, limiter table and limiter elements. Native installs 012b5be0 and constructs six limiters at +c34h. Caller 00c3f9d0 already uses this name.
- 00c3f030  `??1CSalMixerLimiter@@UAE@XZ`  
  sdk:vendor signature. SalPlatform 181 identifies the virtual destructor. Native tears down the six limiters at +c34h through 00c592c0 and the mixer base through 00c57ef0. Slot 0 at 012b5be0 reaches it via 00c3f090.
- 00c3f680  `??1CSalMixerLimiterMMX@@UAE@XZ`  
  sdk:vendor signature. SalPlatform 193 names the MMX destructor. Retail 012b5d40 slot 0 points to 00c3f690 which invokes this tail jump to 00c3f030. Slots 2 and 3 use the MMX routines at 00c5c050 and 00c5c070.
- 00c3f7f0  `??1CSalMixerLimiterSSE2@@UAE@XZ`  
  one-source:SalPlatform.obj SSE2 table and MMX sibling. SalPlatform 202 names the SSE2 table. Native 012b5de0 uses SSE2 slots 3 and 8 at 00c5d510 and 00c5d490. Slot 0 at 00c3f7d0 calls the tail jump to 00c3f030. The derived destructor name follows the MMX counterpart.
