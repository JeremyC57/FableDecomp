# Landing nfb24_initp (2026-12-09): InitParams on CSalSwBaseVoice / CSalSw3DVoice / CSalSw2DVoice (SalSw wave, the InitParams cut)

Agent NFB24 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB24.md`, SalSw wave `pending/2026-12-08_nfb2_salsw_wave/`), coordinator account A. Agent README: AGENT_README.md.

- Self respells (GameCODA SDK 2.10 names, one-source, each with a descriptive_names line):
  - 0x00C5BD00 -> `?InitParams@CSalSwBaseVoice@@MAEIPBVCCodaSource@@ABUCODASOURCE@@@Z` (was SetParameters@CSoftwareVoice; 69 / 69 instructions as the
    SDK, 203 v 200 bytes by encoding only, R-NFB23-1).
  - 0x00C551D0 -> `?InitParams@CSalSw3DVoice@@MAEIPBVCCodaSource@@ABUCODASOURCE@@@Z` (replaces the style name Start@CAudioSource).
  - 0x00C5C2D0 -> `?InitParams@CSalSw2DVoice@@MAEIPBVCCodaSource@@ABUCODASOURCE@@@Z` (replaces the style name SetParameters@CSoftwareStreamVoice).
- 0x00C5A9D0 (not a row of the run) is left with one bound name and gets a descriptive_names line (R-NFB23-2).
- Headers, add-only: `engine/CSalSw2DVoice.h` `FABLE_RETAIL_CSALSW2D_INITPARAMS`; `engine/CSalIIRFilter.h` `FABLE_RETAIL_CSALIIRFILTER_INLINE_CLEAR`
  (coordinator ppid: 8 and 39 includers, differ_raw=0 for both).
- Table: 3 deletes (Configure@CAudioSource and SetParameters@CSoftwareVoice at 0x00C5BD00; SetModulation@CCodaVoice at 0x00C5A9D0), 1 add (InitParams at 0x00C5BD00).
- Debt: 0x00C5BD00 still calls 0x00C59C20 / 0x00C59FC0 through a row-local view on their stand-in selves (the SDK's InitLevelEnvelope / InitPitchLFO).
- Gates: pre PASS; lander 3 landed, 0 held; multi-target 21 -> 21; tracker exactly the expected moves (00c5bd00 and 00c5a9d0: split_unknown ->
  agree_descriptive); pk --leaf OK (0 NEQ); re-witness 3 of 3, control 3 of 3; post PASS.
