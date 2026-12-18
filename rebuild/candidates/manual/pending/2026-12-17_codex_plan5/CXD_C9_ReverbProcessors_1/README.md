# CXD_C9_ReverbProcessors_1

Base: 48e4c0771ecf15f3ddc9fa3602aafd1fa610593f. Decisions only. All 34 proposals passed the pending check against 198 ledger entries with 81 prospective rows. All proposed addresses were free. Six deferred records appear in LEFT.tsv. There are no staged edits or verified moves.

## Identification

I compared the retail functions and tables against the release COFF members in `thirdparty/gc210/CODAApi.lib`. Comparisons ignore four bytes at each relocation and use the relocation names separately to identify calls and stores. Equal instruction shapes alone cannot identify the five-byte allocation thunks or single-store constructors and destructors.

| Retail functions | SDK member | Evidence |
|---|---|---|
| 00c74420, 00c74450, 00c74480 | ReverbDspModule.obj | Constructor, destructor and deleting destructor match at lengths 37, 39 and 63 bytes. Their call sites identify the CReverbFns allocation and free thunks. |
| 00c6a3d0, 00c6a460, 00c6a8b0 | FloatReverbDspEngine.obj | Destroy, CreateComponents and Create match at 58, 364 and 308 bytes. The member offsets agree with the short and long banks in the shared headers. |
| 00c775e0, 00c77770 | ReverbDspEngine.obj and FloatReverbParameterTranslator.obj | The parameter buffer allocator matches at 109 bytes and the translator constructor matches all ten bytes. |
| 00c88a30 | ReverbFns_SSE.obj | The SIMD selection in 00c74360 and table at 012bf1f4 distinguish this single-store constructor. |
| 00c6ac50 | SalSwReverb.obj and SalOpenALReverb.obj | The destructor calls from 00c54110 and 00c71cf0 identify CSalBaseReverb even though the body reduces to the root vptr store. |

The Create and Process bodies at 00c547a0 and 00c547d0 differ from the release members at two and 28 bytes respectively. The 173-byte constructor at 00c6adb0 differs from the SDK constructor and omits the return of this. Those names depend on caller roles, signatures and layout. The decisions include their individual evidence.

## Application boundary

The route report classified 26 proposals H and eight A. Applying these as a group touches the parked callers 00c54780, 00c69680, 00c69a10, 00c6a3b0, 00c6ad90 and 00c75590. Keep those callers outside this handback. Coordinate the CSalBaseReverb cleanup with AudioInterfaces and the OpenAL outputs. Apply the embedded engine names with ReverbDspEngine. Keep T destructor homes separate and resolve the 00c4d1d1 conflict and the out-of-image funclet record before changing the ledger.

## Additional address references

- 00c53ae0  `??_GCReverbConstants@@UAEPAXI@Z`  
  compiler. Slot 0 at 012b89c4. The 31-byte deleting body restores the constants table and conditionally frees the object, as in FloatReverbEngine.obj.
- 00c54090  `??0CSalSwReverb@@QAE@XZ`  
  sdk:GameCODA 2.10 CODAApi.lib SalSwReverb.obj. SalPlatform.obj CreateReverb allocates this class and calls its constructor. The retail call at 00c3e640 constructs the base at 00c6ad70 and the float engine at +0x2f8. The EH body differs from the SDK.
- 00c69870  `??1CFloatReverbConstants@@UAE@XZ`  
  sdk:GameCODA 2.10 CODAApi.lib FloatReverbEngine.obj. The derived constants destructor returns to 012b89c4. It is called from 00c698b0 and by the cleanup of CFloatReverbEngine. The derived table and 44-byte field layout agree with the shared CFloatReverbConstants header.
- 00c698b0  `??_GCFloatReverbConstants@@UAEPAXI@Z`  
  compiler. Slot 0 of 012b9584 calls the derived constants destructor at 00c69870 before conditional deallocation. The SDK defines the same deleting method.
- 00c69930  `??1CFloatShortReverbModule@@UAE@XZ`  
  sdk:GameCODA 2.10 CODAApi.lib FloatReverbDspEngine.obj. The four elements at +4 in the short reverb are destroyed by this method. Each has the 40-byte stride in CFloatShortReverb.h.
- 00c69990  `??1CFloatLongReverbModule@@UAE@XZ`  
  sdk:GameCODA 2.10 CODAApi.lib FloatReverbDspEngine.obj. The two elements at +0x40 in the long reverb use this destructor. CFloatLongReverb.h fixes the stride at 40 bytes.
- 00c6a2e0  `??1CFloatShortReverb@@UAE@XZ`  
  sdk:GameCODA 2.10 CODAApi.lib FloatReverbDspEngine.obj. Four 40-byte modules start at +4, exactly as in CFloatShortReverb.h. The enclosing engine destroys this short bank at +0x94.
- 00c6a340  `??1CFloatLongReverb@@UAE@XZ`  
  sdk:GameCODA 2.10 CODAApi.lib FloatReverbDspEngine.obj. The two modules at +0x40 follow three filters. This matches CFloatLongReverb.h and the long reverb at engine +0x144.
- 00c6a780  `??1CFloatReverbDspEngine@@UAE@XZ`  
  sdk:GameCODA 2.10 CODAApi.lib FloatReverbDspEngine.obj. The 664-byte engine has four reflections at +0x1f8 and the shared CFloatDiffuser at +0x25c. The destructor frees pooled memory and unwinds the banks in reverse field order.
- 00c6ad70  `??0CSalBaseReverb@@QAE@XZ`  
  sdk:GameCODA 2.10 CODAApi.lib SalBaseReverb.obj. The software constructor calls this first. It installs 012b95c4 and initializes the aligned pointer at +0x21c. The base constructor relocation in SalSwReverb.obj names CSalBaseReverb.
- 00c6ae90  `??1CFloatReverbEngine@@QAE@XZ`  
  sdk:GameCODA 2.10 CODAApi.lib FloatReverbEngine.obj. The +0x2f8 member destructor of CSalSwReverb calls Destroy, destroys the embedded CFloatReverbDspEngine and restores the constants base table, matching the three SDK relocations in order.
- 00c6afc0  `??0CFloatReverbEngine@@QAE@XZ`  
  sdk:GameCODA 2.10 CODAApi.lib FloatReverbEngine.obj. The software constructor builds this member at +0x2f8. The translator constructor at 00c77770 and the DSP engine constructor correspond to the two SDK calls. The constants table is 012b9584.
- 00c763c0  `??2CReverbFns@@SAPAXI@Z`  
  sdk:GameCODA 2.10 CODAApi.lib ReverbFns.obj. CreateProcessor at 00c74360 allocates the shared operations table through this five-byte tail jump. The SDK allocation operator takes unsigned int size.
- 00c763d0  `??3CReverbFns@@SAXPAX@Z`  
  sdk:GameCODA 2.10 CODAApi.lib ReverbFns.obj. The destructor at 00c74450 passes the last shared operations table to this five-byte free thunk. ReverbDspModule.obj names the class delete operator directly.
- 012b89c4  `??_7CReverbConstants@@6B@`  
  sdk:GameCODA 2.10 CODAApi.lib FloatReverbEngine.obj. 00c54510 constructs the base constants block before calling CFloatReverbEngine::Create. 00c53ad0 and 00c53ae0 restore the same table. Its only slot precedes the software reverb table.
- 012b89c8  `??_7CSalSwReverb@@6B@`  
  sdk:GameCODA 2.10 CODAApi.lib SalSwReverb.obj. Both software reverb lifetime functions store this eight-slot table. Slot 1 reaches Create at 00c547a0 following the deleting destructor at 00c54780.
- 012b9584  `??_7CFloatReverbConstants@@6B@`  
  sdk:GameCODA 2.10 CODAApi.lib FloatReverbEngine.obj. CFloatReverbDspEngine has CFloatReverbConstants at +0x28. Its constructor and 00c6afc0 install this table. The deleting destructor at 00c698b0 confirms the derived role.
- 012b95c4  `??_7CSalBaseReverb@@6B@`  
  sdk:GameCODA 2.10 CODAApi.lib SalBaseReverb.obj. The base constructor 00c6ad70 installs this eight-slot table. Its last two mixing operations before slot 7 are pure. The software table at 012b89c8 supplies the concrete implementations.
- 012bf050  `??_7CReverbDspProcessor@@6B@`  
  sdk:GameCODA 2.10 CODAApi.lib ReverbDspModule.obj. The SDK constructor and destructor both refer to this processor table. Its sole slot is the deleting destructor at 00c74480.
