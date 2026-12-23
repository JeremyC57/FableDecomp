# B_LINKREPAIR_2: 16 rows, the allocator table, the range compressor's statics and GossipInteractions with their real owner and size

Account B link-first kit (B6), sheet LINKREPAIR_ENGINE, for eight rows of LINK_ROWS_TO_REPAIR.tsv: 0x009F2550, 0x009F2660, 0x0090D030, 0x00F39ED0, 0x00F3A2E0, 0x00F3A5D0, 0x00F3A710 and 0x00F3A890. Built at 411006d263. Gated at 103f6e0d3c.

**Problem.** The rows refer to data by made-up names, without a size or from the wrong start, so the link cannot give it a home.

| Address | Before | Now |
|---|---|---|
| 0x01396868 | `g_AllocatorInfo[]`; 0x009F2550 and 0x009F2660 used a second table that began 24 bytes later | `CMemoryAllocator::AllocatorInfo[30]`, protected static, 840 bytes |
| 0x013AC944 | `g_RangeCompressorByteMasks[]` | `CRangeCompressor::BlockSizeMasks[5]`, private static, 20 bytes |
| 0x0143E970, 0x0143E978 | `g_RangeDecompressTime`, `g_RangeDecompressBytes` | `CRangeCompressor::TotalDecompressTime` (double), `TotalDecompressData` (long), private statics |
| 0x0138C408 | `GossipInteractions[]` | `GossipInteractions[9]` |

**Fix.**
- **Allocator table.** The ten rows that use it, 0x009F20B0, 0x009F2310, 0x009F2390, 0x009F2400, 0x009F2450, 0x009F2500, 0x009F2550, 0x009F2610, 0x009F2660 and 0x009F2920, take engine/CMemoryAllocator.h, and their local models are gone.
- **Range compressor.** The five rows take engine/CRangeCompressor.h.
- **0x0090D030** gets the number of elements. It indexes the table with this_sex * 3 + their_sex, 3 by 3.

**Names.** All four new names are in Ego_r.pdb, FableWin.pdb and Ego_d.pdb: `?AllocatorInfo@CMemoryAllocator@@1PAUCAllocatorInfo@1@A`, `?BlockSizeMasks@CRangeCompressor@@0PAKA`, `?TotalDecompressTime@CRangeCompressor@@0NA` and `?TotalDecompressData@CRangeCompressor@@0JA`. The descriptive lines of the four old names go. `GossipInteractions` is in no PDB name set and keeps its descriptive line; the bound does not change its symbol.

**Data relocations (DATA_ADDEND.tsv).** In 0x009F2550 and 0x009F2660 name and offset change together: the old table began at 0x01396880, the member PAllocator of record 0, and the real one begins 0x18 bytes before it. Both spellings give the same retail byte. The builder cannot prove that, so the two rows are staged by hand (EXTRA_RULES, "DATA_ADDEND rows in the build step"), and gate step 7d proves them. The accepted relocations, two in all; the evidence is the static member in the three PDBs and its 28-byte record in Ego_r.pdb with PAllocator at +0x18:

| Row | At | Before | Now | Retail |
|---|---|---|---|---|
| 0x009F2550 | +0x20 | `g_subAllocators_01396880` | `AllocatorInfo` + 0x18 | 0x01396880 |
| 0x009F2660 | +0x1D | `g_subAllocators_01396880` | `AllocatorInfo` + 0x18 | 0x01396880 |

**Headers.**

| Header | Change |
|---|---|
| engine/CMemoryAllocator.h, under FABLE_RETAIL_CMEMORYALLOCATOR_CTOR | not add-only: the global struct CAllocatorInfo and the global table go; the nested struct and the static member come |
| engine/CMemoryAllocator.h | opt-in FABLE_RETAIL_CMEMORYALLOCATOR_STATISTICS: three declarations |
| engine/CRangeCompressor.h | opt-in FABLE_RETAIL_CRANGECOMPRESSOR_BLOCKSIZEMASKS: the three private statics; the size assert is pinned to its old line number (FABLE_STATIC_ASSERT_AT), so 0x00BE7D70, which does not define the opt-in, sees the text it saw before |
| stlport/fable_containers.h | opt-in FABLE_RETAIL_STLP_VECTOR_ULONG_RESIZE_ERASE_SIZE_OWNERS: the copies of vector<unsigned long>::resize 0x00464931 and erase 0x0046496F get the bytes of their homes; used by 0x00F3A5D0 and 0x00F3A710. It needs FABLE_RETAIL_STLP_VECTOR_ULONG_ERASE_COPY_PASS27; without it the compile stops with C2065 and names the missing define |

Account A agreed to the change of engine/CMemoryAllocator.h. Seven files define FABLE_RETAIL_CMEMORYALLOCATOR_CTOR and see another text:

| File | Result |
|---|---|
| source of 0x009F20B0, source of 0x009F2450 | rows of this kit |
| sources of 0x009A0AE0, 0x009F1F90 and 0x0122A9A0 | same object as with the header of HEAD, byte for byte except the time stamp (`logs/SAMEOBJ.tsv`); they do not use the table |
| tests of 0x0122A9A0 and 0x009AF7A0 | compiled, linked and run: PASS |

The tests of 0x009A0AE0 and 0x009F1F90 were run too: PASS (`logs/hdrtests.log`). The builder preprocessed all 27,902 landed rows that include one of the three headers, directly or through another header, source and test, against the old and the new tree. The text of 17 differs: 13 rows of this kit and the four landed rows 0x009A0AE0, 0x009AF7A0, 0x009F1F90 and 0x0122A9A0 of the table above. 0x00BE7D70 includes engine/CRangeCompressor.h without the opt-in; its source and its test see HEAD's text. The four landed rows keep their files; gate steps 4 and 7d grade them again and compare the graded function with HEAD's (LEAFEQ.tsv).

**No old name stays.** After the kit `g_AllocatorInfo` and `g_subAllocators_01396880` stand nowhere in rebuild/src, rebuild/tests and rebuild/include (grep on the built tree: 0 files).

**Homes.** No home changes from strong to pick-any.

**Tests.** The tests of 0x009F20B0, 0x009F2400, 0x009F2500 and 0x009F2610 have a copy of the table under the old name and are respelt. The others are unchanged. All 16 pass.

**Proof.** Every edited row grades RELOCATION_MATCH, and its graded function equals HEAD's under the respelt names (LEAFEQ.tsv).

**Leaf lines.** 0x009F2390 had no `// Leaf:` line and has one now. 0x009F2390, 0x009F2660 and 0x00F39ED0 had a short leaf in self_symbols.tsv; it is the full symbol now.

**Debt.** None.

**Census.** The residual-text census was run for rows without a cache entry at HEAD: 0x009D61F0 0x00A02220.

**Left.**
- 0x00F3A890 keeps its copies of 0x0046496F, 0x0045BC09 and 0x00464931 (vector<unsigned long>), which differ from the homes as at HEAD, and its strong copies of 0x00F3A270, 0x00F3A5D0 and 0x00F3A710.
- 0x0090D030 keeps five copies that differ from their homes as at HEAD (0x0041CCE4, 0x007304C0, 0x0090DFB0, 0x0090E4A0, 0x005CC447); they belong to B_ANIMFILTER.
- 0x009F2310 calls 0x00A66750 as `ReleaseAllocator`; the home has another name.
- `g_allocatorLock` 0x013CAA70 keeps its descriptive name.

**Moves.** EXPECTED_MOVES.tsv (5).

## Landing
- Queue subject: `land: 16 rows, the allocator table and the range compressor's statics take their PDB names and sizes, 5 tracker moves`
- Body: `Link-first (account B, B6, kit B_LINKREPAIR_2): CMemoryAllocator::AllocatorInfo[30], CRangeCompressor::BlockSizeMasks[5], TotalDecompressTime and TotalDecompressData replace made-up globals in 15 rows, and 0x0090D030 declares GossipInteractions[9]. This closes the open data names of eight rows of LINK_ROWS_TO_REPAIR.tsv. engine/CMemoryAllocator.h loses the wrong global table (agreed with account A); the objects of its other users are unchanged.`
