# Landing nfb19_slot36 (2026-12-09): voice vftable slots 6 and 3 take their SDK slot names (R-NFB18-1)

Agent NFB19 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB19.md`, queue `PRIORITY nfb6`), coordinator account A. Agent README: AGENT_README.md.

- 0x00C3F450 `?Get@T@@QAE_NXZ` -> `?IsCreated@CSalBaseVoice@@UBE_NXZ` (slot 6); 0x00C3F460 `?ClearField0C@CCodaVoice@@UAEJJ@Z` ->
  `?SetBuffer@CSalBaseVoice@@UAEHPBVCCodaSource@@@Z` (slot 3). Best-evidence names under R-NFB18-1 (the same entry at that slot in all five
  voice vftables; bodies differ from SDK 2.10, a native fork): two descriptive_names lines, basis `slot-position (SDK 2.10 fork; body differs)`.
- Closed alone: no code reference, no reloc_bindings line, leaf bodies. No header or table change; a self_symbols line is added for 0x00C3F460.
- Gates: pre PASS; lander 2 landed; multi-target 21 -> 21; tracker exactly the 2 expected moves; pk 0 NEQ; post PASS.
