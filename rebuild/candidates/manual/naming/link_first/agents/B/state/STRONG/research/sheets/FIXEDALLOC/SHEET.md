# FIXEDALLOC
(SR18, reading only: nothing was compiled by me. "read" = seen in a source, table or existing object; "inferred" is said. Grades are main's WAVE2 screen, RELOCATION_MATCH on the landed B_STRONG_HDR_1 headers.)
Tables: respell_batch writes self_symbols, reloc_bindings, catalog and manifest; tables.tsv is the check list. LABELS.tsv stays empty. Behaviour tests of a row whose self changes still declare the old name: update them (kit_tests.py).
## Names (Ego_r and FableWin both have the exact spellings of the three list helpers; the class header opt-in declares all five)
- 00a65e70 `CMemoryAllocatorFixedSize::RemoveChunkFromList(CMemoryAreaChunk*)`, protected. HEAD's self DeleteChunk is wrong: DeleteChunk is 00a66160, which also frees the block (read).
- 00a65ec0 `InsertChunkAtListHead`, 00a65f00 `InsertChunkAtListTail`, protected. HEAD's CGuiWindowManager names are wrong: both take the allocator (their callers 00a662a0 and 00a66450 pass it) and work on PFirstChunk +0xc1c and PLastChunk +0xc20 (read).
- 00a662a0 `Deallocate(void*)`, 00a66450 `Allocate(unsigned long)`, public virtual.

## Rows to edit (5): one Option S unit
- Owner 00a662a0: sr/SR12/recipes/00a662a0.cpp, whole source.
- Thin rows 00a65e70, 00a65ec0, 00a65f00 (claim), 00a66450. Thin row = its landed comment block, the full `// Leaf:` line, one `#include` of the owner file. No other text. The recipe files of the unit are the same text apart from the Leaf line (read), so only the owner's is needed.
- Module labels of 00a65ec0 and 00a65f00 change from CGuiWindowManager to CMemoryAllocatorFixedSize (tables.tsv). File names stay.

## Settled
- Strong bodies in the owner object: exactly the five rows' functions, no pick-any copy at all (read).
- HEAD's owners hold their list helpers under the invented class FixedSizeAllocator; these are the thin rows' own functions, so no declaration kit first.
- No source or test includes these files (read). The five behaviour tests use the old local classes and must follow.

## Optional step in the same kit (three claims, not tried)
The owner calls 00a66160 DeleteChunk and 00a663d0 NewChunk by their PDB names; their selves still differ, so these two calls stay unresolved until the rows follow (HEAD is no better: it calls stand-ins).
- 00a66160: replace the local structs by engine/CMemoryAllocatorFixedSize.h with the recipe's three opt-ins; body text as is.
- 00a661d0: same; `Index / NextIndex / PrevIndex / Allocated` become `AreaID / NextAreaID / PreviousAreaID / AllocatorID`.
- 00a663d0: same; class CMemoryAllocatorFixedSizeChunks goes. Its inline InsertChunkAtListHead tests PFirstChunk before the store, unlike 00a65ec0, so write those lines directly into NewChunk. 00a65f40 InternalAlloc is then bound by its own name.
If one of them does not match at once, leave all three out and list them.

STATUS: READY TO TRY (compile the four thin rows; the optional three are untried)
