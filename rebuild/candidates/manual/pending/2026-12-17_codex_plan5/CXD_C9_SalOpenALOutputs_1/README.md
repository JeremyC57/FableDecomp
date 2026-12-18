# CXD_C9_SalOpenALOutputs_1

Base: 8ce7bdabc5f8785d534676a488bbb4ee5a59156b

Decisions only. The 32 names identify the OpenAL driver, reverb, two OpenAL output classes and the platform output objects. No files, headers or tracker moves are claimed. The assigned homes are in orders 1, 207, 422, 425, 432, 436, 1095, 1233, 1235, 1237, 1241, 1246, 1247, 1248 and 1249. The output methods at 00c5e2b0, 00c5ee20, 00c5ee60 and 00c5eeb0 are separate mixer work.

## Evidence

CSalOpenAL is the device wrapper with table 012b8c18. CSalOutputOpenAL and CSalOutputOpenALReverb are descriptive names for the streaming outputs at CSalPlatform offsets +0x180 and +0x184. They use the same slot layout as CSalOutput in CSalOutputKS.h. The 2.10 SDK does not supply the two retail streaming implementations. The virtual factory at 00c55f00 returns a third type, the CSalOpenALReverb signal processor. CSalOpenALReverb.h documents its native allocation and base class.

COFF matches use equal-length release sections with the four-byte relocation fields masked. SDK references with different code or layout establish the API or class and carry no byte-match claim. In particular, the 00c565f0 return type comes from retail. The nonvirtual name UnloadDLL and the private access of QueueFrame are inferred.

| Address | Proposed symbol | Evidence |
| --- | --- | --- |
| 00c55b70 | `?ClearALFunctionPointers@CSalOpenAL@@AAEX_N@Z` | The SDK and retail both conditionally clear AL and EAX entry points using a bool. Retail clears through +0xf4 and has one extra pointer. |
| 00c55c80 | `?ClearFunctionPointers@CSalOpenAL@@AAEXXZ` | Calls 00c55b70 with true and clears the ALC pointers at +8 through +0x28. The SDK member has this same delegation. |
| 00c55cd0 | `??0CSalOpenAL@@QAE@XZ` | Global initializer 01224bc0 calls this constructor. It installs 012b8c18 and clears the AL entry points with 00c55b70. |
| 00c55f00 | `?CreateReverb@CSalOpenAL@@UAEPAVCSalBaseReverb@@XZ` | Slot 6 at 012b8c18 allocates 0x220 bytes and calls 00c71710. The SDK factory returns the CSalBaseReverb base pointer. |
| 00c56370 | `??1CSalOpenAL@@UAE@XZ` | Destructor installs 012b8c18, releases its active context, device and DLL and restores the CCodaObjectBase table. Retail EH differs from the SDK. |
| 00c56420 | `?UnloadDLL@CSalOpenAL@@QAEXXZ` | Nonvirtual reference-counted counterpart of 00c565f0. Final release tears down the device, calls FreeLibrary and clears the resolved functions. Distinct from virtual Release at 00c56490. |
| 00c565f0 | `?LoadDLL@CSalOpenAL@@QAE_N_N@Z` | Called from 00c57460. Loads OpenAL32.dll or wrap_oal.dll and resolves functions. Retail returns a success flag where the newer SDK method returns void. |
| 00c57410 | `??1CSalOutputOpenALReverb@@UAE@XZ` | The companion at +0x184 in 00c3ee10 uses 012b8e20. Destructor restores that table then jumps to the 00c577b0 output destructor. |
| 00c57420 | `?CreateReverbBuffer@CSalOutputOpenALReverb@@UAE_NI@Z` | Override at slot 4 of 012b8e20 routes one channel and the frame sample count to virtual CreateBuffer. The base implementation at 00c572c0 returns false. |
| 00c57460 | `?Create@CSalOutputOpenAL@@UAE_NPBU_GUID@@PAUHWND__@@_N@Z` | Slot 1 of 012b8ed4 calls the OpenAL loader at 00c565f0. Use the three-argument Create signature shared with DirectSound and null outputs. |
| 00c57490 | `?Release@CSalOutputOpenAL@@UAEXXZ` | Slot 2 dispatches to ReleaseBuffer through slot 5, the same operation as the waveOut and null outputs. |
| 00c57780 | `??0CSalOutputOpenAL@@QAE@XZ` | The first output allocated by 00c3ee10 uses table 012b8ed4 and the related 00c573e0 constructor calls this base. It clears the OpenAL source and queue state. |
| 00c577b0 | `??1CSalOutputOpenAL@@UAE@XZ` | Destructor installs 012b8ed4, calls slot 5, and restores the root table. Also reached by the reverb output destructor 00c57410. |
| 00c57800 | `?CreateBuffer@CSalOutputOpenAL@@UAE_NII@Z` | Slot 3 selects the AL format by channel count, allocates the output queue and starts playback. The reverb override 00c57420 calls it with one channel. |
| 00c579c0 | `?ReleaseBuffer@CSalOutputOpenAL@@UAEXXZ` | Slot 5 stops the AL source, detaches the buffer and releases the queue created by 00c57800. Called from the destructor. |
| 00c57af0 | `?FrameIsReady@CSalOutputOpenAL@@UAE_NXZ` | Slot 6 checks queue fullness and the count of processed AL buffers before accepting another frame. |
| 00c57b60 | `?QueueFrame@CSalOutputOpenAL@@AAEXXZ` | Private helper inferred from 00c57d80. Uploads the new PCM block at +4 to the next AL ring buffer and queues that buffer on the source. |
| 00c57d80 | `?FrameUnlock@CSalOutputOpenAL@@UAEXPAX@Z` | Slot 8 unqueues processed AL buffers then calls 00c57b60 to submit the completed frame. |
| 00c5d570 | `??1CSalMutex@@UAE@XZ` | All 17 bytes match outside two relocations. Table 012b8fc8 and DeleteCriticalSection at +4 agree with CSalMutex in CSalOutputKS.h. |
| 00c5d5b0 | `??_GCSalMutex@@UAEPAXI@Z` | Compiler-generated deleting destructor. SalMutex.obj matches all 41 bytes outside three relocations. The sole entry of 012b8fc8 destroys the critical section before flag-controlled deletion. |
| 00c5d700 | `?Process@CSalOutputMM@@AAEXXZ` | The waveOut callback decrements m_nFrameCount at +0x14 inside the critical section at +0x20. CSalOutputMM.h places the mutex at +0x1c and the SDK declares private Process. |
| 00c5d750 | `??0CSalOutputMM@@QAE@XZ` | Caller 00c3f9d0 constructs the waveOut device. This constructor installs 012b8fcc and initializes its mutex member at +0x1c as in CSalOutputMM.h. |
| 00c5e050 | `?SetProperty@CSalKsPin@@QAE_NABU_GUID@@KPAXK@Z` | All 109 bytes match outside the DeviceIoControl relocation. The existing 00c5e0c0 call uses the same CSalKsPin method. |
| 00c5ead0 | `?ReleaseBuffer@CSalOutputKS@@UAEXXZ` | All 241 bytes match outside ten relocations. Slot 5 stops the streaming pin through 00c5e050, joins the worker and frees its packets. |
| 00c5eec0 | `??0CSalOutputNull@@QAE@XZ` | 00c3f9d0 constructs the 0x610-byte null output. It installs 012b9174 and clears the frame limit at +0x604. |
| 00c5eef0 | `??1CSalOutputNull@@UAE@XZ` | The deletion path at 00c5ef40 calls this body. It restores table 012b9174 and invokes ReleaseBuffer through slot 5. |
| 00c71710 | `??0CSalOpenALReverb@@QAE@XZ` | The 00c55f00 factory calls this constructor after allocating 0x220 bytes. It calls CSalBaseReverb at 00c6ad70 and installs 012bedf4, matching CSalOpenALReverb.h. |
| 00c71cf0 | `??1CSalOpenALReverb@@UAE@XZ` | The deleting destructor at 00c71cd0 calls this EAX teardown body with table 012bedf4. CSalOpenALReverb.h declares the virtual destructor. |
| 012b8c18 | `??_7CSalOpenAL@@6B@` | The table installed by 00c55cd0 and 00c56370 contains Create2DVoice and Create3DVoice at slots 4 and 5, documented in CSalOpenAL.h. Slot 6 allocates the reverb. |
| 012b8ed4 | `??_7CSalOutputOpenAL@@6B@` | Ten slots headed by 00c57d60. Slot 1 loads OpenAL, slot 3 sets up its source, and slot 5 releases it. The second output at 012b8e20 overrides slot 4. |
| 012b90d4 | `??_7CSalFile@@6B@` | The shared CSalOutputKS constructor at 00c5ed90 installs this table on the file member. Its only slot is the 00c5ec00 deleting destructor. |
| 012b9174 | `??_7CSalOutputNull@@6B@` | Table installed by 00c5eec0 and 00c5eef0. Its slot 1 is the silent Create at 00c5ee10 and slots 6 through 8 report and advance the frame state. |

## Dependencies

The pending check accepted 32 names against 52 ledger lines. Pipeline5 routed 12 as A and 20 as H. The reservation check covered 57 addresses, including the mixer output neighbors. All 32 proposed homes were free.

- The CSalOpenAL constructor at 00c55cd0 and cleanup at 01216210 are owners in CX_D9_SalPlatform_3. Their own names do not change there. Rebase the constructor port after that kit lands.
- P2 owns 01224bc0 and 0122ae30. P3 owns the derived constructor 00c573e0. Five deleting destructor binders are parked in D4 at 00c565d0, 00c57440, 00c57d60, 00c5ef40 and 00c71cd0. The two CSalPlatform callers 00c3ee10 and 00c3f9d0 are separate work.
- The mutex, null device, waveOut device, OpenAL device and reverb have shared declarations. Model the older output fields and virtual slots from CSalOutputKS.h, CSalOutputNull.h, CSalOutputMM.h, CSalOpenAL.h and CSalOpenALReverb.h. Test the constructor and destructor definitions against other emitted tables before staging. No vftable exception is requested.

## Cleanup dependencies

- 01216230 follows 00c55f00 under the assignment ledger. Carry it with the parent and check its existing unwind association.

These cleanup entries have no independent decision or verified move.
