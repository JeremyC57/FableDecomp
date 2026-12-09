# Landing nfb30_pause (2026-12-09, account A, agent NFB30)

Two rows, the first slice of the CSalOpenAL platform class cut: 0x00C72560 `?SourcePause@CAudioContext@@QAEXK@Z` -> `?SourcePause@CSalOpenAL@@QAEXI@Z`
and its only caller 0x00C727B0 `?Stop@CSalOpenALVoice@@UAE_N_J@Z` (self unchanged; ported onto g_OpenAL, row-local CAudioContext model gone).
The SDK 2.10 body is the same instruction sequence bounded to the row length (75 bytes, 27 of 27 instructions); basis `one-source:gamecoda-sdk`.
- Header: engine/CSalOpenAL.h (B's), add-only (24 lines added, none removed), new default-off macro `FABLE_RETAIL_CSALOPENAL_SOURCE_PLAY_PAUSE`:
  declares SourcePlay / SourcePause and names the entry-point slots m_pSourcePlay (+0x6C) and m_pSourcePause (+0x74) inside B's layout by
  wrapping B's opaque lines in #ifdef / #else. PPID.txt: every landed includer preprocesses the same; the agent regraded 16 landed includers
  (six of B's) read-only in a sandbox root, 16 of 16 PASS.
- Table: 1 delete, 1 add (same target and witness). No tracker move.
Finding for the rest of the cut: the verifier rejects a row that binds one retail address under two spellings, so every platform member a
row uses must move in the same run.
