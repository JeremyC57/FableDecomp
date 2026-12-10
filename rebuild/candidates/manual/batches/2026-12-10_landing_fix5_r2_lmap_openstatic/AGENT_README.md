# r2_lmap_openstatic (agent FIX5)

One row: 0x00BDD0E0 CEngineLandscapeMap::OpenStaticMap. This resolves T3 nf491.
- New leaf: `?OpenStaticMap@CEngineLandscapeMap@@QAEXPAVCEngineStaticMapFileBlockManager@@AAVCDataInputStream@@@Z` (Ego_r 0x009B7020, FableWin 0x02CC7450).
  The caller 0x00B41E50 already binds this spelling.
- HEAD leaf: the stand-in `...PAVCEngineStaticMapFileBlockManagerRef@@...`.

## Grades
- HEAD: DIFFER(328v292) non-strict; LEAF_MISMATCH strict; test PASS.
- New: RELOCATION_MATCH PASS non-strict and strict, with no warnings, after 2 q.py grades.
- The new test compiles the row itself and prints the catalogued `LANDSCAPE_MAP_OPEN_STATIC_MAP_TEST PASS`.
- Purity: genuine.

## Source
CEngineLandscapeMap is quarantined, so it is modelled under RN-FIX1-1 option (a), the same as FIX4 r1/r2 and FIX3 r5.
- The local model has the Ego_r leading members up to TexturePalette (+0x40), with static asserts on the offsets. Later members are not modelled. CMapFileHeader uses the Ego_r layout (20 bytes).
- CEngineTexturePalette has no shared header. It is declared with its Ego_r members, with the CArray as 12 opaque bytes (the retail STLport size), plus Load.

Statement order comes from FableWin 0x02CC7450:
1. `FileBlockManager = block_manager;`
2. `stream.Read(&MapFileHeader, 20);` (the inline shared Read)
3. `MapFileEntry = block_manager->GetAsyncBankEntry();` (temporary copy, operator=, then the temporary's dtor; all expanded in retail)
4. `CArray<unsigned char> scratch(TexturePaletteSize);` (malloc + `rep stos` zero fill, freed at scope end)
5. `stream.SetPosition(TexturePaletteFilePointer);`
6. `TexturePalette.Load(stream);`

The row defines FABLE_RETAIL_CARRAY. Its CArray(n) forwards to STLport's inline vector(n), as retry11a does. Without it, the default vector(n, T()) form is called out of line, which gave DIFFER(301v292).

## Header (HEADERS/engine/CEngineStaticMapFileBlockManager.h)
- Add-only opt-in `FABLE_RETAIL_CENGINESTATICMAPFILEBLOCKMANAGER_GETASYNCBANKENTRY`, default off, built on the worktree version.
- It adds the inline `CCountedPointer<CBankFileAsyncEntry> GetAsyncBankEntry() { return AsyncBankEntry; }`.
  - Its spelling comes from one PDB set: FableWin `?GetAsyncBankEntry@CEngineStaticMapFileBlockManager@@QAE?AV?$CCountedPointer@VCBankFileAsyncEntry@@@@XZ`, called at 0x02CC748F.
  - It has no Ego_r copy and no retail out-of-line copy.
- ppid: 90 landed includers are the same, 0 DIFF; the control differs.

## Tables
TABLE_CHANGES has one add: `?Load@CEngineTexturePalette@@QAEXAAVCDataInputStream@@@Z` -> 00bf9290, witness 00bdd0e0.
- This is the landed definer's self symbol, in both PDBs.
- It was not in reloc_bindings, and not in any pending FIX3/FIX4/FIX5 TABLE_CHANGES.

T3_PULL: nf491 0x00BDD0E0.

## Debt
`candidates/landscape_map_open_compiled.h` keeps other includers, so it stays. They are:
- 0x00BDC130 row and test;
- 0x00BDC450;
- 0x00BDC3C0.

## Landing order
Independent: no pending run touches this header, and the table line does not overlap.
