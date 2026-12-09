# Landing nfb30_calc (2026-12-09, account A, agent NFB30)

Four rows; closes the binder part of debt D-NFB29-1. 0x00C72E00 `?ApplySound@CAudioSource@@...` -> `?CalcParams@CSalOpenALVoice@@AAEXPBVCCodaSource@@_J@Z`
and 0x00C72C40 `?QueueNextBuffer@CAudioSource@@...` -> `?UpdateQueue@CSalOpenALVoice@@AAEHABVCCodaBufferQueue@@_J_N@Z`; their callers 0x00C72FE0
PlayQueue and 0x00C73050 Update keep their selves and drop the row-local binder. Both new bodies are the SDK 2.10 instruction sequences bounded to
the row length (475 bytes 179 of 179 instructions; 186 bytes 71 of 71; 0 structural differences); basis `one-source:gamecoda-sdk`.
- No header change: the rows use B's existing opt-ins on engine/CSalOpenALVoice.h. Table: 2 deletes (the stand-in spellings; census: outside the
  run rows they occur only in comments), 2 adds. No tracker move.
- 0x00C72E00 now reaches the platform object through B's engine/CSalOpenAL.h (`g_OpenAL`, `ALGetProcAddress`, both already bound by B's 0x00C71870).
Debt that stays: ten callee spellings remain stand-ins through row-local binders; 0x00C73050 still reads the source through row-local layouts (D-NFB30-1).
Audit note (F-NFB29-1): NFB30 re-ran the SDK compare bounded to the row length for all 34 landed `body differs` rows; no verdict changed.
