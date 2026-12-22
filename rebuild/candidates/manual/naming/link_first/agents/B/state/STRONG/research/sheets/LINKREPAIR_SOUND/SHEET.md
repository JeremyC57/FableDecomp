# LINKREPAIR_SOUND: 00c33770 00c3ff90 00c6bdc0 00c6be60 (lane B)

src/ = 8 whole row files; include/engine/CSalHrtf.h = the shared header; tests/ = 4 tests; rows.tsv, tables.tsv.
READ = seen in Fable.exe, an SDK object or a source. MEASURED = compiled here. INFERRED = concluded.
All drafts MEASURED at the row flags: RELOCATION_MATCH, as at HEAD; every relocation points at the address named below.

## Names (GameCODA SDK 2.10, CODA/lib/Win32/CODAApi.lib; types from CODAApiDbg.lib). No PDB has any of them.
| address | symbol | object, linkage there | size | evidence |
|---|---|---|---|---|
| 012b5e10 | _filterIndexTable | Filter3d.obj (C source), static | unsigned short [121 * 31], 7,502 | all bytes equal; read by _filter3dGetIndex where 00c3ff90 reads it |
| 012b9610 | _itdTable | SalMacroFx.obj, static | unsigned char [61][31], 1,891 | all bytes equal; read by macroFXGetITD where 00c6bdc0 reads it |
| 012b9d78, 012bc578 | _macroFXNearGain, _macroFXFarGain | SalMacroFx.obj, static | float [32][80] each | all bytes equal; read by SAL_CalcMacroFxGains |
| 01443000 | _filter44 | ApiHrtfFullHQ.obj, static, section _PDATA | FirFilter [2222] | same section name and record count; 116-byte records there, 52 in retail |
| 0143bc18, bc1c, bc20 | _g_HRTFMode, _g_pFilterLib, _g_pFilterLibHeadphones | Filter3d.obj, global | 4 each | three C globals, not one record |
| 00c33770 | _CODA_HRTFFull@0 | ApiHrtfFullHQ.obj | 26 (SDK 31) | see below |
| 00c3ff90 | _filter3dGetIndex | Filter3d.obj, static | 318 = 318 | int (float fAzimuth, float fElevation) |
| 00c400d0 | _filter3dGetFilterPair | Filter3d.obj | 256 = 256 | void (int, float, float, const FirFilter**, const FirFilter**) |
| 00c6bdc0 | ?macroFXGetITD@@YAIMM@Z | SalMacroFx.obj, static | 146 = 146 | unsigned int (const float, const float) |
| 00c6be60 | ?SAL_CalcMacroFxGains@@YAXMMMMPAM@Z | SalMacroFx.obj | - | landed name confirmed |

A's findings, checked against the object:
- The four globals and _filter44: right. The four HRTF functions have the same 31 bytes: right. Retail has 26 because it stores one table address twice.
- "52-byte blocks" is retail's size. The SDK's filter44 has 116-byte records (57 coefficients and timeDelay), and a second table filter44h for headphones.
- _CODA_HRTFFull@0 is also my choice, for another reason: the stored mode 1 is HRTF_FULL (SDK enum). The SDK example A cites is not in our copy of the SDK (only the two libraries are there), so I could not check that part.

## 2222 records, not 2221
A's list says [2221]. The SDK array has 2222 = 2 * 1111 (its Dbg assert: index < 2 * FILTER3D_NUM_FILTERS). The largest index in the table is 2220 and
00c400d0 also returns index + 1; retail's record 2221 holds data. 2222 * 52 = 115,544 bytes, up to 0145F358.
The 23,364 bytes behind it in _PDATA (section size 138,908) are all zero and nothing known uses them.

## Linkage and symbols (MEASURED with a use and a definition)
filter44, filterIndexTable, itdTable and the two gain tables are static in the SDK. A static cannot be reached from another object, so in our build
declaration and definition must both be external: `extern "C" const T name[N]`. In the object this gives the SDK's own spelling, storage class External, not Static.
The definition needs `extern "C"` too, or a const array in C++ becomes a private one. filter44 needs `#pragma const_seg("_PDATA")` in a C++ data part.

| declaration | symbol, same in use and definition |
|---|---|
| extern "C" const FirFilter filter44[2222] | _filter44 |
| extern "C" const unsigned short filterIndexTable[121 * 31] | _filterIndexTable |
| extern "C" const unsigned char itdTable[61][31] | _itdTable |
| extern "C" const float macroFXNearGain[32][80] | _macroFXNearGain |
| without "C": const unsigned short [N] | ?filterIndexTable@@3QBGB (also for []) |
| without "C": const unsigned char [61][31] | ?itdTable@@3QAY0BP@$$CBEA (not const: ?itdTable@@3PAY0BP@EA) |
| without "C": const FirFilter [2222] | ?filter44@@3QBUFirFilter@@B |

The number of elements (outer bound) is in none of these symbols.

## Point for A: gen_data.py closes none of the three by the new declaration alone (READ in the tool; its named_type() run on the names)
- It takes neither size nor bound from a declaration, and a `_X` name tells it no type. Words that look like addresses then stay undecided:
  316 in filterIndexTable, 34 in itdTable, 5,384 in filter44. All of them are numbers; the two gain tables have no such word.
- So it needs size and "numbers only" for these three from the declaration (7,502 / 1,891 / 115,544 bytes), and a part for _PDATA.
- The C++ spelling would help only filterIndexTable's element type, not its size. I kept the SDK spelling, as g_HRTFMode already has it.

## Header
engine/CSalHrtf.h (exists: HrtfMode, g_HRTFMode) gets a block under FABLE_RETAIL_FILTER3D: FirFilter, the two pointers, filter44, filterIndexTable, three functions.
Its only includer today, 00c3f9d0 and its test, does not define the macro; the row regrades RELOCATION_MATCH.
itdTable and the gain tables stay in their two rows.
The same 52-byte layout exists under other names:
- SDirectionFilter, local in 00c400d0 and 00c6d150, forward in 00c71270 and 00c708a0: all four gone with these drafts.
- SUnprovenImpulse52 in 00c70f80 00c705b0 00c71120 00c70750 (all free). It is in the self of 00c70f80 and 00c705b0 and in two callee spellings
  (00c78970, 00c7ba00), so it is a separate change: not drafted.

## Order and claims
- One batch: 00c33770 00c3ff90 00c400d0 00c6d150 00c71270 00c708a0 with the header. 00c6bdc0 and 00c6be60 are a second, independent pair.
- To claim: 00c400d0 00c6d150 00c71270 00c708a0 (no claim, not in flight). 00c3f9d0 is A's and needs no edit.
- 00c1c1a0 left out (A, GEN_SDK_3). Until that lands its call ?InitTimerGlobals@@YAXXZ is defined by no row; it needs the binding line and the alias table.
- If only the four listed rows may change: 00c400d0 still names g_record_0143bc18, so that address would keep two names.

## Tests
New spelling needed: 00c33770, 00c400d0 (both now linked to the row object), 00c6bdc0, 00c6d150: all four PASS. No change: 00c3ff90 00c6be60 00c71270 00c708a0.

## Open
- Retail's own name for its 25-coefficient table is not in the SDK; filter44 is the nearest (one source).
- 00c3ff70 (RoundHalfDownToLong) is sal_ftoi in Filter3d.obj, but ds_ftoi has the same bytes: name left. 00c3ff90 keeps its external copy of it, as today.
- kOctaveScale and kLevelScale in 00c6bdc0 and 00c6be60 are poor names, left because they have binding lines.

STATUS: ready to build
CHECKED AT c33aad944bb0458aaaecbf2f1c2093a0fc9da9bb (wt_coord)
