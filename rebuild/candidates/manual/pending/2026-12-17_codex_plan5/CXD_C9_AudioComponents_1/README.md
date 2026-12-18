# CXD_C9_AudioComponents_1

Base: f164ee5f526d2c3d801e06e6e454160f281e231c

Decisions only. No source or header changes, build, gate result or tracker credit.

Use GameCODA 2.10 CODAApi.lib for the SDK names. Exact library spellings and descriptive inferences are distinguished in the decision table. No library data is included. COFF comparisons mask relocation fields only. For each inference record the required descriptive note “no PDB / RTTI name found; insufficient naming evidence” at port time.

## Coordination

Keep both limiter rows together. Defer 00c5c090 until CX_D9_GameCODAMath_1 has landed. The two movement aliases at 00c61ca0 and 00c62400 currently collide at HEAD. Port them together with 00c623f0 and all callers, including 00c62440. Reconcile both CPKArray unwind owners with the 00c44f80 hold. Keep 00c3c5f0 with the combined counter decisions at 00c3c590 and 00c3c5d0. Recheck shared CCodaSource, EAX and OpenAL callers on the landing base. Check the existing DirectShow header before changing the implicit destructor. Leave all source edits to the owning producers.

## Evidence

- **00c3c5f0**  `?DecRefCount@CCodaRefCountedObject@@QAEXXZ`  
  The constructor at 00c3c590 sets the count at +0c to zero. This method reverses 00c3c5d0, guarding against underflow. CCodaSource::SetBuffer calls it at 00c43e83. The SDK counter uses offset zero in isolation. Use the retail combined base with 012b5860.

- **00c51a20**  `?ProcessChanges@CCodaEAX@@AAEXPAU_CHANGES@@PAUEAXSOURCE_tag@@@Z`  
  GameCODA 2.10 CodaEAX.obj gives ProcessChanges with _CHANGES and EAXSOURCE_tag. Create calls it at 00c52969 and the two earlier paths call it at 00c51eef and 00c51f3f. QueueCommit lacks the SDK parameter model.

- **00c52840**  `?Create@CCodaEAX@@QAEHXZ`  
  CodaEAX.obj identifies the Create entry. Its listener and ProcessChanges path to 00c51a20 distinguishes it from the index buffer alias at the 00c3df83 call. Keep the existing definition.

- **00c58740**  `?MixFrameDiscreteQuad@CSalMixer@@QAEXPBFQBG@Z`  
  The mixer at 00c5c360 calls this four-channel short-sample path at 00c5c6e9. The SDK has the float Quad name and the short Stereo parameter pair. This overload is inferred from both and the four slot-3 mix calls.

- **00c595a0**  `??_GCSalLimiter@@UAEPAXI@Z`  
  SalLimiter.obj matches all 31 bytes outside two relocation fields. Several classes have the same deletion sequence. Both 00c59570 and the destructor itself write 012b8f64, whose first slot leads here.

- **00c5a480**  `?CalcLevelEnvelope@CSalSwBaseVoice@@IAE_NPBU_CLEVELENVELOPE@@_N@Z`  
  SalSwBaseVoice.obj matches 118 bytes with 12 relocation bytes masked. The call at 00c5ae58 supplies the envelope and update flag, matching the SDK protected member.

- **00c5c090**  `?MixFrameFade@CSalMixerLimiterMMX@@UAEXPBFPAHGF@Z`  
  SalMixerMMX.obj supplies the virtual signature. Slot 9 at 012b5d64 in the limiter MMX table calls mmxMixFade at 00c5bef0 on 16-sample blocks. Wait for CX_D9_GameCODAMath_1 to land, then recheck its edited caller.

- **00c5c980**  `?SpeakerIdToChannel@CSalSw2DVoice@@CA?AW4ChanId@@W4CSPEAKERID@@@Z`  
  SalSw2DVoice.obj matches 124 bytes with 36 relocation bytes masked. The speaker mapping at 00c5cada and 00c5cb4a returns ChanId and agrees with the private static SDK method.

- **00c61610**  `??0CEAXBuffer@@QAE@PAVCEAXListener@@JJW4EAXVERSION@@PAPAU_CHANGES@@@Z`  
  EAXBuffer.obj identifies the constructor taking a listener, two longs, EAXVERSION and a _CHANGES output. Preserve the self signature. The conflicting caller is 00c42dd0 at 00c42edb.

- **00c61b90**  `??0CPKArray@@QAE@K@Z`  
  At 00c44f3a the emitter constructs its member at +80. It allocates capacity times four bytes, consistent with GetCapacity at 00c61bc0 and GetRandom at 00c61c00. Keep the existing unsigned capacity type.

- **00c61bd0**  `??1CPKArray@@QAE@XZ`  
  The 00c44fca destruction path frees the same storage at +4 via array delete. The cleanup calls at 0121539b and 012153d4 correspond to the two unwind owners 01215392 and 012153cb. Eliminate the CLast alias with all binders.

- **00c61ca0**  `?Reschedule@CAmbientEvent@@QAEXPAVCAmbientEmitter@@@Z`  
  Called at 00c44c1e and 00c44cb8. It calls 00c2d100 on the system clock at +70, writes the next time at +4 and reinserts this event into the emitter list at +20. Distinct from the +8 trigger list.

- **00c620b0**  `?ToC2DVectorF@C2DVectorI@@QAE?AUC2DVectorF@@XZ`  
  The call at 00c46704 converts the two signed coordinates to two separate floats through an eight-byte return buffer. Retain the landed point type and member spelling. The grid model uses a different alias for the same pair.

- **00c623f0**  `?GetSoundSystem@CAmbientTrigger@@QAEPAUCSoundSystem@@PAVCAmbientSource@@@Z`  
  00c62419 passes the trigger in ecx and source on the stack. The helper follows source +0, set +4 and bank +0 to CSoundSystem as in ProcessTriggers at 00c46f90. Schedule uses its +70 clock and GetHandleTable at 00c62440 uses its handle manager.

- **00c62400**  `?Schedule@CAmbientTrigger@@QAEXPAVCAmbientSource@@@Z`  
  Calls at 00c46fcd and 00c470b6 supply a CAmbientSource. The trigger takes the next time via 00c623f0 and 00c2d100, stores it at +4, then reinserts itself in the source list at +8. This is the other home of the same CInitialiser alias.

- **00c715d0**  `?Release@CSalSysMixerCtrl@@QAEXXZ`  
  SalSysMixerCtrl.obj matches 105 bytes outside eight relocation bytes. The +28 flag and saved volume at +98 govern mixerSetControlDetails and mixerClose. The destructor at 00c716c0 jumps here.

- **00c716c0**  `??1CSalSysMixerCtrl@@QAE@XZ`  
  The five-byte SDK destructor shape alone is shared. Its retail destination is the identified mixer Release at 00c715d0. CSalOpenAL destroys this member at 00c56404 and the unwind repeats it at 01216261.

- **00c71f10**  `?UpdatePitchLFO@CSalOpenALVoice@@AAEXPBU_CPITCHLFO@@_J@Z`  
  SalOpenALVoice.obj UpdatePitchLFO has the same 23-byte opening. It clears the 0180 bits at +28 before testing the descriptor. CalcParams calls it at 00c72f4c before CalcPitchLFO. InitPitchLFO is a separate SDK method.

- **00c71f80**  `?CalcPitchLFO@CSalOpenALVoice@@AAEXPBU_CPITCHLFO@@_J@Z`  
  SalOpenALVoice.obj supplies the private method and descriptor plus 64-bit time. CalcParams calls at 00c72f61 after UpdatePitchLFO. This path consumes the pitch flags set by that method.

- **00c8e790**  `__vorbis_pack_comment@8`  
  The vendor proof in the landed row covers 230 bytes. The type-three header, vendor string and comment lengths identify the static routine. Keep its VC7.1 internal stdcall spelling, including the leading source underscore. The ECX optimization does not imply an oggpack_buffer member.

- **00ca85e0**  `??1CBaseOutputPin@@UAE@XZ`  
  The SDK destructor is a five-byte jump with an IMAGE_REL_I386_REL32 relocation to ??1CBasePin@@UAE@XZ. Retail has the same jump to 00ca7c80. Cleanup calls at 01216fa3 and 012170c3 transfer to this jump to CBasePin destruction at 00ca7c80. The base destructor has a pending-address collision with its own cleanup. Resolve that before porting.

- **012b8f64**  `??_7CSalLimiter@@6B@`  
  SalLimiter.obj defines this table and the scalar deleting destructor. Retail installs the table at 00c5957f and 00c595aa and stores the destructor 00c595a0 in slot zero. Update both CLimiter and CVtable aliases together.
