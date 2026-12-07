# BEH56 run uHD: 0x013BCA00 `?DebugMessage@@3P6IXPBD@ZA` -> `?m_harddiskErrorCallback@CAFile@@0P6IXPBD@ZA` (2 rows, selves unchanged)
- Census (evidence/census.txt): the symbol comes only from engine/CAFile.h under FABLE_RETAIL_CAFILE_SETCALLBACKS, defined by exactly two
  landed sources, 0x0099AA90 CDiskFileWin32::Write (reads it) and 0x00402510 GFMain (writes it through the inline SetHardDiskErrorCallback);
  no test or unit includes either row. Both tests are self-contained (Write's test defines its own DebugMessage; GFMain's has local stubs) and
  are unchanged. Retail imm32 refs to 0x013BCA00: 0x00401612 (out-of-line SetHardDiskErrorCallback COMDAT 0x00401610), 0x0040257A (GFMain),
  0x0099A521 / 0x0099A532 / 0x0099AE81 (unlanded getter / caller / Do-shaped bodies, no manifest row), 0x0099AB58 (Write).
- Header: engine/CAFile.h add-only opt-in `FABLE_RETAIL_CAFILE_HARDDISKCALLBACK_STATIC` (both rows define it): the private static, the setter on
  it, and `friend class CDiskFileWin32` (access only, no code or layout effect; CAFile has no PDB-named hard-disk accessor). The default /
  SETCALLBACKS-alone path is unchanged. CAFile.h is in no BRIEF_DEF* header set (grepped the whole chain).
  A first, non-add-only edit made land_check's HEAD baseline SRC_FAIL (HEAD source against the new header), hence the add-only form.
- Gates: strict RELOCATION_MATCH + PASS on both; pk_all 0 NEQ (EQ 1 / 16); vtgate2 GATE2 OK 2 / 2 (also VTG_EXTRA); hdrcheck2 CHANGED CAFile.h,
  every macro =same; includer proof 2049 / 2049 SAME; witness stage: 59 / 59 table lines reproduced, control 0 NOT_REPRODUCED. GFMain's
  missing pairs (2 x ?g_bCompileFrontendDefinitions vs the agree_pdb ?GOnlyBuildStaticMaps@@3_NA at 013b8648; slot 0 ??_E vs the made-up
  CDiskFileWin32 scalar-deleting self at 004016b0) are HEAD's, not touched here. No-claim land_check pre PASS; stock pre stops at the claim line.
- Table: delete ?DebugMessage@@3P6IXPBD@ZA, add ?m_harddiskErrorCallback@CAFile@@0P6IXPBD@ZA (013bca00, witness 0099aa90). DESCRIPTIVE_REMOVE.tsv:
  013bca00. No T3 line. Queue line 13531 retires. Move: 013bca00 agree_descriptive -> agree_pdb.
