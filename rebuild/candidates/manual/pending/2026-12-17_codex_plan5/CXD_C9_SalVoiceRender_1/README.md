# CXD_C9_SalVoiceRender_1

Base: a78fbce8c929168eb02719513df3b2e7774babb8

These 15 decisions cover the GameCODA voice controls, CPU probe and renderer destructors. No file, header or tracker moves are claimed. Orders 146, 160 and 1245 also contain mixer helpers. The MMX helper belongs with its own mixer caller, and the SSE2 ramp already belongs to CX_C9_AudioStreams_4.

## Identifications

Comparisons use the release objects in GameCODA 2.10 CODAApi.lib. A relocation field is masked only when the original COFF object carries a relocation at that offset. The six tiny jump bodies are identified by their individual construction branches, deleting destructors and base classes. A five-byte jump with its displacement masked would give no evidence of the class.

| Address | Proposed symbol | Evidence |
| --- | --- | --- |
| 00c52e40 | `?Initialize@CSalCpuInfo@@CAXXZ` | Caller 00c3f9d0 uses the SDK static initializer before selecting an instruction set. This is the CPU probe also called from 00c6b3a0. Retail and the SDK differ in size. |
| 00c554e0 | `??1CSalRenderPanDelaySSE2@@UAE@XZ` | CSalRenderPanDelaySSE2.h identifies the implicit destructor, called by deleting destructor 00c554c0. It jumps directly to the base destructor at 00c6cac0. |
| 00c55510 | `??1CSalRenderPanSSE2@@UAE@XZ` | CSalRenderPanSSE2.h identifies the implicit destructor, called by deleting destructor 00c554f0. It jumps directly to the base destructor at 00c6da30. |
| 00c55540 | `??1CSalRenderDisableSSE2@@UAE@XZ` | CSalRenderDisableSSE2.h identifies the implicit destructor, called by deleting destructor 00c55520. It jumps directly to the base destructor at 00c6e780. |
| 00c55570 | `??1CSalRenderPanDelayMMX@@UAE@XZ` | CSalRenderPanDelayMMX.h identifies the implicit destructor, called by deleting destructor 00c55550. It jumps directly to the base destructor at 00c6cac0. |
| 00c555a0 | `??1CSalRenderPanMMX@@UAE@XZ` | CSalRenderPanMMX.h identifies the implicit destructor, called by deleting destructor 00c55580. It jumps directly to the base destructor at 00c6da30. |
| 00c555d0 | `??1CSalRenderDisableMMX@@UAE@XZ` | CSalRenderDisableMMX.h identifies the implicit destructor, called by deleting destructor 00c555b0. It jumps directly to the base destructor at 00c6e780. |
| 00c59890 | `?CalcPitchLFO@CSalBaseVoice@@IAEXPBU_CPITCHLFO@@@Z` | SalBaseVoice.obj matches all 161 bytes outside one relocation field. Caller 00c5acb0 and CSalBaseVoice.h agree on CalcPitchLFO. |
| 00c59960 | `?PanToGains@CSalBaseVoice@@KAXMAAM0@Z` | CSalBaseVoice.h and the left and right gain references passed at 00c5ca60 identify PanToGains. This is a signature identification, without an exact byte match. |
| 00c59b00 | `?TimeToFrames@CSalBaseVoice@@KAHM@Z` | SalBaseVoice.obj matches all 155 bytes outside 10 relocation fields. Use the existing home and 00c5a9d0 binding. The old global alias remains at 00c59c20. |
| 00c59c60 | `?UpdatePitchLFO@CSalBaseVoice@@IAEXPBU_CPITCHLFO@@@Z` | All 210 bytes match outside eight COFF relocation fields. Both CSalBaseVoice.h and caller 00c5acb0 identify the protected method taking a const CPITCHLFO pointer. |
| 00c59d80 | `?CalcExpDelta@CSalBaseVoice@@KAMMM@Z` | SalBaseVoice.obj matches all 94 bytes outside 5 relocation fields. Caller 00c5acb0 and CSalBaseVoice.h identify the two-float static helper used at 00c5a480. |
| 00c59de0 | `?CalcPitchDelta@CSalBaseVoice@@KAMMMM@Z` | SalBaseVoice.obj matches all 64 bytes outside 4 relocation fields. Caller 00c5acb0 and CSalBaseVoice.h identify the three-float static helper used at 00c5a700. |
| 00c5c130 | `?sal_levelToGain@SalSw2DVoice@@YAMH@Z` | All 109 bytes match outside two COFF relocation fields. The helper is static in 00c5ca60. A descriptive module qualifier distinguishes this copy from 00c54ae0. |
| 00c5d2e0 | `?sse2MixFloat@@YAXPBMPAH@Z` | All 141 bytes match, with no relocations. The CSalMixerLimiterSSE2 overload at 00c5d490 passes float samples and the integer mix buffer. |

## Verification and dependencies

The pending check accepted all 15 names against 35 ledger entries. Pipeline5 returned 12 A, one R and two H. The reservation check covered 51 candidate homes, callers and includers after checking for additional uses of the old names. Six deleting destructor callers are parked in D4. All 15 proposed homes are free.

- CX_C9_AudioStreams_4 owns 00c5a700, which still calls both SecondsToMixBlocks and OctaveRampStep, and 00c5d490, which calls AddFloat128BlockSSE2. Reconcile those callers after that kit lands. Also carry the existing TimeToFrames caller 00c5bd00.
- PanToGains and the local sal_levelToGain share caller 00c5ca60. The latter is a static definition in that source. Check both its inlined uses and the closed binding to 00c54ae0 before changing the table.
- The CPU probe has a DetectCpu caller at 00c55270 with six constructor and eight unwind includers. Additional probes call it at 00c6b3a0, 00c6b490 and 00c6b5d0. Preserve the initialization guard in CSalCpuInfo.h.
- The six deleting destructors named in the evidence table are held by the shared deleting destructor group. Their aliases are misleading. The scalar destructor at each target already has a documented class in its shared header. Retain the implicit form and check for pick-any emissions before replacing any strong definition.
