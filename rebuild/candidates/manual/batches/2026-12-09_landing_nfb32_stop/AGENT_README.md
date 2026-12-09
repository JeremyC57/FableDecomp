# run stop (agent NFB32, 2026-12-09): SourceStop and its one caller onto ?...@CSalOpenAL (2 rows)

**Needs at landing:** HEADERS/engine/CSalOpenAL.h (B's header; +24 lines v main 314484b834, 0 removed or changed; two new default-off
macros, `FABLE_RETAIL_CSALOPENAL_SOURCE_STOP` and `FABLE_RETAIL_CSALOPENAL_DELETESOURCES_INLINE`), TABLE_CHANGES (1 delete + 1 add),
relabel 1, DESCRIPTIVE_NAMES 1 (replaces the row's `style` line), self_symbols by the lander. HAND_TABLE_CHANGES, CATALOG_CHANGES,
T3_PULL and EXPECTED_MOVES are empty.
**Base:** wt_BEH69 = main 314484b834, no stack. Later NFB32 runs that touch the header stack on this one.

| row | self (old -> new) | change |
|---|---|---|
| 0x00C57640 | `?SourceStop@CAudioContext@@QAEXK@Z` -> `?SourceStop@CSalOpenAL@@QAEXI@Z` | member of engine/CSalOpenAL.h; m_pSourceStop +0x7C, "alSourceStop" 0x012B8E84 |
| 0x00C579C0 | `?ReleaseBuffer@CVtable_012b8ed4@@UAEXXZ` (unchanged) | caller port: g_OpenAL, out-of-line SourceStop, header inlines SourceI / DeleteSources / DeleteBuffers; row-local CAudioContext / g_AudioContext / CCodaObjectBase models gone (shared headers) |

After the run 0x00C57640 has one name (the stand-in table line is deleted; its only binder was 0x00C579C0).

## Name (one source: inferred, not proven)
`one-source:gamecoda-sdk` (evidence/SDKCMP.txt, bounded to 75 bytes): 27 / 27 instructions, 0 structural, 1 layout-only. Discriminator
among the same-shape siblings (SourcePlay / SourcePause / SourceRewind): the pushed string "alSourceStop" and the slot +0x7C.

## Header (B's engine/CSalOpenAL.h; add-only, default off). Two macros in one run: stated against RN-NFB31-2
- `FABLE_RETAIL_CSALOPENAL_SOURCE_STOP` (needs SOURCE_PLAY_PAUSE + SOURCE_INLINES): declares SourceStop; names the slot m_pSourceStop
  +0x7C by splitting `Opaque078[0x0c]` (a line NFB30 added, wrapped `#ifdef ... #else <unchanged> #endif`).
- `FABLE_RETAIL_CSALOPENAL_DELETESOURCES_INLINE` (needs SOURCE_PARAMS): the SDK header inline body of DeleteSources for the TU that
  expands it in line (0x00C579C0); wraps NFB31's declaration line, which stays the default for row 0x00C57500. The second macro is
  needed because the caller moves whole (it expands DeleteSources in line; pk EQ against retail 0x00C57500).
Neither wraps a line B wrote. Proof: logs/ppid.txt (41 includers `same`; control: the run rows DIFF), evidence/B_ROWS_REGRADE.txt
(38 of 38 landed row includers PASS ns and strict in a sandbox root, no overlay). Macro path: PASS26 + CALCPARAMS_PASS31 on,
PLAYQUEUE_PASS31 / QUEUE_API_PASS31 off (F-NFB31-5).

## Not clean / inferred
- One-source name (the SDK). `m_pSourceStop` is a descriptive member name.
- 0x00C579C0 keeps its stand-in class `CVtable_012b8ed4` (row-local model of the streaming buffer; its field types went from
  unsigned long to unsigned int to match the header members: same bytes). Its free call keeps the landed spelling `_CodaFree`
  (0x00C3C370 has eleven tabled spellings: not this run's).
- The row still binds ?ALGetProcAddress@CSalOpenAL at 0x00C4D740 beside the stand-in spelling other rows use (both tabled; run gpa).
- Tests are the HEAD standalone tests, unchanged, PASS; they still spell their local model `CAudioContext` (D-NFB31-2).

## Gates
evidence/GATES.txt.
