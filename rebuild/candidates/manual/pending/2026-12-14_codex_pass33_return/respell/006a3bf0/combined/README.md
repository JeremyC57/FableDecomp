# Priority queue and sort helpers for intelligent pointers

Apply the eight production replacements together. CALLERS.tsv covers all
nine incoming records in the supplied binding table. Each leaf directory
has its old and new self name plus changed references in BINDINGS.tsv.
There are no new header edits in this group.

| Address | STLport template | Bytes | Fields |
|---|---|---:|---:|
| 006a2d40 | std::swap | 114 | 9 |
| 006a3440 | std::__unguarded_partition | 80 | 2 |
| 006a2e20 | std::__push_heap | 136 | 5 |
| 006a3300 | std::__adjust_heap | 218 | 10 |
| 006a34a0 | std::__pop_heap | 126 | 8 |
| 006a3520 | std::__make_heap | 124 | 5 |
| 006a38c0 | std::sort_heap | 140 | 5 |
| 006a3bf0 | std::__partial_sort | 123 | 7 |

## Why the names change

The unchanged 006a3e00 production unit instantiates the STLport introsort
template for std::pair<long, CIntelligentPointer<CThing> > with
CKeyPairCompareLess<long, CIntelligentPointer<CThing> >. Its existing
decorations now bind exactly to both partition and partial sort. Neither
entry needs a caller edit here. Both paths use the same pair layout and
comparison. The old heap definitions used several incompatible local
classes and placeholder namespaces for the pointer operations.

PUBLIC32.tsv records FableWin public symbol evidence for the types and the
signed int heap distance. That build uses Dinkumware internal helper names.
Use the shared STLport algorithms for PC retail, including the existing
__partial_sort and __unguarded_partition template signatures in the caller.
The copy of __push_heap emitted by __adjust_heap independently selects
the 136-byte target, and sort_heap emits the 126-byte __pop_heap.
The previous 006a2d40 label iter_swap describes the source call one level
above the retained body. Instantiating the iterator template yielded five
bytes. The partition object calls its 114-byte std::swap specialization
directly. That same specialization matches independently. The earlier
275-byte comment in the unchanged introsort unit misses the last two bytes
of the return instruction at +112 hex. Its complete size is 277.

## Verification

Each standalone driver passed 8,192 cases. The combined builds run all
eight drivers and a ninth on the existing introsort caller with depths
zero, one and two. Tests use signed and duplicate keys, object identity,
permutation checks and reference counts. The partial sort checks the
entire ordered prefix against independent ordered keys. The introsort test
checks full order when depth is zero and separation beyond the insertion
threshold otherwise.

The combined drivers define FABLE_POINTER_NATIVE, rename only their test
entry points and link together under launch.cpp. Compile these /Od /W3
with _USE_ANSI_CPP. Link all eight production objects, the unchanged
006a3e00 object and the four real pointer units at 00a01b10, 00a01b50,
00a01b90 and 00a01c10. Reverse the production order in the second build.
Each ran 73,728 cases. LNK4078 on mixed .rdata attributes remains.

PHYSICAL.tsv, FIELDS.tsv and SLOTS.tsv cover 15 selected bodies, 69
fields and two live virtual slots per order. The recursive field in
006a3e00 resolves back to its selected start. In the reverse link, the
swap, push and pop implementations come from the partition, adjust and
sort objects. Both slot owners also change. Every selected body was
rechecked at its retail destination. Allocation and deletion use the CRT.

Scope ends at 006a3e00. An older incoming name at 006a3f20 for that
unchanged caller predates these proposals. No change to the upstream
sort entry point is asserted by this check.
