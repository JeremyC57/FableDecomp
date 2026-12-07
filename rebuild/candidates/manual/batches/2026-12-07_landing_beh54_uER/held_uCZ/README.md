# BEH54 run uCZ: CCompressorZlib::Decompress 0x00A3ABE0 ported and respelt, which fixes the `??_7CCompressorZlib@@6B@` model (1 row)

**HELD (BEH54):** the census of the 30 landed TUs that define a row-local CCompressorZlib / CCompressorZlib_Retail class was not run (context). Once this lands,
any of them that defines ?Decompress@CCompressorZlib@@UAE... inline, or whose _Retail vftable slot 7 references the old self, would turn NEQ / BAD.
Run that census, then land. The 7 re-offered slot lines are not verified after landing.

This is landing beh53 ruling 5 / DERIVED_skipped_bad_vftable.tsv. The thing_manager.obj owner unit's `??_7CCompressorZlib@@6B@` read BAD at slot 7
because 0x00A3ABE0's self was a member of the made-up class `CCompressorZlib_Retail`
(`?Decompress@CCompressorZlib_Retail@@UAEXPBUSCompressedBlock@@KPAXKPAUSCompressedBlockInfo@@@Z`, behind a v00..v06 padding vtable). The row is now
the member on engine/CCompressorZlib.h at the PDB spelling `?Decompress@CCompressorZlib@@UAEXPBXKPAXKAAVCCompressionInfo@@@Z` (Ego_r 0x00B95A30 +
FableWin). It calls the PDB `?InternalDecompress@CCompressorZlib@@QAEKPBXKPAXK@Z` (bound, 0x00A3AB00), and its block header and CCompressionInfo use the
landed sibling Compress 0x00A3AC40's model, since CCompressionInfo has no engine header. It was EQ (87) on the first compile.

## Gates
- Grade (`logs/vland_strict.log`, strict headers + strict leaf): RELOCATION_MATCH + PASS; the test is unchanged and self-contained.
- pk_all: 0 NEQ. vtgate2 on the row: OK. Relocation symbols: all PDB and bound.
- Callers (`evidence/callers_scan.tsv`): the only reference to 0x00A3ABE0 in the image is vftable slot 7 (.rdata 0x01245990); there is no E8/E9 site.
- The owner model (`evidence/vtgate2_owner_ccompressorzlib.txt`): HEAD's 0x00523CF0 object reads ??_7CCompressorZlib@@6B@ BAD at slot 7, and GATE2 OK
  with VTG_EXTRA = this run's SELF_SYMBOLS. That retires R53-2's HEAD BAD for the owner and its thin rows.
- Witness (`logs/witsim_*`, shadow with the run landed): rows with a missing pair 0 of 1. After the delete the table holds no line witnessed by
  0x00A3ABE0, so the stage notes "nothing to reproduce".
- No header is changed and no stand-in is kept.

## Table
- TABLE_CHANGES.tsv deletes the made-up `?InternalDecompress@CCompressorZlib_Retail@@QAEKPBXKPAXK@Z` (witness 00a3abe0, its only referencer). 0x00A3AB00
  still defines that spelling as its own leaf; its port is a lead (made-up ZlibAlloc / ZlibFree / g_staticInflate models; the PDB Alloc / Free statics
  are bound).
- SLOT_TABLE_CHANGES_after_uCZ.tsv holds landing beh53's 7 skipped compressor slot lines (witness 0044b120, outside the run), re-offered for the
  coordinator once uCZ lands: the model they come from now reads OK, and the `_Retail` self conflict at 0x00A3ABE0 is gone.
- Tracker (EXPECTED_MOVES.tsv): 00a3abe0 rtti_identified → agree_pdb.
