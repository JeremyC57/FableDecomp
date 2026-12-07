# BEH55 run uCZ: CCompressorZlib::Decompress 0x00A3ABE0 and InternalDecompress 0x00A3AB00 on engine/CCompressorZlib.h (2 rows) + the 7 compressor slot lines

## Rows
- 0x00A3ABE0: BEH54's held port, unchanged (`?Decompress@CCompressorZlib@@UAEXPBXKPAXKAAVCCompressionInfo@@@Z`, Ego_r 0x00B95A30 + FableWin), was the
  made-up `CCompressorZlib_Retail` member. Calls the PDB InternalDecompress.
- 0x00A3AB00 (BEH54 lead): now `?InternalDecompress@CCompressorZlib@@QAEKPBXKPAXK@Z` (Ego_r 0x00B95950 + FableWin 0x031FB480; already bound here),
  installing the PDB private statics `?Alloc@CCompressorZlib@@CAPAXPAXII@Z` (0x00A3A9C0) / `?Free@CCompressorZlib@@CAXPAX0@Z` (0x00A3AA00) through
  the add-only opt-in `FABLE_RETAIL_CCOMPRESSORZLIB_ALLOCATORS` (declarations only). Was the made-up `CCompressorZlib_Retail` member calling the
  made-up free ZlibAlloc / ZlibFree. The static stream keeps its landed descriptive spelling `?g_staticInflate@@3USStaticInflateState@@A`
  (Ego_d has `?InflateStream@CCompressorZlib@@0Uz_stream_s@@A` + `?InflateInitialised@CCompressorZlib@@0_NA`: one PDB, no address; RULINGS_NEEDED).
  The test is unchanged (self-contained).

## Census (BEH54's hold): `evidence/census_rows.txt`, `evidence/census_scan.tsv`
107 landed rows: every source / test naming CCompressorZlib or CACompressor (71) plus every transitive includer of their headers; compiled at HEAD
(106 objects: 0x00C02470 `_z_inflate` is a vendor-library proof row that grades LIBRARY_MISMATCH here only because the zlib-1.2.1 tree is not under FABLE_THIRDPARTY in this sandbox; it has no compressor symbols), every relocation / defined symbol matching the compressor names scanned:
- `?Decompress@CCompressorZlib@@UAEXPBXKPAXKAAVCCompressionInfo@@@Z`: 0 definers (27 references, all vftable slots) -> no new NEQ copy.
- `?InternalDecompress@CCompressorZlib@@QAEKPBXKPAXK@Z`: 0 definers -> no new NEQ copy / LNK2005.
- the old self `?Decompress@CCompressorZlib_Retail@@...`: defined only by 0x00A3ABE0, referenced by none (0x009C7060's row-local
  `??_7CCompressorZlib_Retail@@6B@` uses v00 padding slots, no reference to it).
- `?InternalDecompress@CCompressorZlib_Retail@@...`: referenced only by 0x00A3ABE0, defined only by 0x00A3AB00 (both in the run).
- `?ZlibAlloc@@...`, `?ZlibFree@@...`, `?g_staticInflate@@...`: referenced only by 0x00A3AB00; a grep of every row source, test and header for ZlibAlloc | ZlibFree | g_staticInflate finds only 0x00A3AB00 (free functions need not name the class).

## Gates
- Grade, strict headers + strict leaf: 2 of 2 RELOCATION_MATCH + PASS. pk_all: 0 NEQ, 0 NOADDR on both.
- vtgate2 (VTG_EXTRA = SELF_SYMBOLS.tsv): run rows GATE2 OK. On the 34 landed emitters of `??_7CCompressorZlib@@6B@`
  (`evidence/vtgate2_emitters_head_vs_new.txt`): HEAD reads 27 slot-7 BADs at 00a3abe0, new none; the one remaining BAD object (CDataInputStream
  slots 0 / 2 / 3) is identical at HEAD.
- Retail callers: 0x00A3ABE0 has no E8/E9 site, one data pointer (vftable slot 7, 0x01245990; BEH54 evidence). 0x00A3AB00's callers bind
  the PDB spelling already (0x0051F480 etc.).
- hdrcheck2: CHANGED engine/CCompressorZlib.h, default and all 7 existing macros `=same`. Includer proof 43 SAME / 0 DIFF.
- Tracker (EXPECTED_MOVES.tsv): 00a3abe0 rtti_identified -> agree_pdb; 00a3ab00, 00a3a9c0, 00a3aa00 split_fixable -> agree_pdb. The same 4 moves with the 7 HAND lines applied (`logs/trksim2_with_hand.txt`).
- Witness (witsim, shadow with the run landed + HAND applied, EXTRA 0044b120): 8 of 8 table lines reproduced, the 7 slot lines from 0044b120
  (reproduced_slot 7); 0 of 3 rows miss a pair; control 0 not reproduced. This is the "verify after the land" of the 7 slot lines.

## Table
- TABLE_CHANGES.tsv: delete `?InternalDecompress@CCompressorZlib_Retail@@QAEKPBXKPAXK@Z`, `?ZlibAlloc@@YAPAXPAXII@Z`, `?ZlibFree@@YAXPAX0@Z`
  (their only referencers / definers are the run rows).
- HAND_TABLE_CHANGES.tsv: landing beh53's 7 skipped CACompressor / CCompressorZlib slot lines (witness 0044b120), applied after the land.
- T3_PULL.tsv: nf320 and nf321 (both 0x00A3ABE0's port, which this run is). land_check pre: the stock run stops at "no BEH55 claim line";
  with those two lines pulled and a claim line, the evidence copy passes pre (`logs/land_check_pre_evidence_t3pulled.log`).
