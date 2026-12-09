# 0x00507070 CWorldMap::BuildStaticMapGenerationVisibilityInfo -- BLOCKED, class compile_order (B13B run 1, 2026-12-09)

Grades: 10 cumulative (count_grades.py). Best source: r13/final2.cpp = differ/00507070.cpp, RELOCATION_MATCH at the leaf.
Strict vland: RELOCATION_MATCH PASS with one `WARN RELOC_NAME: ??0?$CArray@J@@QAE@ABV0@@Z -> 00514160 labelled 'std::vector::vector'`.

## What the leaf match needed
- FABLE_RETAIL_CARRAY_COPY_CTOR_VISIBLE_NOINLINE (overlay; the 2026-12-09 ruling allows noinline where evidenced).
- FABLE_RETAIL_STLP_LONG_OVERFLOW_PASS30 (repo opt-in): vector<long>::_M_insert_overflow visible, not inlined. Retail calls 0x00440990;
  STLport's _vector.c bodies are in the retail TU. Declared only (the old row-local declaration), the push_back tag temporaries escape.
  clear()'s two tags and loop 1's tag then interfere with loop 2's tag and take a second byte slot (the three `lea` hunks, 0x00507089 /
  0x0050709F / 0x00507135). Toy bisect: deleting loop 1, or loop 2, or the visMaps copy puts every tag in one slot.
- FABLE_RETAIL_STLP_VECTOR_C so __copy<CSeaBodyDesc*> 0x00517200 calls vector<long>::operator= 0x00454886 (pick-any now EQ).

## Why it cannot be handed back (outside row-local C++)
Proven: the scaffold the ruling allowed cannot be landed (RELOC_NAME against a proven landed name + a leaf-bound NEQ copy). Inferred: the cause is compile
order (the per-site mix below and HELD.md's negative traces); not proven by an object-mode compile.
1. 0x00514160 is vector<long>::vector(const vector&). It is landed, with identity proven (rebuild/src/compiled/00/51/stdvector_vector_00514160.cpp;
   the CRegion copy constructor 0x0051A900 copies Maps / VisMaps with it). EXTRA_RULES says retail has no identical-code folding.
   FableWin world_map.obj marks the CArray<long> copy constructor `inline`, and vector<CArray<long>>::_M_insert_overflow 0x00AFE6F0 calls
   0x00514160 for a CArray<long> element copy. So retail inlines CArray<long>'s copy and calls the base vector copy out of line.
   The noinline opt-in names CArray<long>'s copy instead: RELOC_NAME. Our CArray copy body is a 19-byte call thunk (pk_all NEQ, leaf-bound).
2. In the same TU retail expands that same vector<long> copy inside __uninitialized_copy<CSeaBodyDesc*> 0x00518C00 and at both GetVisMaps
   copies, but calls it at the two CSeaBodyDesc copies in SeaBodies.push_back. Any class-wide control is wrong at one set of sites:
   noinline on CArray breaks the leaf-bound pick-any copy 0x00518C00 (NEQ); noinline on vector<long>'s copy would break the GetVisMaps sites.
   HELD.md (run 18) traced ~45 heuristic-path configurations (flags, depth pragmas) and none declines the copy. This mixed per-site treatment is
   the budget-path (compile-order) signature: object mode should regrade it with plain C++ (FableWin's inline CArray copy, no noinline).

## For object mode
- Keep FABLE_RETAIL_STLP_LONG_OVERFLOW_PASS30 and FABLE_RETAIL_STLP_VECTOR_C. Drop the noinline overlay opt-in. Expected: push_back sites call
  ??0?$vector@JV?$allocator@J@std@@@std@@QAE@ABV01@@Z (no RELOC_NAME) and 0x00518C00 expands it.
- Remaining pick-any NEQ not referenced by the leaf (debt): 0x004294E2 _M_decrement, 0x00485FF3 vector<long>::push_back, 0x00454886
  vector<long>::operator= (reach=y; VECTOR_C's body vs retail 243 bytes, not worked).
- Test r13/00507070_test.cpp: vt.py PASS; the mutant r13/mut_test.cpp (no visible-map push) FAILs. payload.json / oracle.tsv are written (addmatch, no flags)
  so the coordinator can regrade; they are for regrading, not for landing.
- The older NAME_FIXES.tsv here (0x0051AC70 __destroy_aux<CMapDesc*>) is about another address and does not touch 0x00514160.
