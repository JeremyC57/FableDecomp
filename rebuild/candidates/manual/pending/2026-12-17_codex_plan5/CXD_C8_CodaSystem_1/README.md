# CXD_C8_CodaSystem_1

Base: a17c4c1ee74502dfe9523d6d7b2827b94b5d895c

## Scope

The source lifetime, platform setup and related CODA methods cover 36 records. The pending validator accepted 32 decisions against 281 ledger lines. They cover 21 split_unknown and eleven standin records. The reservation check returned RESERVED_OK. Four more standin cleanups inherit their parent's spelling under RP-1. No staged changes or header claims.

## Vendor and retail evidence

Section numbers in DECISIONS.tsv refer to Release objects in the GameCODA 2.10 CODAApi.lib archive. A byte match compares the section contents with the start of the retail method after excluding each four-byte COFF relocation. The ten exact comparisons are 00c3e520, 00c3ea60, 00c3eb60, 00c404a0, 00c404f0, 00c40860, 00c40880, 00c408a0, 00c40920 and 00c44580. The callback pair, HF reference and two voice counters differ only at the documented displacements. Remaining vendor names depend on caller, field or control-flow evidence, since these sections differ between versions.

The 2D source constructor at 00c44580 resolves the base constructor relocation to 00c42d60 and the derived table to 012b7b88. Constructor 00c3d970 uses the same base and installs 012b5ab0. The context constructs source arrays at strides 1bch and 1dch, passing distinct destructors 00c3d0d0 and 00c3d0e0. Both jump to 00c3cf40. The two deleting bodies at 00c3d8b0 and 00c3d910 test the array and delete masks 2 and 1 and have the corresponding reverse-walk stride and element destructor. The vector deleting forms follow the actual array behavior and the SDK definitions. The locally emitted scalar labels do not determine the form.

The callback and payload fields at +80h and +84h correspond to +88h and +8ch in the SDK. The getter and setter shift together. The HF setter's parameter and dirty fields have the same shift. In the platform voice counters both virtual calls use offsets 10h and 14h in retail where the SDK uses 34h and 38h. No other differences occur in these five methods.

## Retail platform differences

The platform constructor installs 012b5bc0. In SalPlatform section 208 the import and context setup references identify Create. The two calls at 00c3fe35 and 00c3feb7 line up with CreateHw and CreateSw. The SDK returns int from those two internal creation helpers. The retail checks use AL at 00c3fe40 and 00c3febc and the branches return bool. The parent still returns a status code. The three processing calls at 00c3d4d9, 00c3d582 and 00c3d5d9 agree with the SDK CodaContext Process relocation sequence and engine/CSalPlatform.h.

The +180h and +184h output fields distinguish the primary and reverb streams. The branch at 00c3fb45 calls 00c3ee10 which constructs both through 00c57780 and 00c573e0. These are CSalOutputOpenAL and CSalOutputOpenALReverb in the related output decisions. The opt-in declaration in engine/CSalPlatform.h and the caller at 00c3f9d0 still call this CreateSwBufferedDirectSound. Correct that label together with the caller and header before applying. The other backend at 00c3ec80 has a different constructor pair.

The configuration loop at 00c3f710 reads a COUTPUTCONFIG from the object at +188h. The attempt writes the platform's +1b8h configuration and +1bch channel count. The retry chooses a lower configuration. Those two helpers and CreateSwOpenAL are descriptive names. The VC71 declaration probe reproduced all five private signatures for these helpers, CreateHw and CreateSw.

## Application boundary

The receiver at 00c42dd0 is in CodaSources. Its local callback type must be coordinated with the SDK callback and unsigned payload at 00c3d2d0 and 00c3d440. The source factories, hardware helpers, shared platform header and OpenAL constructors overlap active proposals. This package makes no caller or guard changes.

The RP-1 cleanup at 01215100 inherits 00c3e640, 01215160 and 0121516b inherit 00c3ee10, and 012152f0 inherits 00c42d60.

## Additional address references

- 00c3d290  `?GetReferenceTime@CCodaContext@@QAE_JXZ`  
  sdk:vendor signature. GameCODA CodaContext section 112. The context holds its platform at +4. The target reads the performance counter, subtracts the platform timerStart at +190h and returns a 64-bit interval, or zero without a platform. See engine/CSalPlatform.h.
- 00c3d2f0  `?SetHFReference@CCodaContext@@QAEXI@Z`  
  sdk:vendor signature. GameCODA CodaContext section 116. The setter changes +88h and dirties +a4h. The three differing bytes in the 31-byte SDK section are exactly the field offsets, 90h to 88h twice and ach to a4h once.
- 00c3e760  `?ReadyToProcess@CSalPlatform@@QAE_NXZ`  
  sdk:vendor signature. GameCODA SalPlatform section 84. The retail Process calls at 00c3d4d9 and 00c3d5f3 bracket the frame loop. SDK CodaContext::Process has matching ReadyToProcess relocations. The target checks readiness on the active output streams.
- 00c3e800  `?ProcessXtc@CSalPlatform@@QAEXXZ`  
  sdk:vendor signature. GameCODA SalPlatform section 87. Retail Process calls at 00c3d582 in the same position as the SDK ProcessXtc relocation. The target acts on the two mixer channels when the platform processing flag permits it.
- 00c3e890  `?ProcessOutput@CSalPlatform@@QAEHXZ`  
  sdk:vendor signature. GameCODA SalPlatform section 89. Retail Process calls at 00c3d5d9 after the XTC path. Both SDK Process and engine/CSalPlatform.h identify this stage. The target sends the mixed buffers to the output stream.
- 00c3eaa0  `?IncPlayingVoices@CSalPlatform@@QAEXPBVCSalVoice@@@Z`  
  sdk:vendor signature. GameCODA SalPlatform section 97. The three playing-voice counters match the 84-byte SDK routine. Only the two voice query offsets differ, 34h to 10h and 38h to 14h. Both agree with the decrement sibling at 00c3eb00.
- 00c3eb00  `?DecPlayingVoices@CSalPlatform@@QAEXPBVCSalVoice@@@Z`  
  sdk:vendor signature. GameCODA SalPlatform section 99. The same three counters are decremented on voice release at 00c43570. The 84-byte SDK routine differs only at the same two voice queries as the increment sibling at 00c3eaa0.
- 00c3ec30  `?CreateHw@CSalPlatform@@AAE_NPBU_CRESOURCEDESC@@PBUCPLATFORMDESC@@@Z`  
  one-source:00c3fd20 platform setup and SDK SalPlatform CreateHw. SalPlatform section 208 has a CreateHw relocation at the retail call 00c3fe35. The result is compared through AL at 00c3fe40. The target writes the hardware pointer at +1d4h and clears it on failure. Preserve the retail bool return.
- 00c3f110  `?TrySWOutputConfig@CSalPlatform@@AAE_NW4COUTPUTCONFIG@@@Z`  
  one-source:00c3f710 SetSWOutputConfig and engine/CSalPlatform.h. The loop at 00c3f728 tests AL and retries on failure. This records COUTPUTCONFIG at +1b8h, chooses two, four or six channels at +1bch and reconfigures both streams.
- 00c3f280  `?GetFallbackOutputConfig@CSalPlatform@@AAE?AW4COUTPUTCONFIG@@W42@@Z`  
  one-source:00c3f710 retry loop and engine/CSalPlatform.h. The caller passes the rejected configuration at 00c3f734. The next candidates step through 128, 64, 8 and 4, with zero terminating the retry loop.
- 00c3fd20  `?Create@CSalPlatform@@QAEHPBU_CRESOURCEDESC@@PBUCPLATFORMDESC@@@Z`  
  sdk:vendor signature. GameCODA SalPlatform section 208. Relocations for QueryPerformanceFrequency and QueryPerformanceCounter match imports 0143fe04 and 0143fe00. The CreateHw and CreateSw calls reach 00c3ec30 and 00c3f9d0. This returns zero or a negative status.
