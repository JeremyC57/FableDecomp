# run flipa (agent NFB22, 2026-12-09): SalSw wave step 03, sub-run 2a -- the two CSalSwBaseVoice binder ports onto the SDK statics (R-NFB2-2)

**HAND_TABLE_CHANGES is not empty: one `rewitness` line (out-of-run witness 0x00C5A2A0), see Tables.** No T3 line is set aside.

2 rows, both ACCEPT. Selves unchanged, no header change, tests unchanged.
- **Grades:** RELOCATION_MATCH PASS non-strict and strict, at HEAD, new, and in the after sandbox (evidence/GRADE_*).
- Built on wt_BEH69 at 17df27b49b; orig/ and head/payload.json equal main (cmp at hand-back; lcrest stale stage OK).

| row | self (unchanged) | port |
|---|---|---|
| 0x00C5AF50 | `?ProcessSilence@CSalSwBaseVoice@@AAEXI@Z` | the stand-in global `g_mixRing` -> the private static `CSalSwBaseVoice::m_ProcessBuffer` (0x0143BF68) |
| 0x00C5B480 | `?ProcessSamples@CSalSwBaseVoice@@AAEIPAVCCodaSource@@_NI@Z` | `g_mixRing` / `g_monoRing` -> `m_ProcessBuffer` / `m_FormatBuffer` (0x0143BF68 / 0x0143BF88) |

## Source
- Both rows were already CSalSwBaseVoice members on engine/CSalSwBaseVoice.h (NFB4 voice0). The row-local `CAudioRingBuffer` layout view and the
  `extern g_mixRing / g_monoRing` are gone: the statics are read through engine/CSalSwBuffer.h's inline accessors (GetWriteBuffer,
  GetReadBuffer, GetBuffer, GetNumObjects, GetNumValid, GetObjectSize) and the SDK methods already bound by the bufdef run (Add / Remove /
  ZeroChannel / Invalidate). The accessors reproduce retail's load order unchanged; no layout cast was needed.
- 0x00C5B480 still calls the converter through its landed stand-in self `?Resample@CSoftwareVoice@@QAEXPAVCAudioRingBuffer@@0KK@Z`
  (0x00C5B030), so `CAudioRingBuffer` survives as a forward declaration and the two statics are passed through a pointer cast. That cut
  (min(00c5b030)) is a later step.

## Cut (R-NFB4-2)
- Selves unchanged, so no caller or binder moves (B's 0x00C5B7C0 calls both; untouched).
- 0x0143BF68 / 0x0143BF88 each keep the two spellings they have at main (`{g_mixRing, m_ProcessBuffer}`, `{g_monoRing, m_FormatBuffer}`); this
  run moves two referencers from the stand-in to the SDK spelling and widens nothing. The remaining stand-in referencers are 0x00C5A2A0,
  0x00C5A5B0 and 0x00C5B1A0 (+ its funclets), sub-run 2b.
- The eight rows that only declare `extern CAudioRingBuffer g_mixRing;` without using it (0x00C59C60, 0x00C59C20, 0x00C5A480, 0x00C59890,
  0x00C5C2D0, 0x00C5B030, 0x00C5BD00, 0x00C5A3C0) emit no such symbol: cosmetic, flag F-NFB22-1.

## Tables
- **SELF_SYMBOLS:** 2, spellings unchanged.
- **TABLE_CHANGES:** none. `?m_ProcessBuffer@CSalSwBaseVoice@@0VCSalSwBuffer@@A 0143bf68` and `?m_FormatBuffer@...@1... 0143bf88` are already bound
  (run stat); an add would repeat a (symbol, target) pair.
- **HAND_TABLE_CHANGES:** `rewitness ?g_mixRing@@3VCAudioRingBuffer@@A 0143bf68 00c5af50 -> 00c5a2a0`. The line's witness 0x00C5AF50 stops emitting the
  stand-in; 0x00C5A2A0's HEAD object still does (evidence/REWITNESS_g_mixRing_00c5a2a0.txt). This is the only table line the re-witness control
  would trip on: the other lines witnessed by the two rows (Resample 00c5b030, ZeroChannel 00c5cfd0 <- 00c5b480) are still emitted.
  `?g_monoRing 0143bf88` is witnessed by 0x00C5A5B0 (untouched).
- **relabel / DESCRIPTIVE_NAMES / T3_PULL / CATALOG_CHANGES / EXPECTED_MOVES:** none (the two descriptive lines of the selves stay as they are).

## Gates (evidence/)
- **relsym:** 2 objects, 0 problems (RELSYM.txt).
- **pk against main + the run** (PK_MAIN_RUN.txt, pk_new_*.tsv): 0 NEQ. The gained copies are NOADDR inline pick-any accessors only
  (GetNumObjects / GetWriteBuffer / GetBuffer of CSalSwBuffer); the HEAD-only `?ReadPointer@CAudioRingBuffer@@QBEPAEXZ` copy disappears.
- **Witness:** control 2 of 2 table lines reproduced; derive 0 missing, 0 add lines (WITNESS_summary.txt, PAIRS.tsv).
- **Tracker** (fresh before at 17df27b49b): no move (TRACKER_MOVES.txt is empty).
- **After sandbox:** 2/2 RELOCATION_MATCH PASS both modes.
- **purity:** genuine / genuine. **passchk:** tests unchanged, each prints its catalog PassPattern.
- **land_check:** pre stops at the claim stage only; lcrest PASS (holds, results, stale).
