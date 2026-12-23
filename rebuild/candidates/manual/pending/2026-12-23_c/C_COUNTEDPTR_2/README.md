# C_COUNTEDPTR_2: the release of a counted pointer has retail's body in 42 more rows

Account C kit (builder CB2), from plan C6, group COUNTEDPTR_OPTIN. 42 rows, one existing opt-in line in each; no shared header, compiler flag or name changes. Built with `respell_batch.py prep / build` (identity lines in `logs/HAND.tsv`, edits in `logs/edits.patch`). Built at f8d65c4609; pre-check and step 5 of the gate repeated at c70985a405. It needs no other open kit; its twin for the deleter, C_COUNTEDPTR_1, has landed.

## 1. What changes, and why

**Problem.** These rows hold a copy of CCountedPointer<T>::ReleaseData whose bytes differ from the landed function: the default body in engine/CCountedPointer.h is not the one that retail compiled. The copy is pick-any and could stand in a link in place of retail's.

**Edit.** `#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA` before the first include, in all 42 rows. The copies then equal the landed rows byte for byte.

**Copies that become equal to the landed row: 43** (+ marks a copy that the object did not have before).

| Landed row | Function | Rows of the kit | Bytes: copy at HEAD / landed row | Differing copies in COPIES.tsv |
|---|---|---|---|---|
| 0x0041BB30 | CCountedPointer<CTexture>::ReleaseData | 0x009FC950 0x009FCA40 | 53 / 53 | 5; left: 0x00429A62 0x0041E6D3 0x0055FEC0 0x00A69DA0 |
| 0x004C1B20 | CCountedPointer<C3DMeshStats const>::ReleaseData | 0x00A36010 | 53 / 53 | 2; left: 0x004C3380 |
| 0x0050D5B0 | CCountedPointer<CAFile>::ReleaseData | 0x00A5B210 | 53 / 53 | 10 |
| 0x00824390 | CCountedPointer<CContainmentVolume>::ReleaseData | 0x00A2E9A0 0x00A33050 0x00A33250 0x00A333A0 0x00A335E0 0x00A33670 0x00A33A70 0x00A34260 0x00A34420 0x00A34820 0x00A34D80 0x00A35010 0x00A5ACC0 0x00A5AE00 0x00A703C0 0x00A70540 0x00A707D0 0x00A708E0 0x00A70A10 0x00A70AB0 0x00A71220 0x00A71370 0x00A71880 0x00A71910 0x00A71B40 0x00A71BE0 0x00A728F0 0x00A729B0 0x00A72AA0 0x00A72B10 | 53 / 53 | 29; left: 0x00A32960 |
| 0x009E29C0 | CCountedPointer<CFontDataBank>::ReleaseData | 0x009E3090 | 53 / 53 | 2; left: 0x009E2E30 |
| 0x00AF5E10 | CCountedPointer<NParticleEngine::CPSCBase>::ReleaseData | 0x00AF6D90 0x00AF7570 | 53 / 53 | 5; left: 0x00AF4530 0x00AF6010 0x00AF4EE0 |
| 0x00B8E770 | CCountedPointer<CVertexBufferWin32>::ReleaseData | 0x00B8EF60 0x00B8F950 | 53 / 53 | 4; left: 0x00B8DCD0 0x00B8EC10 |
| 0x00B953E0 | CCountedPointer<CEngineSceneGrid>::ReleaseData | 0x00B94BF0+ 0x00B96280 | 53 / 53 | 0; none left |
| 0x00B959F0 | CCountedPointer<CEngineSceneMap>::ReleaseData | 0x00B94BF0 0x00B95AA0 | 53 / 53 | 2; none left |

The last column is the count in account A's list `name_risk/COPIES.tsv`, which was made at an earlier state than this kit; so it can differ from the number of rows here (0x00824390: 29 there, 30 rows of the kit and 1 left; 0x0041BB30: 5 there, 2 rows and 4 left). "left" names the rows that this kit does not change.

**Plan entries.** Plan C6 (`agents/C/plans/C6/EDITS.tsv`): 42 entries closed, all CCOUNTEDPOINTER_RELEASEDATA.

**Two planned rows are out (`LEFT.tsv`).** The edit is right in both, but step 6b of the gate stops at the function of the row itself: the row defines it as a plain, strong function while other landed rows hold a pick-any copy of it.

- 0x00A32960, the copy assignment of C3DMeshVolume: 27 landed rows hold the compiler's own copy. Both PDBs mark the assignment as made by the compiler, so the row has to become pick-any in a kit of its own.
- 0x00A69AD0, CManagedTexture::Release: 0x00A69F70 holds a copy, because retail expands the function there. All three PDBs take it from the object of its own source file, lib_texture_manager_2, so both functions belong into one unit.

## 2. Evidence

Every row was compiled at HEAD and with the kit, and the two objects were compared section by section. The function of the row itself is byte-equal in all 42 rows (LEAFEQ.tsv); so is every other function that the tables here do not name.

**Copies that become equal.** Each was compared with the landed row's own object: same bytes, same relocations, same names behind them.

One point that the tables do not show: 0x00B94BF0 now also emits CCountedPointer<CEngineSceneGrid>::ReleaseData, which it had inlined before; the new copy equals the landed 0x00B953E0.

In 11 rows the comment line `// Flags: /Gr` was out of date: the catalog compiles them without flags, and so did HEAD's own object. It now reads `// Flags: none` (0x00A33050 0x00A33250 0x00A34420 0x00A34820 0x00A5ACC0 0x00A703C0 0x00A70540 0x00A70AB0 0x00A71BE0 0x00A728F0 0x00A729B0). No compiler flag changes.

## 3. Checks

- Build: 42 rows proven, 42 unchanged leaves, 0 lines left. Behaviour tests of the rows: 42 PASS (`logs/kit_tests.log`).
- Pre-check with LAND_PRE=1 (`logs/precheck.log`): passed; no residual binder, no move, strict headers and strict leaves refuse no row.
- The kit renames nothing, so it leaves no orphan spelling. Table lines only add the rows' own proven spellings where the table did not have them.
- Copies without a home and copies that differ from their home, with the pk_all.py of 3244233fb4: none in the 42 rows that the kit gains or changes.
- Full gate: `logs/land_check.log`.

**Not checked.** Copies of the same functions in rows outside this kit are not touched (last column of the table).

**Changed `// Leaf:` comments.** Six rows had only a part of their name in that comment; it now holds the full name that the row's object already had (no name changes): 0x00A33670, 0x00A33A70, 0x00A36010, 0x00A71220, 0x00AF6D90 and 0x00B8F950.

## Landing

- Queue subject: land: 42 rows hold retail's release of a counted pointer
- Body: 42 rows held a copy of CCountedPointer<T>::ReleaseData whose bytes differ from the landed function. They now take the existing opt-in of engine/CCountedPointer.h, and the copies equal the landed rows. No function of a row, no name and no header changes.
