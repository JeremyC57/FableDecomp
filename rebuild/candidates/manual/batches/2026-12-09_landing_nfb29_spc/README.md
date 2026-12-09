# Landing nfb29_spc (2026-12-09, account A, agent NFB29)

One row: 0x00C72800 `?Rewind@CAudioSource@@UAEXJ@Z` -> `?SetPlayCursor@CSalOpenALVoice@@UAEXI@Z`, slot 14 of `??_7CSalOpenALVoice` 0x012BEE40. The self moves onto engine/CSalOpenALVoice.h (existing opt-in
FABLE_RETAIL_CSALOPENALVOICE_SLOT_OVERRIDES; no header change). The SDK 2.10 body has the same instruction sequence (58 instructions, 179 bytes, 3 layout-only differences); basis
`one-source:gamecoda-sdk`. The row-local OpenAL platform model and its callee spellings stay until the CSalOpenAL platform cut (F-NFB28-1).
No tracker move (descriptive_names line replaced by address).
