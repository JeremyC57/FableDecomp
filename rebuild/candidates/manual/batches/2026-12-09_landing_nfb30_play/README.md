# Landing nfb30_play (2026-12-09, account A, agent NFB30)

Four rows, the second slice of the CSalOpenAL platform class cut: 0x00C575F0 `?SourcePlay@CAudioContext@@QAEXK@Z` -> `?SourcePlay@CSalOpenAL@@QAEXI@Z`
(SDK 2.10 body is the same instruction sequence bounded to the row: 75 bytes, 27 of 27 instructions; basis `one-source:gamecoda-sdk`) and its three
callers 0x00C57D80, 0x00C72800 SetPlayCursor and 0x00C73050 Update, selves unchanged: each now reaches the platform object only through
engine/CSalOpenAL.h (g_OpenAL); their row-local CAudioContext / g_AudioContext models are gone. The callers move whole because the verifier
rejects one address bound under two spellings in a row.
- Header: engine/CSalOpenAL.h (B's), add-only (46 lines added, none removed), two new default-off macros:
  `FABLE_RETAIL_CSALOPENAL_SOURCEPLAY_INLINE` (SourcePlay as the SDK inline body) and `FABLE_RETAIL_CSALOPENAL_SOURCE_INLINES` (inline
  GetSourceI / SourceRewind / SourceUnqueueBuffers and their slots +0x68 / +0x84 / +0x90; laid out only where B's QUEUE_API_PASS31 is off,
  the two do not compile together). PPID.txt; the agent regraded 16 landed includers (six of B's) and the five calc / pause rows read-only: PASS.
- Table: 1 delete, 1 add (same target and witness). Tracker: 0x00C575F0 agree_unverified -> agree_descriptive.
Debt D-NFB30-3: the three header inline names bind no retail address yet; retail's out-of-line copies 0x00C575A0 / 0x00C725B0 / 0x00C576E0
keep stand-in selves.
