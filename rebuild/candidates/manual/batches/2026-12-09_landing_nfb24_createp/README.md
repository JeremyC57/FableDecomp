# Landing nfb24_createp (2026-12-09): Create on CSalSwBaseVoice / CSalBaseVoice / CSalSw2DVoice (SalSw wave, the Create pair)

Agent NFB24 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB24.md`, SalSw wave `pending/2026-12-08_nfb2_salsw_wave/`), coordinator account A. Agent README: AGENT_README.md. createp and initq landed in one template run (claim NFB24b). Stacks on nfb24_initp (engine/CSalSw2DVoice.h).

- Self respells, each with a descriptive_names line:
  - 0x00C5A1D0 -> `?Create@CSalSwBaseVoice@@UAEHPBVCCodaSource@@@Z` (was the placeholder Initialise@CVtable_012B5C60). Basis one-source:gamecoda-sdk
    (same 29 bytes as the SDK COMDAT).
  - 0x00C596E0 -> `?Create@CSalBaseVoice@@UAEHPBVCCodaSource@@@Z` (was Initialise@CVtable_012B5C10). Basis slot-position (SDK 2.10 fork; body differs: SDK 11 bytes v 38).
  - 0x00C5C1B0 -> `?Create@CSalSw2DVoice@@UAEHPBVCCodaSource@@@Z` (was Setup@CSoftwareStreamVoice). Basis slot-position (SDK statements, but six
    channels v four: 25 v 22 instructions).
- Binder ports, selves unchanged: 0x00C556E0 (calls CSalSwBaseVoice::Create; test stub updated) and 0x00C72930 (calls CSalBaseVoice::Create; its
  `// Leaf:` line now carries the full self, clearing HEAD's strict LEAF_MISMATCH). Test 0x00C5A1D0 rewritten on the shared header, PassPattern kept.
- Headers, add-only: `engine/CSalSw2DVoice.h` `FABLE_RETAIL_CSALSW2D_CREATE`; `engine/CCodaSource.h` `FABLE_RETAIL_CCODASOURCE_SALBASEVOICE_FRIEND`
  (friend class CSalBaseVoice: the native Create reads the private m_pEAXSource at +0xF4; an inferred access path, no accessor name invented).
  Coordinator ppid: 9 and 84 includers, differ_raw=0 for both.
- Table: 2 deletes, 2 adds.
- Gates: pre PASS; lander 5 landed, 0 held; multi-target 21 -> 21; tracker exactly the expected moves (00c5a1d0: split_unknown ->
  agree_descriptive; 00c596e0 and 00c5c1b0: standin -> agree_descriptive); pk --leaf OK (0 NEQ); re-witness 5 of 5, control 5 of 5; post PASS.
