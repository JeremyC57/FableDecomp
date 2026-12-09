# Landing nfb23_bvleaf (2026-12-09): CSalBaseVoice PlayBuffer / EAXGet (SalSw step 05)

Agent NFB23 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB23.md`, SalSw wave `pending/2026-12-08_nfb2_salsw_wave/`), coordinator account A. Agent README: AGENT_README.md. Landed in one template run with its sibling run (claim NFB23a).

- 0x00C59720 -> `?PlayBuffer@CSalBaseVoice@@UAEIPBVCCodaSource@@@Z` (was the style name Play@CCodaVoice). Basis one-source:gamecoda-sdk: same 74
  bytes as the SDK, 3 vtable-displacement differences.
- 0x00C59820 -> `?EAXGet@CSalBaseVoice@@UAEHPBU_GUID@@HPAXH@Z` (was the style name GetEAXProperty@CCodaVoice). Basis slot-position (SDK 2.10 fork;
  body differs): the SDK body is an 8-byte stub, retail's 55 bytes forward to the EAX object like the native EAXSet at slot 15.
- Table: 0 deletes, 1 add (`?GetVoiceProperty@CEAXManager@@QAEJKPAXKPAUCEAXVoice@@@Z` at 0x00C4E380, witness 0x00C59820): a gap that predates the
  run (HEAD emits the symbol; the table had no line).
- Gates: pre PASS; lander 2 landed, 0 held; multi-target 21 -> 21; tracker 0 moves, as expected; pk --leaf OK (0 NEQ); re-witness 2 of 2, control 1 of 1; post PASS.
