# B_LINKREPAIR_1: 8 rows, the HRTF filter and MacroFX tables of the sound library get their real types, sizes and names

Account B link-first kit (B6), sheet LINKREPAIR_SOUND, for four rows of LINK_ROWS_TO_REPAIR.tsv: 0x00C33770, 0x00C3FF90, 0x00C6BDC0 and 0x00C6BE60. Built at 18844bd675. Gated at 8828bb1c32. One header opt-in, off by default, and one new header.

**Problem.** The link has three open data names, because the rows declare the data without its size or as something it is not.

| Address | Before | Now |
|---|---|---|
| 0x01443000 | `CAnchor_01443000 g_anchor_01443000`, 4 bytes | `const FirFilter filter44[2222]`, 115,544 bytes, the start of retail's section _PDATA |
| 0x012B5E10 | `g_DirectionFilterTable_012b5e10[]` | `const unsigned short filterIndexTable[121 * 31]`, 7,502 bytes |
| 0x012B9610 | `g_frequencyTable[][31]` | `const unsigned char itdTable[61][31]`, 1,891 bytes |

**Fix.**
- **One place for each table.** engine/CSalHrtf.h declares `filter44` and `filterIndexTable`, the new engine/SalMacroFx.h declares `itdTable`, `macroFXNearGain` (0x012B9D78) and `macroFXFarGain` (0x012BC578), each with full type and size.
- **0x0143BC18 is three variables**, not one record: `g_HRTFMode`, `g_pFilterLib` (0x0143BC1C) and `g_pFilterLibHeadphones` (0x0143BC20). 0x00C33770 and 0x00C400D0 used the record.
- **Callers.** 0x00C6D150, 0x00C708A0 and 0x00C71270 call 0x00C400D0 with the shared `FirFilter`; their local `SDirectionFilter` is gone.
- **One definition.** 0x00C6BE60 needs the body of 0x00C6BDC0 in its unit and defined it a second time, strongly. Both stand in a row in retail and in the SDK object. The file of 0x00C6BDC0 has both now, and 0x00C6BE60 is a thin row of it.

**Names.** All from one source, the GameCODA SDK 2.10 (CODAApi.lib, types from CODAApiDbg.lib); no PDB has any of them. Eleven descriptive lines (7 new, 4 replaced), basis one-source:gamecoda-sdk.

| Address | Name | SDK object |
|---|---|---|
| 0x00C3FF90 | `_filter3dGetIndex` | Filter3d.obj |
| 0x00C400D0 | `_filter3dGetFilterPair` | Filter3d.obj |
| 0x00C6BDC0 | `?macroFXGetITD@@YAIMM@Z` | SalMacroFx.obj |
| 0x012B5E10, 0x0143BC18, 0x0143BC1C, 0x0143BC20 | `_filterIndexTable`, `_g_HRTFMode` (landed name), `_g_pFilterLib`, `_g_pFilterLibHeadphones` | Filter3d.obj |
| 0x012B9610, 0x012B9D78, 0x012BC578 | `_itdTable`, `_macroFXNearGain`, `_macroFXFarGain` | SalMacroFx.obj |
| 0x01443000 | `_filter44` | ApiHrtfFullHQ.obj |

- 0x00C33770 keeps `InitTimerGlobals`, because its caller 0x00C1C1A0 (GEN_SDK_3) still binds that name. Its SDK name is `_CODA_HRTFFull@0` (ApiHrtfFullHQ.obj): four SDK functions have this code, `_CODA_HRTFFull@0`, `_CODA_HRTFFullHighQuality@0`, `_CODA_HRTFHorizontal@0` and `_CODA_HRTFHorizontalHighQuality@0`, and the first fits best because the mode stored, 1, is HRTF_FULL. Its `// Leaf:` line and its line in self_symbols.tsv have the full symbol `?InitTimerGlobals@@YAXXZ` now, not the short name.
- 0x00C6BE60 keeps its name `SAL_CalcMacroFxGains`; the SDK object defines the same symbol.
- In the SDK the five tables and the functions 0x00C3FF90 and 0x00C6BDC0 are private to their files. Here each has a user in another row, so they are external; `extern "C"` gives the tables the SDK's own symbols.

**Data relocations (DATA_ADDEND.tsv).** In 0x00C33770 and 0x00C400D0 name and offset change together: the record + 4 and + 8 become two variables at offset 0. Both spellings give the same retail byte. The builder cannot prove that, so the two rows are staged by hand (EXTRA_RULES, "DATA_ADDEND rows in the build step"), and gate step 7d proves them. The accepted relocations, four in all; the evidence is the SDK symbol and the landed `_g_HRTFMode` at the start of the old record:

| Row | At | Before | Now | Retail |
|---|---|---|---|---|
| 0x00C33770 | +0x10 | `g_record_0143bc18` + 4 | `_g_pFilterLib` | 0x0143BC1C |
| 0x00C33770 | +0x15 | `g_record_0143bc18` + 8 | `_g_pFilterLibHeadphones` | 0x0143BC20 |
| 0x00C400D0 | +0x1F | `g_record_0143bc18` + 8 | `_g_pFilterLibHeadphones` | 0x0143BC20 |
| 0x00C400D0 | +0x5F | `g_record_0143bc18` + 4 | `_g_pFilterLib` | 0x0143BC1C |

**Evidence for the tables.** `filterIndexTable`, `itdTable` and the two gain tables are byte for byte those of the SDK objects, and the same functions read them at the same places. `filter44` has 2,222 records in the SDK too, 1,111 directions with a left and a right record. Retail's record is 52 bytes (25 coefficients and the delay) where the SDK's has 116 (57 coefficients). LINK_ROWS_TO_REPAIR.tsv says 2,221, from the largest index 2,220; 0x00C400D0 also returns index + 1, and record 2,221 holds data in the exe. All bytes behind it in _PDATA are zero.

**Headers.**

| Header | Change |
|---|---|
| engine/CSalHrtf.h | opt-in FABLE_RETAIL_FILTER3D: `FirFilter`, the two pointers, `filter44`, `filterIndexTable` and two functions; it also opens the block with `g_HRTFMode` |
| engine/SalMacroFx.h | new: the three tables |

The builder preprocessed all landed rows that include an edited header, source and test, against the old and the new tree: 10 rows, and the text of four differs, all of this kit (0x00C3FF90, 0x00C6D150, 0x00C708A0, 0x00C71270). The other six, 0x00C3F9D0 and the rows 0x01215280 to 0x012152B8 that belong to it, do not define the opt-in and see the text they saw before.

**Homes.** No home changes from strong to pick-any. 0x00C6BE60 becomes a thin row of 0x00C6BDC0: at HEAD its file defined 0x00C6BDC0 a second time, now the link has one definition of each. Its graded function, 226 bytes, equals HEAD's under the new names; the column still stays in edx across the call.

**Tests.** The tests of 0x00C33770 and 0x00C400D0 link the row object now instead of a copy of its text. Those of 0x00C6BDC0 and 0x00C6D150 take the new names. The others are unchanged. All 8 pass.

**Proof.** Every edited row grades RELOCATION_MATCH, and its graded function equals HEAD's under the respelt names (LEAFEQ.tsv).

**Debt.** None.

**Left.**
- 0x00C33770 takes `_CODA_HRTFFull@0` together with its caller 0x00C1C1A0, not in this kit.
- 0x00C70F80, 0x00C705B0, 0x00C71120 and 0x00C70750 use the same 52-byte record as `SUnprovenImpulse52`.
- 0x00C3FF90 keeps its second definition of 0x00C3FF70 as at HEAD. 0x00C3FF70 is `sal_ftoi` in the SDK, but `ds_ftoi` has the same bytes.
- `kOctaveScale` and `kLevelScale` in 0x00C6BDC0 are poor names for 1/3 and 1/6 per degree.

**Moves.** EXPECTED_MOVES.tsv (7).

## Landing
- Queue subject: `land: 8 rows, the HRTF filter and MacroFX tables of the sound library are declared with their real type, size and GameCODA name, 7 tracker moves`
- Body: `Link-first (account B, B6, kit B_LINKREPAIR_1): filter44[2222], filterIndexTable[121*31], itdTable[61][31] and the two MacroFX gain tables stand in engine/CSalHrtf.h and the new engine/SalMacroFx.h, which closes the three open data names of 0x00C33770, 0x00C3FF90, 0x00C6BDC0 and 0x00C6BE60. Names from the GameCODA SDK (one source). 0x00C6BE60 becomes a thin row of 0x00C6BDC0.`
