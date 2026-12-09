# Landing def75_envdef (2026-12-09, account A, agent DEF75)

Seven rows, selves unchanged, bytes unchanged (0x00B54890, 0x00B54E30, 0x00B625E0, 0x00B72180, 0x00B751F0, 0x00B77370, 0x00BE9920): the made-up
`g_pEngineEnvironmentDef` (0x01436E24) becomes the two-PDB `NEngineInternal::GPEnvironmentDef` (RN74-2 (a)). Folded in: 0x00B54E30
`g_pDisplayManager_01436e1c` -> `NEngineInternal::GPDisplayManager` (0x01436E1C); 0x00B54890 / 0x00B54E30 `g_pEngineWorldMap` ->
`NEngineInternal::GPEngineWorldMap` (0x01436E8C) through the existing opt-in FABLE_RETAIL_CENGINEMAP_GPENGINEWORLDMAP. No header change.
- Table: the made-up line stays, rewitnessed from 0x00B54890 to B's landed row 0x00B53F60 (not edited), its last code user. No tracker move;
  queue line 10122 stays partial until B respells that row (asked in the coordination log).
- Strict differs from HEAD by 7 new WARN RELOC_NAME (the label of 0x01436E24 in ghidra_out/labels_chunks718_725_2026-11-03.tsv still reads
  g_pEngineEnvironmentDef); the label is corrected in the commit after this landing.
- pk gate waived by the coordinator: it stopped on the leaf-referenced NEQ copy 0x00B52DD0 in 0x00B54890 / 0x00B54E30 as not identical in HEAD and new (NEQ at HEAD too); the witness stage was then run alone and passes (appended to GATES.txt). Cause: the world-map opt-in changes one relocation symbol inside the same-TU NEQ copies 0x00B439C0 PeekLandscapeHeight and 0x00B52DD0
  ClipBoxToLandscape of 0x00B54890 / 0x00B54E30. evidence/COPYCMP_head_new.txt shows for all 7 rows that every differing section has equal
  bytes and the same relocation offsets and types, with only the old -> PDB symbol substitutions.
- Inherited from HEAD: relsym 1 problem and vtgate BAD (`??_GCShaderBase` in 0x00B625E0); purity retail_asm on 0x00B54890 / 0x00B54E30.
- Ownership: B's batch acctB_b12b20 lists 0x00B54E30 / 0x00B751F0 / 0x00B77370 in a header-includer regrade sample only; not rows B landed.
