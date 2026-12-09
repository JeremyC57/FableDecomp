# Landing nfb29_pq (2026-12-09, account A, agent NFB29)

One row: 0x00C72FE0 `?Update@CAudioSource@@UAEJPAVCAudioObject@@_J@Z` -> `?PlayQueue@CSalOpenALVoice@@UAEIPAVCCodaSource@@_J@Z`, slot 8 of `??_7CSalOpenALVoice` 0x012BEE40. The self moves onto engine/CSalOpenALVoice.h (existing opt-in
FABLE_RETAIL_CSALOPENALVOICE_SLOT_OVERRIDES; no header change). The SDK 2.10 body has the same instruction sequence (50 instructions, 108 bytes, 1 layout-only difference); basis
`one-source:gamecoda-sdk`. The row-local OpenAL platform model and its callee spellings stay until the CSalOpenAL platform cut (F-NFB28-1).
Debt D-NFB29-1: callees 0x00C72E00 / 0x00C72C40 are members of this class still under stand-in names, reached through a row-local binder. No tracker move.
