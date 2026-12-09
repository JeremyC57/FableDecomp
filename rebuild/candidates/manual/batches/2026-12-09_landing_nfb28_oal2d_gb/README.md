# Landing nfb28_oal2d_gb (2026-12-09, account A, agent NFB28)

Two rows, stacked on nfb28_oal23: 0x00C73340 `?GetSampleData@CAudioDeviceOpenAL@@...` -> `?GetBufferID@CSalOpenAL2DVoice@@MAEHAAVCSalBuffer@@AAI@Z`
(slot 19 of `??_7CSalOpenAL2DVoice` 0x012B8D48) and its inline's COMDAT 0x00C732F0 -> `?GetStereoID@CSalOpenALBuffer@@QAEHAAI@Z`. Both bodies are
instruction-for-instruction the GameCODA SDK 2.10 SalOpenAL2DVoice.obj COMDATs; basis `one-source:gamecoda-sdk` (descriptive_names lines replaced).
- Headers, add-only, default off, both also carry B's opt-ins: engine/CSalBuffer.h `FABLE_RETAIL_CSALBUFFER_GETOPENALBUFFER`,
  engine/CSalOpenALBuffer.h `FABLE_RETAIL_CSALOPENALBUFFER_GETSTEREOID_INLINE`; PPID.txt. B's rows 0x00C71E10 / 0x00C71E90 / 0x00C724F0 /
  0x00C5B7C0 and 0x00C4DE00 regraded read-only by the agent: 5 of 5 PASS.
- Table: 1 delete (`?MakeStereo@CSampleData@@QAEJXZ` -> 00c4de00; census: no other landed user).
- No tracker move (agree_descriptive before and after). 0x00C4DE00 stays split: 0x00C4E1B0 still binds a stand-in on it (F-NFB28-4).
