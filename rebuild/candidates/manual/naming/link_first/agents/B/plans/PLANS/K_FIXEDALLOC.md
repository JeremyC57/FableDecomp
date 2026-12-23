# K_FIXEDALLOC the fixed size allocator's chunk lists: READY, 8 rows; graded and tested 2026-12-23 (SR29)

The chunk-list half of CMemoryAllocatorFixedSize as one unit: 00a66450 holds the text, six thin rows include it (K_FIXEDALLOC_OPTION_S.tsv).  Row 00a661d0 has a text of its own. No header edit; the opt-ins _CLASS and _CHUNKS of engine/CMemoryAllocatorFixedSize.h have landed.

Names from Ego_r.pdb: **00a65e70** RemoveChunkFromList, **00a65ec0** InsertChunkAtListHead, **00a65f00** InsertChunkAtListTail, **00a66160** DeleteChunk, **00a662a0** Deallocate, **00a663d0** NewChunk, **00a66450** Allocate; FableWin.pdb has the same. Protected members, nested type CMemoryAreaChunk.

Why one text: Deallocate and Allocate call the list functions, NewChunk and DeleteChunk have them expanded. 00a66450 defines each of the seven once; the thin rows hold the same object, so their copies are IDENTICAL.
**00a661d0** CreateChunk (called by 00a663d0 only) gets its own text on the same header: name `?CreateChunk@CMemoryAllocatorFixedSize@@IAEPAVCMemoryAreaChunk@1@PAX@Z` in Ego_r.pdb and FableWin.pdb; HEAD had a public member with a global struct. Account C pointed to it.
Copies: none outside the unit.
Closes by OPEN.tsv: 00a65e70 00a65ec0.
Rows are B's by claim (00a662a0 00a663d0 00a66450 freed by C on 2026-12-23; 00a661d0 claimed the same day).

Rows (8):

- 00a65e70 `<plans>/src4/K_FIXEDALLOC/00a65e70.cpp`: MATCH; test PASS; new self ?RemoveChunkFromList@CMemoryAllocatorFixedSize@@IAEXPAVCMemoryAreaChunk@1@@Z
- 00a65ec0 `<plans>/src4/K_FIXEDALLOC/00a65ec0.cpp`: MATCH; test PASS; new self ?InsertChunkAtListHead@CMemoryAllocatorFixedSize@@IAEXPAVCMemoryAreaChunk@1@@Z
- 00a65f00 `<plans>/src4/K_FIXEDALLOC/00a65f00.cpp`: MATCH; test PASS; new self ?InsertChunkAtListTail@CMemoryAllocatorFixedSize@@IAEXPAVCMemoryAreaChunk@1@@Z
- 00a66160 `<plans>/src4/K_FIXEDALLOC/00a66160.cpp`: RELOCATION_MATCH; test PASS; new self ?DeleteChunk@CMemoryAllocatorFixedSize@@IAEXPAVCMemoryAreaChunk@1@@Z
- 00a662a0 `<plans>/src4/K_FIXEDALLOC/00a662a0.cpp`: RELOCATION_MATCH; test PASS; new self ?Deallocate@CMemoryAllocatorFixedSize@@UAEXPAX@Z
- 00a663d0 `<plans>/src4/K_FIXEDALLOC/00a663d0.cpp`: RELOCATION_MATCH; test PASS; new self ?NewChunk@CMemoryAllocatorFixedSize@@IAEPAVCMemoryAreaChunk@1@XZ
- 00a66450 `<plans>/src4/K_FIXEDALLOC/00a66450.cpp`: RELOCATION_MATCH; test PASS; new self ?Allocate@CMemoryAllocatorFixedSize@@UAEPAXK@Z
- 00a661d0 `<plans>/src4/K_FIXEDALLOC/00a661d0.cpp`: MATCH; test PASS; new self ?CreateChunk@CMemoryAllocatorFixedSize@@IAEPAVCMemoryAreaChunk@1@PAX@Z

Names that become equal to the original (9): 00a65e70 00a65ec0 00a65f00 00a65f40 00a66160 00a661d0 00a662a0 00a663d0 00a66450.

Lines table: `<plans>/K_FIXEDALLOC_lines.tsv` (8 self, 6 option_s, 8 source, 8 test, 8 call, 9 move). lmpre.sh: 0 new models, OK. closes.py: no name that is right today becomes split.
