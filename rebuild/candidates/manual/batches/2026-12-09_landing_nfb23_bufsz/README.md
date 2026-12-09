# Landing nfb23_bufsz (2026-12-09): CSalSwBuffer Validate / SetSize and CSalSwBaseVoice::UpdatePlayBuffer (SalSw step 04)

Agent NFB23 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB23.md`, SalSw wave `pending/2026-12-08_nfb2_salsw_wave/`), coordinator account A. Agent README: AGENT_README.md.

- Self respells (GameCODA SDK 2.10 names, one-source, each with a descriptive_names line):
  - 0x00C5CEB0 -> `?Validate@CSalSwBuffer@@QAEXXZ` (was the style name Reset@CAudioRingBuffer; byte-identical to the SDK COMDAT, 15 bytes).
  - 0x00C5CE60 -> `?SetSize@CSalSwBuffer@@QAEXI_N@Z` (was the style name SetCapacity@CAudioRingBuffer; byte-identical, 54 bytes; strict was LEAF_MISMATCH at HEAD).
  - 0x00C5A3C0 -> `?UpdatePlayBuffer@CSalSwBaseVoice@@IAEX_N@Z` (was SizeRing@CSoftwareVoice; the spelling its one caller 0x00C5ACB0 already bound;
    same 187 bytes as the SDK with 15 displacement-only differences; strict was LEAF_MISMATCH at HEAD). Its unused `extern g_mixRing` is gone (F-NFB22-1).
- 0x00C5A250 (SetPlayCursor): binder port, self unchanged; calls `m_PlayBuffer.Validate()`.
- Header `engine/CSalSwBuffer.h`: add-only opt-in `FABLE_RETAIL_CSALSWBUFFER_VALIDATE_SETSIZE` (coordinator ppid over 59 includers: differ_raw=0).
- Table: 2 deletes, 2 adds (Validate at 0x00C5CEB0, SetSize at 0x00C5CE60).
- Gates: pre PASS; lander 4 landed, 0 held; multi-target 21 -> 21; tracker exactly the expected move (00c5a3c0: split_unknown -> agree_descriptive);
  pk --leaf OK (0 NEQ); re-witness 4 of 4, control 2 of 2; post PASS.
