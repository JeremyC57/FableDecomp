# CXD_D9_ReverbDspEngine_1

Base: 3b356798ad9b1737b955d991ab0833c20c99e1a0

Decisions only for group CVtable_012bf0c8. The tracker reports seven stand-ins and one split_unknown. No files staged, header claims or tracker moves.

## Evidence

The GameCODA 2.10 CODAApi.lib member ReverbDspEngine.obj identifies all seven functions by length and every byte outside COFF relocations. The constructor and destructor each relocate to the same table. Its five SDK slot relocations agree with the five entries read from the executable. The field layout matches rebuild/include/engine/CReverbDspEngine.h.

| Address | Proposed symbol | Evidence |
| --- | --- | --- |
| 00c77410 | `?StartFading@CReverbDspEngine@@AAEXXZ` | ReverbDspEngine.obj matches all 19 bytes outside 0 relocation fields. Sets the 512-sample fade timer and resets its index. |
| 00c77430 | `?StopFading@CReverbDspEngine@@AAEXXZ` | ReverbDspEngine.obj matches all 14 bytes outside 0 relocation fields. Clears the fade flag and marks both counters inactive. |
| 00c77440 | `??0CReverbDspEngine@@QAE@XZ` | ReverbDspEngine.obj matches all 38 bytes outside 2 relocation fields. The SDK constructor relocates to the processor base and the engine table. Retail installs 012bf0c8. |
| 00c77470 | `?DestroyParameterBuffers@CReverbDspEngine@@IAEXXZ` | ReverbDspEngine.obj matches all 42 bytes outside 1 relocation fields. Frees the parameter storage and clears all three buffer pointers. |
| 00c774a0 | `?Commit@CReverbDspEngine@@UAEXPAX_N@Z` | ReverbDspEngine.obj matches all 67 bytes outside 0 relocation fields. Slot 1 of 012bf0c8 copies the incoming parameters. |
| 00c774f0 | `?Process@CReverbDspEngine@@UAE_NPAX_NPAPAXI@Z` | ReverbDspEngine.obj matches all 160 bytes outside 0 relocation fields. Slot 2 of 012bf0c8 consumes the queued parameters and calls ProcessReverb. |
| 00c775a0 | `??1CReverbDspEngine@@UAE@XZ` | ReverbDspEngine.obj matches all 54 bytes outside 3 relocation fields. The destructor frees the parameter storage and calls the base destructor. |
| 012bf0c8 | `??_7CReverbDspEngine@@6B@` | Constructor 00c77440 and destructor 00c775a0 install this table. Its five slots are deletion at 00c77650, Commit at 00c774a0, Process at 00c774f0, Clear at 00c77590 and a pure call at 00bfea08. The SDK table has this order. |

## Routing

The pending decision check passed all eight names together with four independent voice decisions. The reservation check places 00c77650 in parked D4_shared_deleting_dtor. This is slot zero of 012bf0c8 and the only caller that still binds the destructor as ?Dtor_00c775a0@T@@QAEXXZ. Removing that alias requires a change to the parked caller. The unit stays together. The SDK table has no retail RTTI descriptor, so the coordinator also needs to resolve the renamed table under the vftable gate.

The existing class header provides Commit, Process and a virtual destructor. A future port also needs the constructor, private StartFading and StopFading, and protected DestroyParameterBuffers. Keep the SDK pointer, access and integer types in the decision lines. The virtual table and the base destructors are coupled to the same rename.
