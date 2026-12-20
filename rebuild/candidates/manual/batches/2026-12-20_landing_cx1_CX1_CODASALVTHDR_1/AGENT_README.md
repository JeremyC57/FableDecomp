# CX1_CODASALVTHDR_1: guarded, default-off GameCODA opt-ins on the shared CSalPlatform / CSalOpenAL headers (the native CSalContext and CSalPlatform vftables, the CSalHw virtuals)

CX1 link-first hand kit (header-only kit (no rows), prerequisite of CX1_CODASALVT_1, as CX1_CODALISTCDHDR_1 was of CX1_CODALISTCD_1: CODASALVT_1's unwind funclet rows 0x01216060..0x0121607E (of 0x00C4D000), 0x012150C0..0x012150E9 (of 0x00C3E2A0) and 0x012151C0 (of 0x00C3F380) include their parents' sources, which the header step cannot compile against HEAD headers once the parents use the new opt-ins). Hand-assembled from CX1_CODASALVT_1's header edits (EXTRA_RULES "CSalContext / CSalPlatform vtable precursor": the full-vtable header edit arrives in one edit).

**Rows (0).** .

**Headers.** Three guarded, add-only opt-ins (default off; no includer defines any of the macros):
- engine/CSalPlatform.h FABLE_RETAIL_CSALCONTEXT_VTABLE: the vftables of the native GameCODA fork, CSalContext 0x012B5B80 and CSalPlatform 0x012B5BC0 (8 slots each, no RTTI). Names, access letters and inline / out-of-line form are copied from GameCODA SDK 2.10 CODAApi.lib (SalContext.obj / SalPlatform.obj symbols and COMDAT selections) and the CODAApiDbg.lib CodeView member order:
  - CSalContext: inline `virtual ~CSalContext(){Release();}` (??1CSalContext@@UAE@XZ, pick-any in the SDK); inline `ReleaseBufferStream(CSalBuffer*){}` (U, pick-any, `ret 4`); slot 2 `AllocateHw2DStreamVoice` (U, the fork slot SDK 2.10 lacks; made-up name per EXTRA_RULES "CSalContext slot 2 name"; inline tail call of the SDK's public AllocateHw2DVoice, declared); protected ctor (??0CSalContext@@IAE@XZ, nodup) and `virtual void Release()` (M, nodup); inline `CreateHw2DVoice / CreateHw3DVoice / CreateSw2DVoice / CreateSw3DVoice(){return 0;}` (M, pick-any).
  - CSalPlatform: ctor (??0CSalPlatform@@QAE@XZ, nodup); inline `virtual ~CSalPlatform(){Release();}` (no out-of-line COMDAT in CODAApi.lib: the SDK inlines it into its pick-any ??_GCSalPlatform; the native ??_G 0x00C3F360 calls 0x00C3F380); `virtual void Release()` (U, nodup); the four Create*Voice overrides (M, nodup).
- engine/CSalPlatform.h FABLE_RETAIL_CSALCONTEXT_ALLOCATE (used with the block above, for CX1_CODAALLOC_1; declarations only): the SDK enum SAL_VOICETYPE (CODAApiDbg.lib CodeView LF_ENUM: HW2DVOICE 0, HW3DVOICE 1, SW2DVOICE 2, SW3DVOICE 3), the public AllocateHw3DVoice / AllocateSw2DVoice / AllocateSw3DVoice (the last only where FABLE_RETAIL_PASS22_CCODA3D_CREATE has not declared it) and the private worker AllocateVoice, spelled as CODAApi.lib SalContext.obj defines them (a VC7.1 test unit emits exactly ?AllocateHw3DVoice / ?AllocateSw2DVoice / ?AllocateSw3DVoice@CSalContext@@QAEHPBVCCodaSource@@PAPAVCSalVoice@@@Z and ?AllocateVoice@CSalContext@@AAEHPBVCCodaSource@@AAVCCodaObjectList@@AAH2W4SAL_VOICETYPE@@PAPAVCSalVoice@@@Z). Carried here so CODAALLOC_1 needs no second header-only kit.
- engine/CSalOpenAL.h FABLE_RETAIL_CSALHW_VIRTUALS: CSalHw's first five virtuals after the destructor, pure, in SDK order (CODAApiDbg CodeView: Create, Release, SetCaps, Create2DVoice, Create3DVoice; CODAApi SalOpenAL.obj ??_7CSalHw@@6B@ has __purecall in slots 1-9), with the signatures of the landed CSalOpenAL overrides. CSalPlatform calls them through m_pHw: Release slot 2 (0x00C3E633), Create2DVoice / Create3DVoice slots 4 / 5 (0x00C3EC10 / 0x00C3EC20). Used together with FABLE_RETAIL_CSALOPENAL_CREATE_VOICE (comment in the header).

Probe (CX1_CODASALVT_1's rows on these headers, VC7.1 RTM): every leaf differs from retail in relocation fields only (0x00C4D000, 0x00C3E2A0, 0x00C3E320..0x00C3E380, 0x00C4D1F0, 0x00C3E520, 0x00C3E580, 0x00C3EC10, 0x00C3EC20, 0x00C3F970, 0x00C3EBB0, 0x00C3F360, 0x00C3F380), and the pick-any copies the four ctor / dtor units emit are byte- and relocation-identical across the units (??1 / ??_G of both classes, slots 1, 2, 4-7).

**Gated at ad98352e96: `KIT_CX1_CODASALVTHDR_1_GATES_PASS` (`logs/land_check.log`).**

**No rows.** The proof is step 4b: header equivalence over 104 includers via 5 headers, 0 differ (kit rows only: yes).

**Link items cleared (0).** none (prerequisite of CX1_CODASALVT_1).

**Moves (0).** .

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: guarded, default-off GameCODA opt-ins on the shared CSalPlatform / CSalOpenAL headers (the native CSalContext / CSalPlatform vftables, the CSalHw virtuals), 0 rows, 0 tracker moves (CX1 kit CX1_CODASALVTHDR_1)`
- Body: `Three guarded, default-off opt-ins declare what CX1_CODASALVT_1 and CX1_CODAALLOC_1's rows define and call: the native GameCODA CSalContext and CSalPlatform vftables on engine/CSalPlatform.h (SDK 2.10 names, access and inline form, plus the fork's slot 2) with the SDK voice allocators, and CSalHw's first five SDK virtuals on engine/CSalOpenAL.h; no includer's object changes (4b 104 includers, 0 differ).`
