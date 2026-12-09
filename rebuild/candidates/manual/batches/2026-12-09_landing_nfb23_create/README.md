# Landing nfb23_create (2026-12-09): CSalSwBuffer::Create, CSalSwBaseVoice::SetPlayBuffer, CSalSw2DVoice::InitPlay (SalSw step 04, the Create cut)

Agent NFB23 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB23.md`, SalSw wave `pending/2026-12-08_nfb2_salsw_wave/`), coordinator account A. Agent README: AGENT_README.md. Stacks on nfb23_bufsz.

- Self respells (GameCODA SDK 2.10 names, one-source, each with a descriptive_names line):
  - 0x00C5CE00 -> `?Create@CSalSwBuffer@@QAEXPAXIIIII@Z` (was Init@CAudioRingBuffer; byte-identical to the SDK COMDAT, 56 bytes).
  - 0x00C5A2E0 -> `?SetPlayBuffer@CSalSwBaseVoice@@MAEXABVCSalBuffer@@_N@Z` (was the style name SetBuffer@CSoftwareVoice; same 222 bytes, 10 displacement-only differences).
  - 0x00C5C290 -> `?InitPlay@CSalSw2DVoice@@MAEXXZ` (was OpenScratchStream@CAudioDevice_00c5c290; same 55 bytes, 3 displacement-only differences; closes F-NFB22-2).
  - Data 0x0143BFA8 -> `?m_asFrameBuffer@CSalSw2DVoice@@0PAFA` (replaces the style data name g_audioScratch).
- Binder ports, selves unchanged: 0x00C556E0 (Create@CSalSw3DVoice; its test stub takes the new callee spelling, same checks and PassPattern)
  and 0x00C5B1A0 (the voice ctor: its two Create calls only; its forced flip stays held; strict HEADER_POLICY -> PASS).
- Headers, add-only: `engine/CSalSwBuffer.h` `FABLE_RETAIL_CSALSWBUFFER_CREATE`; `engine/CSalSw2DVoice.h` `FABLE_RETAIL_CSALSW2D_INITPLAY`
  (coordinator ppid: 62 and 7 includers, differ_raw=0 for both).
- Table: 3 deletes, 2 adds.
- Gates: pre PASS; lander 5 landed, 0 held; multi-target 21 -> 21; tracker exactly the expected moves (00c5c290: standin -> agree_descriptive;
  00c5ce00: split_unknown -> agree_descriptive); pk --leaf OK (0 NEQ); re-witness 5 of 5, control 13 of 13; post PASS.
- Still needed by the ctor unit: Create (0x00C5A1D0 / 0x00C596E0), Release (0x00C5A1F0 / 0x00C59710), InitParams 0x00C5BD00, and the two
  destructors with their deleting destructors.
