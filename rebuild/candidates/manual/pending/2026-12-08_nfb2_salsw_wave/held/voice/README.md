# voice (NFB2, 2026-12-08): HELD on R-NFB2-1 -- 1 of 3 voice rows ported and graded

| address | landed self | SDK self | grade (strict + non-strict) | RELOC_NAME warnings (= the alias set option (b) would bind) |
|---|---|---|---|---|
| 00c5af50 | ?ClearMix@CSoftwareVoice@@QAEXK@Z | ?ProcessSilence@CSalSwBaseVoice@@AAEXI@Z | RELOCATION_MATCH PASS (HEAD strict: LEAF_MISMATCH) | ?Add@CSalSwBuffer@@QAEXI@Z -> 00c5cf00 (label CAudioRingBuffer::CommitWrite); plus the unbound data symbol ?m_ProcessBuffer@CSalSwBaseVoice@@0VCSalSwBuffer@@A -> 0x0143BF68 (no catalog label, so no warning; the table holds g_mixRing / g_CStatic_00c5d0a0_0143bf68 there) |
| 00c5b300 | ?AdvanceBuffer@CSoftwareVoice@@QAEXPAVCAudioObject@@@Z | ?SetNextPlayBuffer@CSalSwBaseVoice@@AAEXPAVCCodaSource@@@Z | not attempted (context) | expected: ?Advance@CCodaBufferQueue 00c44320, ?GetPlayBuffer@CCodaBufferQueue 00c35d10, ?QueueCallback@CCodaSource 00c432f0 (NFB1 SDK_RELOCS pins) |
| 00c5b480 | ?ProcessSampleBlock@CSoftwareVoice@@QAEKPAVCAudioObject@@_NK@Z | ?ProcessSamples@CSalSwBaseVoice@@AAEIPAVCCodaSource@@_NI@Z | not attempted (context) | expected: Add, ZeroChannel, Remove, Invalidate, ConvertSampleRate 00c5b030, m_ProcessBuffer / m_FormatBuffer |

00c5af50 port: rows/00c5af50.cpp on engine/CSalSwBaseVoice.h with existing opt-ins (PASS22_CSALSW_CALCPARAMS, CSALSWBUFFER_ISEMPTY,
CSALSW_UPDATE_PASS30, CSALPLATFORM_CREATE_SW_PASS23 -- the last one is needed: without it m_asHistory is [2][16] and m_uiSrcCount sits at
+0x16C instead of retail's +0x1EC; first grade DIFFER(108v108) on exactly that store). Test production-linked (defines the statics, the
buffer dtor chain, a counting Add stub and SetPlayCursor as harness; 7 x 16 x 17 cases, memset region / Add argument / m_uiSrcCount).
No reloc_bindings line targets 00c5af50 / 00c5b300 / 00c5b480 and their only retail callers are the 5 calls in B's unlanded 0x00C5B7C0:
their self flips orphan nothing. Under (b) a run = these 3 rows + the alias lines; under (a) they land last in the wave unit.
README_plan.md: why voice and buf are one landing unit under (a).
