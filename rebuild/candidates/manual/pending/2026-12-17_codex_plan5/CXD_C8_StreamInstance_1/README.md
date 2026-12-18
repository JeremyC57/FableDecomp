# CXD_C8_StreamInstance_1

Base: a78fbce8c929168eb02719513df3b2e7774babb8

28 descriptive decisions for the music player, manager, request and stream instances. No source edits, header claims, builds or measured moves. The pending check passed against 92 ledger lines including the sound parameters and LHA decisions. All 28 symbols demangle as intended. The kit reservation check passed. The wider scan of 64 addresses identified two other producers and three parked dependencies. LEFT.tsv includes the dependent cleanup records. Each proposed name has evidence in DECISIONS.tsv.

## Identity and signatures

The retail executable (SHA-1 39fd416ba23a91a89713ec80c789f57ddb22e2c8) contains the file strings at 012b4728 and 012b542c. CInstanceManager owns two 180h-byte streams at +18h. Their constructor is 00c39130 and their destructor is 00c38b20. They share the five mailbox channels and the state at +f8h. Keep the existing CInstanceStopMailbox::Receive spelling in both the 00c38af0 source and test. The landed test also models a pointer return. Recheck that test when changing the outer helper to the void Stop used by both callers.

The 60h-byte object created at 00c37c90 by the event registry is different. Its destructor 00c37da0 installs 012b5370, releases entries and dismantles a tree. The old binder at 00c2baf0 uses CInstance for this object too. Resolve the emitter type with CX_C8_EventScripts_1 before any change to this destructor. Do not give both destructors one symbol.

The player class follows rebuild/include/libpk/CSoundSystemOwner.h. At 012b2a74 retail slots 0, 1 and 2 point to 00c162c0, 00c161a0 and 00c15cd0. The base interface LHA::CMusicSystem has Play in slot 1 in both Ego_r TPI 62bb2 and FableWin TPI 70ade. The argument records reference const unsigned short (12be and 1590, underlying 0021) and const LHA::CMusicPlayOptions (62ba7 and 70ad3, class records 62b97 and 70ac3). This establishes the interface signature. No PDB / RTTI name found for the private implementation. Insufficient naming evidence to treat the concrete symbols as proven.

At 00c161a0 the options fields in ghidra_out/struct_layouts_egor.tsv explain all six transfers. FadeOut becomes the float argument to Assign. The request holds FadeIn converted to float, the wide name, SeekType, SeekOffset, LoopCount and BalanceGain. Its 1ch-byte lifetime is visible again at manager +320h. Both unwind paths 01211ca9 and 01213b0a jump to 00c162a0, which jumps to the string destructor after adjusting this by four. At 00c38cd0 use the pointer and field types from this call chain. The old narrow string declaration in 00c2d260 conflicts with the wide assignment through 00c484b0. The system +5ch file manager and the reader parameters at the head of the manager pass through Open at 00c484b0 to SOpenArgs at 00c47f10 and then to CPKDecompressedStream at 00c62920. The shared declarations in libpk/PKCFileManager.h and libpk/PKCBufferedReader.h resolve those types.

PKCBufferedReaderParams holds the three unsigned words copied from CInitialiseMusicOptions at 00c16050 in granularity, back, front order. Verify the proposed disk-block parameter and shared layout on port. At 00c38870 the second frame parameter is the user data supplied by 00c628c0 in cases 3 and 4 of 00c47f10. The start reply length comes from 00c628a0 via IAudioStream slot 1 GetLength in libpk/IAudioStream.h. Only +174h and +170h contribute to the position fraction. The manager returns them as outputs 1 and 3 at 00c2d420 and the caller divides them at 00c15d50.

## Coordination

- P2 owns caller 00c15b00 and P1 owns 00c2d1e0. Deleting wrappers 00c16280, 00c162c0 and 00c2bea0 are parked D4. No decision targets these five rows.
- Coordinate LHA music slots 2 to 12, especially 00c15cd0, 00c15d50 and 00c15ea0. AudioStorage also touches the wide string at 00c161a0. Coordinate 00c38d60 with CXD_D9_CodaStreams_1. CXD_C8_InstanceLifetime_1 takes precedence on the instance lifetime and typed channels after the CASyncDecoder landing. Apply its constructor and mailbox decisions before these manager calls. Retain this kit’s manager signatures and SetScale. Coordinate 00c2d2f0 with the other 00c38850 caller in P1, resolve the 00c2baf0 emitter alias before naming 00c38b20, and coordinate the frame gain call in 00c38d60 with P3. P5C_RD_1 already landed its 00c2d520 source.
- The pending checker rejected 00c2d5e0 because 01213b22 repeats its current self spelling. This is an unwind record in the truth lane. Resolve that pair before any Assign respell. The other unwind entries follow the parent under a fresh compiler proof and need no independent symbol decisions.

## Additional address references

- 00c15aa0  `?StopAll@CSoundPlayer@@QAEXXZ`  
  one-source:00c08a80. Under the audio lock, calls 00c2d2d0 on the manager at +8 if present. That method fades everything at time zero and starts idle instances.
- 00c15c00  `?UpdatePitch@CSoundPlayer@@QAEXXZ`  
  one-source:00c15ea0. Slot 4 SetGlobalPitch calls this helper after updating +14h. It submits that value and the PitchSendFaders word at +0eh to 00c0b130.
- 00c15c70  `?Update@CSoundPlayer@@QAEXXZ`  
  one-source:00c2d490. Under the lock, calls CInstanceManager::Update on the manager at +8.
- 00c16130  `??1CSoundPlayer@@UAE@XZ`  
  one-source:libpk/CSoundSystemOwner.h. Shared virtual destructor. Restores 012b2a74, destroys the manager at +8 via 00c2d3b0 and restores the base table. Called by slot 0 at 00c162c0.
- 00c2d160  `?StartIdleInstances@CInstanceManager@@QAE_NXZ`  
  string:0x012B4728 ".\CInstanceManager.cpp". Walks both instances, starts idle ones at 00c38a20 and returns whether both are finished. Retain the landed self.
- 00c2d210  `?FadeOutAll@CInstanceManager@@QAEXM@Z`  
  string:0x012B4728 ".\CInstanceManager.cpp". Clears the pending request, then targets zero at +138h of each busy instance over the supplied float time.
- 00c2d2d0  `?StopAll@CInstanceManager@@QAEXXZ`  
  one-source:00c15aa0. The +8 manager immediately calls FadeOutAll with zero and then StartIdleInstances. Separate from Update at 00c2d490.
- 00c2d3b0  `??1CInstanceManager@@QAE@XZ`  
  one-source:00c16130. The +8 manager fades out immediately, destroys its pending request and destroys the two 180h-byte instances with 00c38b20.
- 00c38830  `?IsFinished@CInstance@@QBE_NXZ`  
  one-source:00c2d160. Retail compares state at +f8h to 6. StartIdleInstances checks this for both instances to compute the return flag.
- 00c38840  `?IsIdle@CInstance@@QBE_NXZ`  
  one-source:00c2d160. Retail tests state at +f8h for zero. The const predicate selects instances for Start and for assignment at 00c2d5e0.
- 00c38880  `?GetPosition@CInstance@@QBEJXZ`  
  one-source:00c15d50. Reads +174h, updated on each frame at 00c38ac0. First output of 00c2d420, the numerator of the playback fraction in GetEngineStatus.
- 00c38890  `?GetLength@CInstance@@QBEJXZ`  
  one-source:00c15d50. Reads +170h, initialized from the start message at 00c38a40. Third output of 00c2d420, the denominator of the playback fraction.
- 00c388a0  `?CheckFrameStreamer@CInstance@@QAEJXZ`  
  string:0x012B542C ".\CInstance.cpp". Lines 8 and 9 assert on a missing streamer and invalid state. 00c38d60 calls this in state 2.
- 00c38a40  `?Query@CInstance@@QAE_NPA_NPAUSStreamFormat@@@Z`  
  one-source:00c38d60. Receives start and format messages at +ac and +40h. The optional pair feeds the channels and rate parameters of 00c49820.
- 00c38b10  `?Final@CInstance@@QAEXXZ`  
  one-source:00c38d60. The state machine calls this finalization helper. Retail receives through CInstanceFinalMailbox at +0ch, call 00c38b18.
- 00c2d1a0  `??0SThemeRequest@@QAE@XZ`  
  one-source:00c161a0 and 00c2d2f0. Initializes the 1ch-byte request on Play's stack and at manager +320h, constructing the string at +4 and setting gain at +18h to one. UseInstance at 00c2d260 names the request.
