# Kit P2_BF_1: CBankFile takes its PDB spellings (the empty Notify virtuals, ReadRecoveryFile, EndUpdateEntries, and the binders of Align, EntryExists, GetEntryDataSize and the private callees), 9 rows, 9 tracker moves

Producer P2 (PLAN6, lane C units), queue unit class:CBankFile (symbol-map unit 002, 16 decisions; 10 taken here).
Built at 961bce6563 with `respell_batch.py prep` / `build --headers` (9 rows proven, 14 renames, 4 self respells, 0 left, tracker check
matches 9 moves). Gated at 961bce6563: `KIT_P2_BF_1_GATES_PASS`, 152 s (`logs/gate_P2_BF_1.log`).

- **Header.** engine/CBankFile.h gets two guarded, add-only declaration opt-ins (no layout change): `RECOVERYFILEPATH` (private
  `CWideString GetRecoveryFilePath()`, 0x009CBFE0) and `WRITEFILEINFORMATION_DECL` (private `void WriteFileInformation(bool)`, 0x009CE370,
  for a TU that does not take the WRITEFILEINFORMATION layout opt-in). The kit's own rows are the only includers that preprocess differently.
- **NotifyBankSize / NotifyEntryUpdated (0x009CBBF0, 0x009CBC10).** These are RTTI/vtable-identified empty virtuals, previously free
  `__stdcall` stand-ins (`?CBankFile_NotifyBankSize@@YGXHH@Z`, `?CBankFile_NotifyEntryUpdated@@YGXHHH@Z`). They are rewritten as the
  protected CBankFile members on the header (STATICBLOCKS_TEXTURE_HELPERS). Leaf EQ.
- **ReadRecoveryFile (0x009D0380).** The self row drops its local `CBankFile_Retail` for the header (STATICBLOCKS + READENTRIES_PASS26 +
  READFILEINFORMATION_PASS29 + RECOVERYFILEPATH), as the private `AAE_NK` member (the caller 0x009D0880 already spells it). Code bytes are
  unchanged. It calls the private PDB `GetRecoveryFilePath` (0x009CBFE0) and `ReadEntryList` (0x009CFBC0), and was the last stand-in binder
  of ReadEntryList.
- **EndUpdateEntries (0x009CEA70) and its binders.** The self row drops its local `CBankFile_Retail` / `CDiskFileCalls` / `CWideString` /
  `CAFile` models for engine/CBankFile.h (ENTRIES + EDITOR_ENTRY_UPDATE + WRITEFILEINFORMATION_DECL + RECOVERYFILEPATH), CDiskFileWin32.h and
  CAFile.h. EQ. It calls the private PDB `WriteFileInformation` (0x009CE370) and the non-const `GetRecoveryFilePath`. CreateWorldLevelWad
  (0x00502170) and AddCustomMorphTexture (0x00B2C4E0) call `?EndUpdateEntries@CBankFile@@QAEXXZ` through their existing PDB CBankFile
  declarations (was CBankFileAsync / CGraphicDataBank). Code bytes are unchanged.
- **Align, GetEntryDataSize, EntryExists binders.** SetupBuffer (0x009D52D0) drops its `CBankFileAsyncRetail` / `CBankFileAlign` models for
  a `CBankFileAsyncRetail : CBankFile` view of the critical section at +0x14C (ALIGN). GetAsyncEntry (0x009D58D0) derives its local
  `CBankFileAsync` from the shared CBankFile (ALIGN + ENTRYDATASIZE) and calls `CBankFile::GetEntryDataSize` (0x009CC240, its last stand-in
  binder) and `Align`. CLipSyncDataBank::BeginLoadingEntry (0x00A42AC0) derives from the shared CBankFile (ENTRYQUERY) and calls
  `?EntryExists@CBankFile@@QBE_NK@Z` (0x009CC190, its last stand-in binder). Code bytes are unchanged in all three.
- **Tables.** TABLE_CHANGES.tsv: 9 stand-in spelling deletes, 1 rewitness (Align: 0x009D5970 and P1's 0x009D6100 still spell
  `?Align@CBankFileAsync@@QBEKK@Z`) and 2 adds (the Notify virtuals). self_symbols: 4 self respells.
- **Checks.** Every edited row compiles byte-equal to retail (MATCH / RELOCATION_MATCH), and pk_all adds no new NEQ. Pre-existing at HEAD and
  unchanged: 0x009D0380 / 0x009D52D0 DIFFER at one.py's row length, 009c9fc0 `~CCountedPointer<CBankFileAsyncEntry>`, 0099a300 `~CAFile`,
  and the 00501d30 GetLevelFilesFromWorldFile NEQ. Strict step 4 (pl_regrade.py): the self rows pass. The 5 binders read HEADER_POLICY, with
  the same SHARED_HEADER_AVAILABLE warnings as their HEAD text (checked; HDR_AS_HEAD). A full header port of them is left for later kits.

**Addresses taken.** Self rows 009cbbf0 009cbc10 009d0380 009cea70 (lane C / P2; reserved.py free); binders 009d52d0 009d58d0 00a42ac0
00502170 00b2c4e0 (free).

**Tried and taken out (gate step 6b).**
- 009cbb90 Align self respell: landed rows 0x009CCCD0 / 0x009CE370 / 0x009CE8D0 emit pick-any copies of `?Align@CBankFile@@QBEKK@Z` (their
  same-TU inline Align), so a strong self is S2_CST-2. It would not move anyway (rewitness above).
- 009cc350 GetMaxEntryIndex: the header's inline EntryExists (ADDENTRYMULTIPLEFILES, retail's same-TU expansion) gives a new identical
  pick-any copy against the NODUPLICATES home 0x009CC190 (S2_SUBDEF-4).
- 009ce360 Close / 009cd850 CloseEntries: the destructor row 0x009CE180 defines the same-TU `CBankFile::Close` it inlines, so respelling
  0x009CE360 makes two strong definers. Writing the destructor's expansion out (`CloseEntries();`, EQ) drops the definition, but
  respell_batch cannot carry an edit that only removes a definition. Ruling asked.

Not taken: 009cbb80 / 009ccdc0 (binders 009d6100 / 00546140 are P1's), 009ccb20 WritePadding (binder 009cd330 is reserved), 009cc9f0
PrepareDataForInclusion (later kit).

**Moves (9).** 009cbfe0, 009cc190, 009cc240, 009ce370, 009cea70, 009cfbc0, 009d0380: split_fixable -> agree_pdb; 009cbbf0, 009cbc10:
rtti_identified -> agree_pdb.

## Landing
- Queue subject: `land: P2_BF_1, CBankFile takes its PDB spellings - the empty Notify virtuals, ReadRecoveryFile, EndUpdateEntries and the binders of Align, EntryExists, GetEntryDataSize, GetRecoveryFilePath, WriteFileInformation and ReadEntryList, 9 rows, 9 tracker moves (PLAN6 kit P2_BF_1)`
- Body: `ReadRecoveryFile and EndUpdateEntries leave their CBankFile_Retail stand-ins for engine/CBankFile.h, which gains two add-only declaration opt-ins (RECOVERYFILEPATH, WRITEFILEINFORMATION_DECL), and call the private WriteFileInformation, GetRecoveryFilePath and ReadEntryList. NotifyBankSize and NotifyEntryUpdated become the empty protected virtuals. The binders SetupBuffer, GetAsyncEntry, CLipSyncDataBank::BeginLoadingEntry, CreateWorldLevelWad and AddCustomMorphTexture call the CBankFile members instead of CBankFileAsync, CLipSyncDataBank and CGraphicDataBank stand-ins. Nine stand-in bindings are deleted. Built at 961bce6563: 9 moves to agree_pdb.`
