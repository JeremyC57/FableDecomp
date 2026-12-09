# Landing nfb22_cur (2026-12-09): CSalSwBaseVoice GetPlayCursor / SetPlayCursor (SalSw step 04)

Agent NFB22 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB22.md`, SalSw wave `pending/2026-12-08_nfb2_salsw_wave/`), coordinator account A. Agent README: AGENT_README.md. Landed in one template run with srcv / flipb / cur (claim NFB22b).

- 0x00C3F510 -> `?GetPlayCursor@CSalSwBaseVoice@@UBEIXZ` (slot 13; was the placeholder `?GetDataSize@CVtable_012b5c60@@QAEJXZ`, strict
  LEAF_MISMATCH at HEAD).
- 0x00C5A250 -> `?SetPlayCursor@CSalSwBaseVoice@@UAEXI@Z` (slot 14; replaces the style name SeekBytes@CSoftwareVoice in descriptive_names).
- Both names are GameCODA SDK 2.10 one-source names with descriptive_names lines. TABLE_CHANGES and HAND are empty (neither address is a
  binding target).
- Read-only regrade of B's 0x00C5B7C0 / 0x00C724F0 on this tree: RELOCATION_MATCH / MATCH PASS in both modes (evidence/B_regrade/).
- Gates: pre PASS; lander 2 landed, 0 held; multi-target 21 -> 21; tracker exactly the expected move (00c3f510: standin -> agree_descriptive);
  pk --leaf OK (0 NEQ); re-witness 2 of 2, control 2 of 2; post PASS.
