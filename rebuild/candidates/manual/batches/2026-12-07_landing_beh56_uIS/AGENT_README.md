# BEH56 run uIS: R55-4, the CCompressorZlib inflate statics (1 row, 0x00A3AB00)
- Row 0x00A3AB00 `?InternalDecompress@CCompressorZlib@@QAEKPBXKPAXK@Z` (self unchanged): the row-local descriptive struct
  `?g_staticInflate@@3USStaticInflateState@@A` is split into the Ego_d PUB32 private statics `?InflateStream@CCompressorZlib@@0Uz_stream_s@@A`
  (0x013D27EC) and `?InflateInitialised@CCompressorZlib@@0_NA` (0x013D2824), declared by the add-only header opt-in
  `FABLE_RETAIL_CCOMPRESSORZLIB_INFLATE_STATICS` (engine/CCompressorZlib.h; only this row defines it). Test unchanged (self-contained).
- Data layout (evidence/data_layout.txt, evidence/retail_refs.tsv): 0x013D2824 = 0x013D27EC + sizeof(z_stream_s) 0x38; the next bound datum is
  0x013D2825, so the two statics end exactly where retail's next datum starts (the old 0x3C struct overlapped 0x013D2825 / 26). Every retail
  imm32 reference to 0x013D27EC..0x013D2824 is inside 0x00A3AB00 (whole-PE scan).
- Gates: strict headers + strict leaf RELOCATION_MATCH + PASS (logs/vland_st.log); pk_all 0 NEQ; vtgate2 GATE2 OK (with and without VTG_EXTRA);
  hdrcheck2 CHANGED CCompressorZlib.h, default and every macro =same; includer proof 43 / 43 SAME; xcheck: the two statics NOBIND until the
  table lines apply (they are Ego_d PUB32 names, egod_carved_names.tsv); witness stage (witsim): 2 / 2 table lines reproduced, 0 rows miss a
  pair, control 0 NOT_REPRODUCED; no-claim land_check pre PASS; stock land_check pre stops only at "no claim line starts with BEH56".
- Table: delete g_staticInflate; add InflateStream (013d27ec) and InflateInitialised (013d2824), witness 00a3ab00. DESCRIPTIVE_REMOVE.tsv:
  the 013d27ec line. data_vas.tsv is generated (crawl/build_data_vas.py): coordinator regenerates it. No T3 line. Queue line 14256 retires.
- Moves: 013d27ec agree_descriptive -> agree_pdb; 013d2824 None -> agree_pdb.
