# Landing fix5_r2 (2026-12-10, account A, agent FIX5): 0x00BDD0E0 CEngineLandscapeMap::OpenStaticMap, now byte-exact

The row was in the landed catalog but never byte-matched (DIFFER(328v292) non-strict, LEAF_MISMATCH strict; full scan 2026-12-09). Ruling
RN-FIX1-1 option (a): a local Ego_r-layout model of the quarantined class. RELOCATION_MATCH PASS non-strict and strict, no warnings; new test.
- Self respelled to the PDB `?OpenStaticMap@CEngineLandscapeMap@@QAEXPAVCEngineStaticMapFileBlockManager@@AAVCDataInputStream@@@Z` (caller
  0x00B41E50 already binds it); the manager is typed as the shared engine/CEngineStaticMapFileBlockManager.h class.
- Header (add-only, default-off; ppid 90 same, 0 differ): engine/CEngineStaticMapFileBlockManager.h
  FABLE_RETAIL_CENGINESTATICMAPFILEBLOCKMANAGER_GETASYNCBANKENTRY declares the inline GetAsyncBankEntry (FableWin spelling; one PDB name set).
- Table: add `?Load@CEngineTexturePalette@@QAEXAAVCDataInputStream@@@Z` -> 00bf9290 (witness 00bdd0e0).
- T3: nf491 0x00BDD0E0 closed (the row no longer includes candidates/landscape_map_open_compiled.h).
- Debt: candidates/landscape_map_open_compiled.h stays (0x00BDC130, 0x00BDC450, 0x00BDC3C0 include it).
