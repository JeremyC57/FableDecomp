# Landing nfb29_update (2026-12-09, account A, agent NFB29)

One row: 0x00C73050 `?UpdateStream@CAudioSource@@UAEJPAVCAudioObject@@_J@Z` -> `?Update@CSalOpenALVoice@@UAEIPAVCCodaSource@@_J@Z`, slot 9 of `??_7CSalOpenALVoice` 0x012BEE40. The self moves onto engine/CSalOpenALVoice.h (existing opt-in
FABLE_RETAIL_CSALOPENALVOICE_SLOT_OVERRIDES; no header or table change). The SDK 2.10 body is the same instruction sequence (672 bytes both, 225 of 225 instructions, 9 layout-only differences), so the basis is `one-source:gamecoda-sdk`; NFB28 had read it as differing because its compare ran past the row end. Debt D-NFB29-1 as in run pq (callees 0x00C72E00 / 0x00C72C40 through a row-local binder).
The row-local OpenAL platform model and its callee spellings stay until the CSalOpenAL platform cut (F-NFB28-1). No tracker move
(descriptive_names line replaced by address).
