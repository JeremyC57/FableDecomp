# MC3_CALLBACK_1: five callbacks the landed code passes by address

Missing-code kit (MC3 track, small referenced units in `LEFT_SMALL.tsv`, all on the full-link probe's missing list). 5 new rows, plain C++,
MATCH / RELOCATION_MATCH, tests PASS. No landed row changes. Each row uses the exact spelling its landed caller already binds.

| row | name | len | passed by |
|---|---|---|---|
| 0x00C089E0 | NullAssertHook(const char*) (`ret`) | 1 | CSoundSystem::CSoundSystem 0x00C094A0 (g_pfnAssertHook) |
| 0x00C271B0 | FullRange(long, long, long, long) (returns 1.0f) | 9 | CPhysicalPlayer::Play 0x00C271F0 (CODA_SetSourceRangeCallback) |
| 0x00C5D720 | WaveOutProc (WOM_DONE: --QueuedCount under the lock) | 45 | CAudioWaveOut::Initialize 0x00C5D7F0 (waveOutOpen) |
| 0x00C5E330 | CSalOutputKS::NotifyProc (notify thread) | 96 | CSalOutputKS::CreateBuffer 0x00C5E650 |
| 0x00CA6F80 | EndOfStreamTimer (renbase.cpp; dwUser->TimerCallback()) | 12 | CBaseRenderer::SendEndOfStream 0x00CA6F90 (timeSetEvent) |

## Names
- NotifyProc is the exact GameCODA 2.10 SDK symbol. It already has a descriptive_names line (NF498), and engine/CSalOutputKS.h declares it.
- EndOfStreamTimer is the DirectShow BaseClasses renbase.cpp function. The tracker already holds it as agree_std, so it gets no descriptive line.
- NullAssertHook, FullRange and WaveOutProc are found in no PDB name set, FSE or retail string. Each keeps its caller-bound spelling, with a
  `one-source:caller-binding` line in DESCRIPTIVE.tsv.

## Models
- NotifyProc uses engine/CSalOutputKS.h, with the same opt-ins as the landed FrameUnlock 0x00C5E2C0.
- WaveOutProc uses the landed CAudioWaveOut layout of 0x00C5D6B0 (no engine header exists).
- EndOfStreamTimer uses engine/CBaseVideoRenderer.h. A guarded add-only opt-in, `FABLE_RETAIL_CBASERENDERER_TIMERCALLBACK`, declares the public
  member `CBaseRenderer::TimerCallback()` (landed row 0x00CA4C60). The header has no line-numbered asserts, so includer text is unchanged.

## Gate notes
- Tracker: 3 expected moves agree_unverified -> agree_descriptive (EXPECTED_MOVES.tsv).

## Landing
- Queue subject: `land: MC3_CALLBACK_1, five callbacks the landed code stores by address (NullAssertHook, FullRange, WaveOutProc, CSalOutputKS::NotifyProc, EndOfStreamTimer) get manifest rows and byte-matching sources, 5 rows (missing-code kit MC3_CALLBACK_1)`
- Body: `The landed callers pass these five functions as callbacks under spellings that had no manifest line, so the full-link probe found them unresolved. Each new row is plain C++ under the caller's spelling (MATCH / RELOCATION_MATCH, tests PASS): the GameCODA SDK NotifyProc and DirectShow EndOfStreamTimer under their vendor names, and three descriptive names with caller-binding basis. engine/CBaseVideoRenderer.h gains an add-only opt-in declaring CBaseRenderer::TimerCallback. 3 tracker moves to agree_descriptive.`
