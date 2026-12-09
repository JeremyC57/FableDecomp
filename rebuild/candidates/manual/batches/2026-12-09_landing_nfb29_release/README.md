# Landing nfb29_release (2026-12-09, account A, agent NFB29)

One row: 0x00C72620 `?Stop@CAudioSource@@UAEXXZ` -> `?Release@CSalOpenALVoice@@UAEXXZ`, slot 2 of `??_7CSalOpenALVoice` 0x012BEE40. The self moves onto engine/CSalOpenALVoice.h (existing opt-in
FABLE_RETAIL_CSALOPENALVOICE_SLOT_OVERRIDES; no header or table change). The SDK 2.10 body differs (232 v 385 bytes), so the basis is `slot-position (SDK 2.10 fork; body differs)`.
The row-local OpenAL platform model and its callee spellings stay until the CSalOpenAL platform cut (F-NFB28-1). No tracker move
(descriptive_names line replaced by address).
