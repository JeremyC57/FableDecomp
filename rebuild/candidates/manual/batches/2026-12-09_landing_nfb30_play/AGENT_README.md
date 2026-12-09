# run play (agent NFB30, 2026-12-09): ?SourcePlay@CSalOpenAL with its three callers, fully on the header platform (4 rows)

**Needs at landing:** HEADERS/engine/CSalOpenAL.h (B's header; against main after landing nfb30_pause: 46 lines added, 0 removed or changed;
two new default-off macros `FABLE_RETAIL_CSALOPENAL_SOURCEPLAY_INLINE` and `FABLE_RETAIL_CSALOPENAL_SOURCE_INLINES`), TABLE_CHANGES 1 delete
+ 1 add, relabel 1, DESCRIPTIVE_NAMES 1 (new line: 0x00C575F0 has none), self_symbols by the lander (0x00C575F0 and 0x00C57D80 have no line
today). No catalog or T3 change; HAND_TABLE_CHANGES is empty. EXPECTED_MOVES: 0x00C575F0 agree_unverified -> agree_descriptive.
**Base:** built and gated on wt_BEH69 (main 3174c50683) stacked on runs calc and pause; both are on main now, and this run needs them
there (row 0x00C73050 starts from calc's text, the header from pause's). See the base note at the top of evidence/GATES.txt.

| row | self (old -> new) | change |
|---|---|---|
| 0x00C575F0 | `?SourcePlay@CAudioContext@@QAEXK@Z` -> `?SourcePlay@CSalOpenAL@@QAEXI@Z` | self onto engine/CSalOpenAL.h (m_pSourcePlay +0x6C through GetALProcAddress) |
| 0x00C57D80 | `?UnlockChunk@CVtable_012b8ed4@@UAEXPAX@Z` (unchanged) | platform calls through g_OpenAL: header inline GetSourceI, out-of-line SourcePlay; row-local CAudioContext model gone |
| 0x00C72800 | `?SetPlayCursor@CSalOpenALVoice@@UAEXI@Z` (unchanged) | the same: header inlines GetSourceI / SourceRewind, out-of-line SourcePlay; `CSalOpenAL& context = GetOpenAL();` keeps the reference-local shape |
| 0x00C73050 | `?Update@CSalOpenALVoice@@UAEIPAVCCodaSource@@_J@Z` (unchanged) | the same: header inlines GetSourceI / SourceUnqueueBuffers / SourcePlay (expanded once, called out of line once under `/d2inlT145`); the `void* proc` shape note is void |

After the run 0x00C575F0 has one name, and these three callers no longer use the stand-in platform object at all.

## Why the callers moved whole
The verifier refuses a row that binds one retail address under two spellings (RELOC_IDENTITY: 0x0143BDB0 as g_AudioContext and g_OpenAL,
0x00C4D740 as GetProcAddress@CAudioContext and ALGetProcAddress@CSalOpenAL). A first cut that moved only the SourcePlay call failed that
check on all three callers, so every platform member each caller uses moved onto the header in this run.

## Names (one source: inferred, not proven)
- `?SourcePlay@CSalOpenAL@@QAEXI@Z`: SDK 2.10 SalOpenALVoice.obj inline COMDAT with retail's instruction sequence (75 bytes both, 27 / 27,
  0 structural, 1 layout-only; bounded); the SDK bodies of SetPlayCursor and Update relocate to it where retail calls 0x00C575F0
  (evidence/SDK_RELOCS.txt). callers.py: 0x00C57E61, 0x00C728AA, 0x00C73283 are the only retail call sites. Basis one-source:gamecoda-sdk.
- Header inline names `GetSourceI`, `SourceRewind`, `SourceUnqueueBuffers` are the SDK symbols of SalOpenAL*.obj
  (`?GetSourceI@CSalOpenAL@@QAEXIHPAH@Z`, `?SourceRewind@CSalOpenAL@@QAEXI@Z`, `?SourceUnqueueBuffers@CSalOpenAL@@QAEXIIPAI@Z`); the
  callers' bodies stay byte-equal with them expanded. They name no retail address in this run (pk NOADDR): retail's out-of-line copies
  0x00C575A0 / 0x00C725B0 / 0x00C576E0 keep their stand-in selves (debt D-NFB30-3).

## Header (B's engine/CSalOpenAL.h; add-only, default off; tell account B)
- `FABLE_RETAIL_CSALOPENAL_SOURCEPLAY_INLINE` (needs SOURCE_PLAY_PAUSE): SourcePlay becomes the SDK inline body instead of a declaration
  (row 0x00C73050 only; the pause run's declaration line is wrapped in `#ifdef ... #else ... #endif`, not changed).
- `FABLE_RETAIL_CSALOPENAL_SOURCE_INLINES` (needs SOURCE_PLAY_PAUSE; laid out only in the branch where B's
  `FABLE_RETAIL_CSALOPENAL_QUEUE_API_PASS31` is off): inline GetSourceI / SourceRewind / SourceUnqueueBuffers and their entry-point slots
  `m_pGetSourceI` +0x68, `m_pSourceRewind` +0x84, `m_pSourceUnqueueBuffers` +0x90 in place of opaque bytes. Defining it together with
  QUEUE_API_PASS31 does not compile (the slots are not laid out there): say so to B; widening it means wrapping B's `Opaque090` line.
No macro is retired. Proof: logs/ppid.txt (19 includers `same`), evidence/B_ROWS_REGRADE.txt (16 of 16 PASS).
The five other rows landed by nfb30_calc / nfb30_pause (0x00C72E00, 0x00C72C40, 0x00C72FE0, 0x00C72560, 0x00C727B0) were regraded at their
landed text under this run's header in a sandbox root: 5 of 5 PASS ns and strict (evidence/LANDED_NFB30_ROWS_REGRADE.txt; my run rows are
byte-equal to main's landed files).

## Tables
- Census before the delete (evidence/CENSUS.txt is a wide grep; most hits are the slot field name `pfnSourcePlay` or an unused
  declaration in a row-local struct). A binding needs a relocation to 0x00C575F0, and the retail scan finds three call sites, all in run
  rows. 0x00C72A40 declares `PlaySource(...) // 0x00C575F0` on its row-local model and never calls it. No witness to move.
- The three callers no longer reference `?g_AudioContext@@3UCAudioContext@@A` / `?GetProcAddress@CAudioContext@@QAEPAXPBD@Z`; those lines
  have other witnesses (0x00C72AF0, 0x00C558A0): nothing to delete.

## Landing caution
As in run pause: all four rows reach engine/CSalOpenAL.h through engine/CSalOpenALVoice.h (the header includes by same-directory lookup;
a direct include of an overlay copy makes cl spin). For 0x00C57D80, which is not a voice member, that include is there for this reason only.

## Not clean / inferred
- One-source names (the SDK). Tests are the HEAD standalone tests, unchanged, PASS; the test of 0x00C575F0 still spells its local model
  `CAudioContext::SourcePlay`.
- 0x00C73050 still reads the source and its queue through row-local layouts (D-NFB30-1).
- 0x00C57D80's self stays a stand-in class name (CVtable_012b8ed4; tracker `standin`): not in scope.

## Gates
evidence/GATES.txt.
