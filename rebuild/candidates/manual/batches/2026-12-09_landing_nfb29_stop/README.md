# Landing nfb29_stop (2026-12-09, account A, agent NFB29)

One row: 0x00C727B0 `?SetPositionB@CAudioSource@@UAE_NKK@Z` -> `?Stop@CSalOpenALVoice@@UAE_N_J@Z`, slot 11 of `??_7CSalOpenALVoice` 0x012BEE40. The self moves onto engine/CSalOpenALVoice.h (existing opt-in
FABLE_RETAIL_CSALOPENALVOICE_SLOT_OVERRIDES; no header change). The SDK 2.10 body has the same instruction sequence (20 instructions, 65 bytes, 1 layout-only difference); basis
`one-source:gamecoda-sdk`. The row-local OpenAL platform model and its callee spellings stay until the CSalOpenAL platform cut (F-NFB28-1).
Tracker: agree_unverified -> agree_descriptive (new descriptive_names line).
