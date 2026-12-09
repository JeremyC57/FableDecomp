# Landing nfb23_swleaf (2026-12-09): CSalSwBaseVoice Mix / StartRunOut / PlayQueue (SalSw step 04)

Agent NFB23 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB23.md`, SalSw wave `pending/2026-12-08_nfb2_salsw_wave/`), coordinator account A. Agent README: AGENT_README.md. Landed in one template run with its sibling run (claim NFB23a).

- Self respells (GameCODA SDK 2.10 names, one-source, each with a descriptive_names line; body comparison in evidence/SDKCMP.txt):
  - 0x00C5B0F0 -> `?Mix@CSalSwBaseVoice@@MAEXAAVCSalSwBuffer@@I_N@Z` (was the style name RenderBlock@CSoftwareVoice). Same 48 instructions as the
    SDK; 116 bytes v 119 because two virtual calls are disp8 natively (encoding only), so the basis stays one-source.
  - 0x00C5A6B0 -> `?StartRunOut@CSalSwBaseVoice@@MAEX_J@Z` (was the placeholder StoreConstant_00c5a6b0; strict LEAF_MISMATCH at HEAD, now PASS).
  - 0x00C5B250 -> `?PlayQueue@CSalSwBaseVoice@@UAEIPAVCCodaSource@@_J@Z` (was the style name StartSound@CSoftwareVoice).
- Table: 1 delete (`?ScheduleSound@CSoftwareVoice@@QAEXPAVCAudioObject@@_J@Z` at 0x00C5ACB0), 0 adds: PlayQueue now calls
  `?CalcParams@CSalSwBaseVoice@@AAEXPBVCCodaSource@@_J@Z`, the pair B's 0x00C5B7C0 already binds (B's row untouched). 0x00C5ACB0 now has one name,
  and gets a descriptive_names line (it is not a row of this run).
- Gates: pre PASS; lander 3 landed, 0 held; multi-target 21 -> 21; tracker exactly the expected moves (00c5a6b0: standin -> agree_descriptive;
  00c5acb0: split_unknown -> agree_descriptive); pk --leaf OK (0 NEQ); re-witness 3 of 3, control 1 of 1; post PASS.
