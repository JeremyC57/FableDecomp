# K6_WMAP TRANSFERBINARYIN OF UNSIGNED LONG (0040f8a0): READY, 2 rows; graded and tested 2026-12-23 (SR24)

READY TO BUILD.

0040f8a0 is `CPersistTraits<unsigned long>::TransferBinaryIn`; its own name is right. The two rows that bound a wrong one (pointer parameters from local models) are written on the shared headers now: CWorldMap::SaveGameState 004fde80 and CWorldMap::LoadGameState 005079c0. The noinline stand-in body for 0040f8a0 in both rows is gone.

Header (add-only): engine/CRegion.h, new switch FABLE_RETAIL_CREGION_TRANSFERGAMESTATE_DECL: `void TransferGameState(class CPersistContext& context);` 0x006BC290. Text: ORIG_OPEN/newh_K6/engine/. With the switch undefined the text is HEAD's byte for byte, and no landed file names the switch.

Closes by OPEN.tsv: 0040f8a0 (1).

## Rows (2)

- 004fde80 `<plans>/src_K6_WMAP/004fde80.cpp`: RELOCATION_MATCH; test PASS (text unchanged); self stays
  - call 0040f8a0: `?TransferBinaryIn@?$CPersistTraits@K@@QAEXPAVCMemoryDataInputStream@@PAK@Z` becomes `?TransferBinaryIn@?$CPersistTraits@K@@QAEXAAVCMemoryDataInputStream@@AAK@Z`
- 005079c0 `<plans>/src_K6_WMAP/005079c0.cpp`: RELOCATION_MATCH; test PASS (text unchanged); self becomes `?LoadGameState@CWorldMap@@QAEXAAVCPersistContext@@@Z`
  - call 0040f8a0: `?TransferBinaryIn@?$CPersistTraits@K@@QAEXPAVCMemoryDataInputStream@@PAK@Z` becomes `?TransferBinaryIn@?$CPersistTraits@K@@QAEXAAVCMemoryDataInputStream@@AAK@Z`
  - call 0051d350: `?resize@?$CRetailVector@VCRegion@@@@QAEXKABVCRegion@@@Z` becomes `?resize@?$vector@VCRegion@@V?$allocator@VCRegion@@@std@@@std@@QAEXIABVCRegion@@@Z`
  - the call of vector<CRegion>::resize gets the name of its home as well.
  - the two END_REGION texts go through two inline helpers in an anonymous namespace, which stand in the row as before (they were members of the local parser model).

Lines table: `<plans>/K6_WMAP_lines.tsv` (2 self, 2 source, 2 test, 3 call, 2 kind, 2 binding, 2 move).

## Names that stay open after this kit

None.

## Copies

- `?TransferBinaryIn@?$CPersistTraits@K@@...`, used by both rows: byte for byte the home's (switches FABLE_RETAIL_CPERSISTTRAITS_SCALAR_BINARYIN_SPEED_COPIES and FABLE_RETAIL_CDATAINPUTSTREAM_READ_ISVALIDPOSITION).
- `??1CStringParser@@UAE@XZ` in 005079c0: differed at HEAD, now byte for byte the home's (004047a0). Its `~_List_base<CStringParserCommentBoundaries>` equals 004046b0.
- **One new differing copy, unused, in both rows:** `??$Transfer@K@CPersistContext@@QAEXAAK@Z`, 65 bytes, home 00431020 (size setting, 65 bytes). Retail expands the function in both rows. The copy is byte for byte the one of the landed rows 00520670, 00521620 and 00524ec0 (compared), so it needs a PK_DEBT line for 004fde80 and one for 005079c0, emitter 00520670. The `// Pick-any:` note stands in both texts.
- Checked with the own names of the last build as well as self_symbols.tsv (cpall.py): no other copy differs from its home.

lmpre: 0 new models, OK. selpick: 0 STOP, 0 LOOK. vtpre: no class table. split.py: no name that is right today becomes split.
