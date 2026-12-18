# Kit MC1_GCONSOLE_1: 3 new rows (the GConsole* commands 0x00413800..0x00413880), 1 self respell (0x009F0140), 2 add-only header opt-ins (missing-code round, MC1)

Producer MC1 (missing-code inventory, 2026-12-18). Base commit 5c853654f6 (origin/FullDecomp). Gated in a clean clone by the shared
`coordinator/kit/land_check.sh`: `logs/land_check.log`, last line `KIT_MC1_GCONSOLE_1_GATES_PASS`. Nothing committed.

## What the kit does
- **3 new manifest functions** (NEW_ROWS `manifest = add`, BOUNDS.tsv, LABELS.tsv, SELF_SYMBOLS.tsv). These are the three classless
  console commands that the landed InitialiseConsoleVariables 0x00413C50 registers and already declares. reloc_bindings.tsv binds each
  spelling to its address. The three are **RELOCATION_MATCH** and their tests PASS.
- Names: every spelling is in both the Ego_r.pdb and FableWin.pdb name sets. The tracker already reads the three as agree_std.

| address | bytes | row |
|---|---:|---|
| 0x00413800 | 64 | GConsoleSetLevel: `GForceLevel = args[0].GetString().ToWideString();` |
| 0x00413840 | 64 | GConsoleSetStartingHolySite: the same, on GForceStartingHolySite |
| 0x00413880 | 71 | GConsoleEnableCodeSectionLoading: `CTBaseSingleton<CCodeSectionManager>::Get().SetEnableSectionLoading(args[0].GetBool())` |

- **Self respell of the landed row 0x009F0140** (FILES.tsv `replace` at the same path, RENAMED.tsv, MANIFEST_RELABEL.tsv, ORACLE_EDITS.tsv,
  OWNERS.tsv). The row used to define the placeholder `?M@C_009f0140@@QAEXE@Z` on a local struct; the manifest called it
  `_global::SetMember_byte0x28_009f0140`. It now defines `?SetEnableSectionLoading@CCodeSectionManager@@QAEX_N@Z` (Ego_r + FableWin), the
  callee of row 0x00413880.
  - The row builds on `engine/CCodeSectionManager.h` with this kit's opt-in. It is a MATCH (10 bytes, stores SectionLoadingEnabled +0x28).
  - No landed object bound the old spelling: reloc_bindings.tsv has no line for it, and the gate's census reported 0 outside definers.
  - The landed test file is unchanged.
- **2 header edits** (FILES.tsv kind `replace`, with the HEAD sha1). Both are add-only declaration opt-ins, off by default, and only kit rows
  turn them on:
  - `engine/CGenericVar.h` `FABLE_RETAIL_CGENERICVAR_GETBOOL`: the inline `GetBool()`. The spelling ?GetBool@CGenericVar@@QBE_NXZ is in
    FableWin.pdb only (one PDB). Retail reads ValBool +0x14 in place.
  - `engine/CCodeSectionManager.h` `FABLE_RETAIL_CCODESECTIONMANAGER_SETENABLESECTIONLOADING`: the declaration of 0x009F0140.
  - The gate measured 42 includers: 2 differ, and both are kit rows.

## Gate notes
- Tracker: 1 expected move, 0x009F0140 standin -> agree_pdb.
- Header policy: 0 gained warnings. pk_all: EQ 1, NEQ 0, NOADDR 11 (unreached inline copies, unbooked: `logs/NOHOME_gained.txt`).
- Link: rows and owner both 0 LNK2005. vtgate2: no vftable.

## Landing
- Queue subject: `land: MC1_GCONSOLE_1, the three GConsole console commands get manifest rows and byte-matching sources and 0x009F0140 is respelt CCodeSectionManager::SetEnableSectionLoading, 4 rows (missing-code kit MC1_GCONSOLE_1)`
- Body: `InitialiseConsoleVariables registers GConsoleSetLevel, GConsoleSetStartingHolySite and GConsoleEnableCodeSectionLoading, but they had no manifest line. The new rows are plain C++ on fable_string.h / engine/CGenericVar.h / engine/CCodeSectionManager.h, with two add-only declaration opt-ins that only kit rows use. Their callee 0x009F0140 moves from a placeholder spelling to its Ego_r + FableWin name so the link resolves: 3 RELOCATION_MATCH + 1 MATCH, tests PASS, 1 expected tracker move, 0 LNK2005.`
