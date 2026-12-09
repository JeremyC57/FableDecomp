# Landing nfb28_mix3d (2026-12-09, account A, agent NFB28)

Two rows: 0x00C54F30 `?MixBlock@CAudioSource@@...` -> `?Mix@CSalSw3DVoice@@UAEXAAVCSalSwBuffer@@I_N@Z` (slot 24 of `??_7CSalSw3DVoice` 0x012B8AE0)
and its one callee 0x00C54EA0 `?ApplyVolume@CAudioSource@@...` -> `?ProcessReverbMix@CSalSw3DVoice@@AAEXPBF@Z`. The SDK 2.10 bodies differ
structurally (retail adds /GS and an EAX-version arm), so both names take basis `slot-position (SDK 2.10 fork; body differs)` (R-NFB26-1);
ProcessReverbMix rests on its call position inside the SDK's Mix.
- Header: engine/CSalSw3DVoice.h, add-only `FABLE_RETAIL_CSALSW3D_REVERBMIX`; PPID.txt.
- Table: 1 delete (`?ApplyVolume@CAudioSource@@QAEXPAX@Z`), 1 add (`?ProcessReverbMix@CSalSw3DVoice@@AAEXPBF@Z` -> 00c54ea0, witness 00c54f30).
- Debt D-NFB28-2: stand-in callee spellings kept (g_pAudioMaster 0x0143BC2C, g_pEAXManager, CVolumeScaler::Ramp / Scale) and a row-local
  mix-buffer model; they end with the mixer-kernel cut, which also waits on B's 0x00C6AD10. No tracker move.
