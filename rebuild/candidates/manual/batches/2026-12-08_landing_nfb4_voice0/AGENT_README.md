# voice0 (NFB4, 2026-12-08): the bounded early-unblock check of ruling R-NFB2-1 -- PASSED. Frees B's 0x00C5B7C0.

Three self respells, no table change, no header change:

| address | old self (stand-in) | new self (GameCODA SDK, one source) | strict | non-strict | test |
|---|---|---|---|---|---|
| 00c5af50 | ?ClearMix@CSoftwareVoice@@QAEXK@Z | ?ProcessSilence@CSalSwBaseVoice@@AAEXI@Z | RELOCATION_MATCH | RELOCATION_MATCH | PASS (landed test, unchanged) |
| 00c5b300 | ?AdvanceBuffer@CSoftwareVoice@@QAEXPAVCAudioObject@@@Z | ?SetNextPlayBuffer@CSalSwBaseVoice@@AAEXPAVCCodaSource@@@Z | RELOCATION_MATCH | RELOCATION_MATCH | PASS (landed test, unchanged) |
| 00c5b480 | ?ProcessSampleBlock@CSoftwareVoice@@QAEKPAVCAudioObject@@_NK@Z | ?ProcessSamples@CSalSwBaseVoice@@AAEIPAVCCodaSource@@_NI@Z | RELOCATION_MATCH | RELOCATION_MATCH | PASS (landed test, unchanged) |

Judgment this run rests on (NOT yet confirmed by the coordinator): the brief's stop rule "if it needs new row-local stand-in models"
is read as "a row-local type not already declared in a landed row". Under that reading voice0 adds none; under a stricter reading (no
row-local type besides the shared header at all, or no new reinterpret_cast view) 00c5b480 would stop. Please rule on it before landing.

Form: `this` is the shared engine/CSalSwBaseVoice.h with existing opt-ins only (FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS,
FABLE_RETAIL_CSALSWBUFFER_ISEMPTY, FABLE_RETAIL_CSALSW_UPDATE_PASS30, FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23; 00c5b300 also
FABLE_RETAIL_CSALSW3D_CALCPARAMS for ?Release@CSalSwBuffer, exactly as its landed row). The bodies reference ONLY spellings landed today
(evidence/UNDEF_SYMBOLS.txt; head v new undefined-symbol sets identical per row, evidence/PRECHECKS.txt; relsym: 0 problems). Row-local
declarations, exactly:
- 00c5af50: `class CAudioRingBuffer` (+ `extern g_mixRing`), copied unchanged from CSoftwareVoice_ClearMix_00c5af50.cpp.
- 00c5b300: `SBufferDesc`, `CSoundBuffer` (GetDesc), `CircularQueue` (DequeueNext, GetCurrentEntry), `CAudioObject` (ReportQueueInfo), copied
  unchanged from CSoftwareVoice_AdvanceBuffer_00c5b300.cpp. NEW in this row: the header's CCodaSource* parameter is reinterpret_cast to
  CAudioObject*, and the queue entries / play buffer to `const CSalBuffer&` for the header's virtual SetPlayBuffer (the landed row had its own
  `this` class, so it needed no casts).
- 00c5b480: `SBufferDesc`, `CAudioObject` + its hook typedef, `CAudioRingBuffer` (+ `extern g_mixRing / g_monoRing`) and `struct SResampler`
  copied unchanged from CSoftwareVoice_ProcessSampleBlock_00c5b480.cpp. CHANGED relative to that row:
  - `SResampler` was a member type there (`m_resampler` at +0x1E8 of the landed stand-in `this`); here it is a reinterpret_cast VIEW over the
    header members m_uiSrcRate / m_uiSrcCount (`reinterpret_cast<const SResampler*>(&m_uiSrcRate)->SourceFrames(...)`), needed so the
    converter pair is reloaded as retail does (first try, plain member reads: DIFFER 813v831).
  - `SBufferDesc` was the landed `this`'s member `m_desc`; here the hook descriptor is a reinterpret_cast copy of the header's m_BufferDesc.
  - `class CSoftwareVoice` is a REDUCTION of the landed stand-in class to its one method `Resample` (the landed stand-in self of 0x00C5B030),
    called through `reinterpret_cast<CSoftwareVoice*>(this)`; no data members.
  So: no type here is absent from a landed row, but three are used in a new way (two views over shared-header members, one reduced class).
Header members used for `this`: m_pcBuffer, m_rtBufferPlay, m_BufferDesc, m_PlayBuffer (IsCreated / IsEmpty / Release / GetNumValid /
GetObjectSize / GetReadBuffer), m_asHistory, m_nHistorySamples, m_uiSrcRate, m_uiSrcCount; virtual SetPlayBuffer (slot 18) / ConvertFormat
(slot 23), which are indirect calls (no relocation).

Warnings (evidence/GRADE_new_st.txt): STANDIN_LEAF x3 (the catalog still says CSoftwareVoice::*; relabel.tsv fixes it) and one RELOC_NAME on
00c5b300 (?GetDesc@CSoundBuffer@@... -> 0x00C3C4A0, labelled NCreatureMode::CModeBlock::GetAnimFilter), which HEAD's landed row has too
(GRADE_head_st.txt): the folded 4-byte accessor with four bound aliases, B's accepted case. voice0 adds no RELOC_NAME and no alias line.

Table: TABLE_CHANGES.tsv is empty (no reloc_bindings line targets 0x00C5AF50 / 0x00C5B300 / 0x00C5B480; their only retail callers are the 5
calls in B's unlanded 0x00C5B7C0, so the self flips orphan no landed caller). reloc_bindings lines deleted or respelt: none.
Gates: grades head/new x strict/non-strict (evidence/GRADE_*), relsym (RELSYM.txt), pk_all v HEAD (pk_new_*.tsv: no NEQ; 00c5b480 gains three
NOADDR header inlines GetNumValid / GetObjectSize / GetReadBuffer of CSalSwBuffer, no retail home). PRECHECKS.txt: no #include of the three
landed filenames anywhere in rebuild/src / rebuild/tests; orig/ equals the main checkout and the worktree; head v new undefined-symbol sets
identical for every row. Purity RUN (crawl/purity.py classify, PURITY.txt): genuine/genuine for all three rows and tests; no __asm / naked /
_emit / volatile. Tracker RUN (TRACKER_voice0.txt, NFB1's trkrun2 method): NO status move -- all three stay agree_descriptive, self and
catalog respelt; EXPECTED_MOVES.tsv is therefore header-only. The descriptive_names.tsv change is a REPLACE of the three existing libpk
"style" lines (00c5af50 / 00c5b300 / 00c5b480) by the root DESCRIPTIVE_NAMES.tsv lines (basis one-source:gamecoda-sdk), not an add.
land_check (evidence/land_check_pre.txt, land_check_rest.txt): screen OK; pre stops at the claim stage (NFB4 claim still open: the
coordinator's); the rest PASS (holds(rows), results, stale: orig/ = HEAD, head/payload.json = a fresh payload, HEAD graded + pk_head).

B's 0x00C5B7C0 regrade (read only; wfm1 row source + its wfm1 test, stock flags, strict headers + strict leaf; after-state = voice0's
relabel + SELF_SYMBOLS applied in a symlink sandbox): HEAD 4 RELOC_NAME -> after voice0 1 RELOC_NAME (only the accepted GetDesc alias at
0x00C3C4A0); RELOCATION_MATCH PASS both (evidence/B_00c5b7c0_GRADE_*). Note for B's landing: B's row also references 0x0143BF68 as the
unbound data symbol ?m_ProcessBuffer@CSalSwBaseVoice@@0VCSalSwBuffer@@A (no warning: data) and 0x00C5CF90 as ?CopyChannel@CSalSwBuffer (already
the landed self). If the lander binds ?m_ProcessBuffer at 0x0143BF68 now, that is a third spelling there (g_mixRing / g_CStatic_00c5d0a0_0143bf68)
until the wave lands: leave that data symbol unbound (as HEAD does) or ask.

What stays for the wave: these three rows remain users of the stand-ins (CLOSURE.tsv) and are re-ported onto the SDK callee spellings when
the wave lands; voice0 only moves their selves now.
