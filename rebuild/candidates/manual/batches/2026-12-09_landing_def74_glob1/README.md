# Landing def74_glob1 (2026-12-09, account A, agent DEF74)

Naming-queue run, seven rows, data respells only (selves and bytes unchanged): made-up global spellings give way to the names both PDBs carry.
- 0x01375740 `g_tutorialsEnabled` -> `?GEnableTutorials@NGlobalConsole@@3_NA` (binder 0040bb30; queue line c-13882).
- 0x013C5A74 / 78 `g_RegisteredEntryCursor` / `g_RegisteredEntryLast` -> `?g_HeadPendingLoadedGlyphs@NStreamingFontBankGlobals@@3KA` /
  `?g_TailPendingLoadedGlyphs@...@@3KA` (binder 009a60d0; B's acctB_b12b10 name-fix request for this A row).
- 0x013CD550 `g_CosTable` -> `?GFastCosTable@@3PAMA` (five rows); in passing 0x013CB530 `g_ArcCosTable` -> `GFastArcCosTable` in the same rows
  (seven rows outside the run still declare the old spelling; that queue line stays partial).
- Table: 4 deletes, 0 adds (every new spelling already bound). Census: every code user of a deleted spelling is a run row (the coordinator's
  grep found only comment mentions elsewhere). Tracker: 01375740, 013c5a74, 013c5a78, 013cd550 split_fixable -> agree_pdb.
Inherited from HEAD: three NEQ pick-any vector<unsigned long> copies in 00aa0fa0 / 00aa2110.
Flag: 009a60d0 keeps made-up `g_RegisteredEntries` / `g_RegisteredEntryCount` (no queue line).
