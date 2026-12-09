# run srcv (agent NFB22, 2026-12-09): SalSw wave -- 0x00C5B030 ConvertSampleRate with its one caller (cut min(00c5b030))

HAND_TABLE_CHANGES is empty. No T3 line is set aside. Independent of run flipb (no shared row or table line); either order.

2 rows, both ACCEPT; no header change; tests unchanged. Base: wt_BEH69 = main at 77221f97a0. orig/ and head/payload.json equal main
(0x00C5B480's orig is the flipa row).

| row | old self | new self | grade (ns / strict) |
|---|---|---|---|
| 0x00C5B030 | `?Resample@CSoftwareVoice@@QAEXPAVCAudioRingBuffer@@0KK@Z` | `?ConvertSampleRate@CSalSwBaseVoice@@AAEXAAVCSalSwBuffer@@0II@Z` | RELOCATION_MATCH PASS / PASS |
| 0x00C5B480 | `?ProcessSamples@CSalSwBaseVoice@@AAEIPAVCCodaSource@@_NI@Z` | unchanged (binder port) | RELOCATION_MATCH PASS / PASS |

- **Name:** the SDK object SalSwBaseVoice.obj defines the private `ConvertSampleRate(CSalSwBuffer&, CSalSwBuffer&, unsigned, unsigned)`; its one
  caller is the SDK ProcessSamples, as retail's one caller is 0x00C5B480 with the two static buffers. DESCRIPTIVE_NAMES line, basis
  one-source:gamecoda-sdk; it REPLACES the style line of `?Resample@CSoftwareVoice`.
- **Sources:** 0x00C5B030 on engine/CSalSwBaseVoice.h (m_uiSrcRate / m_uiSrcCount), buffers through the CSalSwBuffer.h inline accessors.
  0x00C5B480 calls `ConvertSampleRate(m_ProcessBuffer, m_FormatBuffer, frames, channel)`; its CSoftwareVoice / CAudioRingBuffer stand-in
  declarations and the pointer casts are gone.
- **Cut (R-NFB4-2):** 0x00C5B030 has one code reference (0x00C5B480) and one binding (witness 0x00C5B480); no .rdata reference.
- **Tables:** SELF_SYMBOLS 2; TABLE_CHANGES 1 delete (`?Resample@CSoftwareVoice... 00c5b030`) + 1 add (`?ConvertSampleRate... 00c5b030`, witness
  00c5b480; the pair is new at main); relabel 1 (CSalSwBaseVoice::ConvertSampleRate); EXPECTED_MOVES none (00c5b030 stays agree_descriptive).
- **Gates (evidence/):** grades head / new / after ns + strict; relsym 0 problems; pk against main 0 NEQ (NOADDR inline accessors only);
  witness control 2 of 2, derive 0 missing; tracker (fresh before, descriptive line applied) no move; purity genuine; passchk unchanged
  tests; lcrest PASS.
