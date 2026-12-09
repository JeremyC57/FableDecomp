# Landing nfb22_flipa (2026-12-09): ProcessSilence and ProcessSamples use the SDK static buffers (SalSw step 03, sub-run 2a; R-NFB2-2)

Agent NFB22 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB22.md`, SalSw wave), coordinator account A. Agent README: AGENT_README.md.

- 0x00C5AF50 ProcessSilence and 0x00C5B480 ProcessSamples (selves unchanged): the stand-in globals g_mixRing / g_monoRing become
  CSalSwBaseVoice::m_ProcessBuffer / m_FormatBuffer (landed by nfb21_stat), reached through the CSalSwBuffer.h inline accessors.
  No header change; the tests are unchanged.
- Table: no run lines. One hand rewitness, applied by the coordinator's hook after the lander:
  `?g_mixRing@@3VCAudioRingBuffer@@A 0143bf68` moves its witness from 00c5af50 to 00c5a2a0, which still emits the stand-in until sub-run 2b.
- Gates: pre PASS; lander 2 landed, 0 held; multi-target 21 -> 21; hand line present; tracker 0 moves (as expected); pk --leaf OK, 0 NEQ;
  re-witness 2 of 2; post PASS.
