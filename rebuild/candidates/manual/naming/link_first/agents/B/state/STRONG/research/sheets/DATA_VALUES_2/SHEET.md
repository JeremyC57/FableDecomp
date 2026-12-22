# DATA_VALUES_2: first values of globals (6 rows), todB, and rows with the same mistake outside the list

First half: DATA_VALUES_1. 30 rows here: 7 of the list, 23 extra (22 need a claim, 00827e40 is A's).
rows.tsv, edits.patch, src/, test/ as in DATA_VALUES_1; tables.tsv = lines of the tables that change.
READ = read in Fable.exe, a source file, a PDB name list or a library. INFERRED = concluded. Nothing was compiled or run.

## Globals: every row becomes a declaration
No landed row other than those named here defines these variables. After the edit the definition with retail's first value comes from the generated data object of the link (A's gen_data.py), which makes a name only when no object defines it (READ in the tool; not run).

| row | variable (READ) | edit | does the row still find the name |
|---|---|---|---|
| 00828360 | g_RegionSearchID 013847BC, .data, first value 1, used by this function only | extern | bound already; test is self-contained. A SECOND DEFINITION stands in 00827e40, which is in A's flight list: it must become extern too, or the generator cannot make the name. The name is in no PDB list (descriptive) |
| 0088fc00 | ?TradingPriceMult@CTCAIScratchpad@@2MA 013833D4, .data, 1.0f | definition line deleted; engine/CTCAIScratchpad.h declares it | bound; test is self-contained. Readers 007743b0, 0088fc10 |
| 0099e260 | ?gApplicationLanguage@@3GA 0138E060, .data, 0x0409 | extern, as in engine/ErrorDialog.h | bound; test is self-contained. The other globals of the row are zero in retail and stay |
| 00aeaa00 | 01399508, .data, 3d888889 = 1/15. Ego_d.pdb: ?OneOverTickRate@NParticleEngine@@3MA | wrong name g_maxDrawDistance goes; extern float in the namespace | one binding line and one descriptive line change. The test links the row object, so it defines the variable itself |
| 00aea9f0 (optional) | 01399504, .data, 15. Ego_d.pdb: ?TickRate@NParticleEngine@@3JA | g_value_01399504 -> TickRate | one binding line. Unclaimed |
| 00c33400 | 0139C988, .data, 160 bytes = ?g_SalCaps@@3U_CCAPS@@A of engine/CodaCaps.h | own 160-byte block goes; the row becomes CODA_GetCaps | g_SalCaps is bound already (00c3db80) |
| 00c36150 | 0143FEAC is no variable: it is the import slot of KERNEL32 WaitForSingleObject | row rewritten as CSemaphore::Wait | __imp__WaitForSingleObject@8 is bound already (00caf8f0) |

### 00828360
The declaration must keep external linkage (the row header says why). INFERRED: extern and an uninitialised definition give the same code.

### 00c33400
- READ: CODAApi.lib _CODA_GetCaps@4 has the same 23 bytes with its relocation on g_SalCaps. One source, so a descriptive line is needed.
- Callers 00c1c030, 00c1c0b0, 00c1c1a0, 00c1c700 call it ?GetDefaultSettings@@YGXPAUCDefaultSettings@@@Z, a name no object defines today either. They are not drafted; respell them later so that the address has one name.
- Four other spellings of 0139C988 remain in landed rows: g_voiceCaps (00c43910, 00c449c0), g_UnprovenAudioConfig_0139C988 (00c418c0, 00c448a0), g_record_0139c988 (00c4d340).
- Smallest edit if the rename has to wait: only delete the last line and copy from g_SalCaps.

### 00c36150 (riskiest row of this sheet)
- READ: pushes the argument and [ecx], calls [0143FEAC], returns 1 when the result is 0x102 (WAIT_TIMEOUT). It is not a string comparison.
- READ: the class. 00c2a230 builds the object at +4 with the landed CSemaphore constructor 00c36120; 00c2a2a0 calls this row on the same member; 00c36140 and 00c36170 (CSemaphore::Release) are neighbours.
- The caller 00c2a2a0 calls it CWaitableHandle::Wait: draft included, needs a claim. If it cannot be claimed, use CWaitableHandle in the row instead.
- The test is new: it links the row object and uses a real semaphore (kernel32.lib by pragma, as in the 0098f0f0 test).
- File, module and pass pattern change (tables.tsv).

## todB: 764.6161886f -> 764.27118f
- READ: fsub dword [012BF260] = 443f115b in 00c90d40 (listed) and also in 00c9dd40 and 00c9ef70, which the list misses. INFERRED: it covers only functions that stay in the link.
- READ: libvorbis 1.0.1 lib/scales.h has 764.27118f. The multiplier 7.17711438e-7f is right.
- 00c90d60, 00c9dd60, 00c9e280, 00c9ef90 carry a copy of todB in their object: same edit. The checks of the tests still hold (0.345 for 1, 19.91 for 10).

## Unused + 0.5 inline: 13 experience rows, optional
006d6370 006d64b0 006d6590 006d65e0 006d6620 006d6770 006d67b0 006d6870 006d6ea0 006d6f60 006d7120 006d7570 006d7e70 hold the wrong inline but do not call it. READ: none of them loads 01237F00 in retail. No byte and no constant changes. Same for the stale comments of 006d8580, whose code is right.

STATUS: 7 list rows ready to build; 00827e40 needs A's edit; the other extra rows need claims
CHECKED AT 1b6add0e542aed79429b6f1321fd10a399771201
