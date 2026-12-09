# Landing nfb22_srcv (2026-12-09): 0x00C5B030 is CSalSwBaseVoice::ConvertSampleRate (SalSw step 03)

Agent NFB22 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB22.md`, SalSw wave `pending/2026-12-08_nfb2_salsw_wave/`), coordinator account A. Agent README: AGENT_README.md. Landed in one template run with srcv / flipb / cur (claim NFB22b).

- 0x00C5B030 -> `?ConvertSampleRate@CSalSwBaseVoice@@AAEXAAVCSalSwBuffer@@0II@Z` (GameCODA SDK 2.10, one-source; replaces the style name
  Resample@CSoftwareVoice in descriptive_names).
- 0x00C5B480 (ProcessSamples, its one caller): binder port, self unchanged.
- Table: 1 delete, 1 add; HAND empty. No tracker move expected, none seen.
- Gates: pre PASS; lander 2 landed, 0 held; multi-target 21 -> 21; pk --leaf OK (0 NEQ); re-witness 2 of 2, control 2 of 2; post PASS.
