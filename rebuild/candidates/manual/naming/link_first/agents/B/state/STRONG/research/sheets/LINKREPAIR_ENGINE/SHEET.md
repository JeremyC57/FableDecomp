# LINKREPAIR_ENGINE: AllocatorInfo, BlockSizeMasks, GossipInteractions

All 16 drafts grade RELOCATION_MATCH at the row path with the catalog flags. Every own function has the bytes and relocation places of HEAD
(009f2550, 009f2660: the field value 0 became 0x18 because the table base moved from 01396880 to 01396868). Call targets: 258 references, 0 BAD.
No draft defines a class that has a shared header; twelve rows lose their local models.

## Names (compiled symbol = PDB symbol, checked in the objects)
- 01396868 `?AllocatorInfo@CMemoryAllocator@@1PAUCAllocatorInfo@1@A`. `@@1` = PROTECTED static, not private. The record is nested: CMemoryAllocator::CAllocatorInfo.
- 013ac944 `?BlockSizeMasks@CRangeCompressor@@0PAKA`, private static; retail holds 0, ff, ffff, ffffff, ffffffff.
- 0138c408 `?GossipInteractions@@3PAPBDA`: [9] does not change the symbol. In no PDB name set: its descriptive line stays.
- Read here: egod_carved_names.tsv (Ego_d) has the first two; struct_layouts_egor.tsv has the 28-byte record. Ego_r.pdb / FableWin.pdb, 840 and 20 bytes: from A's list, not read again.

## Kits
- a) All ten rows in one kit: 009f2550 009f2660 and 009f20b0 009f2310 009f2390 009f2400 009f2450 009f2500 009f2610 009f2920. Each one refers to this table.
- b) All five rows in one kit. c) Alone.

## Headers (header.patch, dry run clean)
- engine/CMemoryAllocator.h: under _CTOR the global struct, `g_AllocatorInfo` and the wrong note go; the nested struct and `static CAllocatorInfo AllocatorInfo[30];` come.
  NOT add-only. 50 files include the header; the text changes only for the seven that define _CTOR: 009a0ae0 009f1f90 009f20b0 009f2450 0122a9a0 and the tests 009af7a0, 0122a9a0.
  009a0ae0 009f1f90 0122a9a0 keep their bytes; the two tests compile without errors. Nobody else names the old struct.
- Same file, new opt-in FABLE_RETAIL_CMEMORYALLOCATOR_STATISTICS: three public declarations.
- engine/CRangeCompressor.h: new opt-in FABLE_RETAIL_CRANGECOMPRESSOR_BLOCKSIZEMASKS. 7 includers, none changes.
- stlport/fable_containers.h: new opt-in FABLE_RETAIL_STLP_VECTOR_ULONG_RESIZE_ERASE_SIZE_OWNERS, at the end, off by default (5342 includers: preprocessed text unchanged). For 00f3a5d0 and 00f3a710:
  the copies of vector<unsigned long>::resize 00464931 and erase 0046496f get the owners' bytes. Needs ..._ULONG_ERASE_COPY_PASS27 with it.

## Tests
None must change. Own copies with the old spelling (respelling optional): 009f20b0 009f2400 009f2500 009f2610; 00f3a5d0 00f3a710 00f3a890.

## Free or claimed (FableDecomp at 9de8632208)
- None of the 16 rows is in A_INFLIGHT.txt (22:10).
- Claimed by B in B_LINKREPAIR_1: the eight rows of A's list. 0090d030 also stands in the B_ANIMFILTER claim.
- NOT yet claimed: 009f20b0 009f2310 009f2390 009f2400 009f2450 009f2500 009f2610 009f2920, engine/CMemoryAllocator.h, engine/CRangeCompressor.h.
- stlport/fable_containers.h: A released it for add-only opt-ins, B holds a claim (B_STRONG_31B). Name the new opt-in in the claims file.

## Open
- 00f3a890 keeps 3 wrong pick-any copies. With the new STLP opt-in its strong copy of 00f3a710 gets other bytes: do NOT define it there.
- 00f39ed0: g_RangeDecompressTime 0143e970 and g_RangeDecompressBytes 0143e978 look like TotalDecompressTime (`@@0NA`) and TotalDecompressData (`@@0JA`, long, not unsigned long), private statics in Ego_d. Inferred from use; not changed.
- 009f2310 calls 00a66750 as ReleaseAllocator; the home's self is `?operator_delete@@YIXPAX@Z`. As at HEAD.
- g_allocatorLock 013caa70 keeps its descriptive name; the header's _PASS30 opt-in calls the same object CriticalSection.
- Not landed, refer to the same table: 009f2020 009f2040 009f2060 009f24a0 and code at 009f25c6. They need AllocatorInfo too.

## Not done
Row tests, full gate and link step.

STATUS: READY
