# B13B run 1 (2026-12-09) -- see BLOCKED.md (compile_order)
- Lesson (10 grades): the three tag-slot hunks were callee visibility, not compile order. A declared-only vector<long>::_M_insert_overflow lets
  the push_back tags escape, and they take two frame slots. FABLE_RETAIL_STLP_LONG_OVERFLOW_PASS30 matched the leaf (RELOCATION_MATCH). Toy
  statement-deletion bisects (diagnostic, our own text only) found it in about 6 compiles.
- Lesson: the noinline CArray copy that the 12-09 ruling allows names the wrong function (0x00514160 is the landed, proven vector<long> copy) and
  breaks pick-any 0x00518C00. The leaf match does not make the row landable. Object mode with FableWin's inline CArray copy is the route.
- Old hold reason cleared: the two equal-byte fg hunks in a4 (0x00507179, 0x00507258) were artifacts (identical jumps); they are gone at b1.
- Overlay check 2026-12-09: CArray.h / CWorldMap.h differ from HEAD only by the two opt-in blocks (not stale).

# 0x00507070 -- B12A run 17
- Lessons: regrade on HEAD (record SRC_FAIL: opt-in only in an unmerged overlay); replace local padded models when a header appears
  (CRegionDef.h, CGlobalDef.h now exist); FableWin statement order fixes block layout (early return); trace inline splits before grading.
- Grades: a0 1647v1432 (overlay only), a1 1628v1432 (HEAD port), a2 1640v1432 (early return: layout right, 58 hunks). HELD.md has the rest.
- SUPERSEDED the HELD verdict (advisor review): the split is per CALLEE, not per site. Retail calls 0x00514160 = CArray<long>::CArray(const CArray&)
  (the CSeaBodyDesc::Maps member copy inside both push_back constructs) and expands the bare vector<long> copies (GetVisMaps). New add-only
  overlay opt-in hdr/engine/CArray.h FABLE_RETAIL_CARRAY_COPY_CTOR_VISIBLE_NOINLINE (the size-ctor VISIBLE_NOINLINE precedent; both PDBs give
  CArray a user-written copy ctor): a4 DIFFER(1432v1432) 5 hunks. Residue: empty-tag temporaries one byte low (3 lea) + two zero stores that
  differ only by relocation (0x00507179, 0x00507258). Not compile order. Next: tag-temporary slot order (declaration order of the tag
  temporaries / which call creates its own __false_type), then check what the two relocated zero stores are.

## Run 17 final
- a2obj_objdump.txt is the objdump of a2.obj (the newest .obj in the folder), not a4. The `??4?$_Rb_tree@JJ...` relocations in it sit in helper
  COMDATs (set<long>::operator=, CMapDesc::operator=, __copy<CMapDesc*>), not in the leaf.
- differ/00507070.cpp now carries an `// Inline-budget:` line for the __declspec(noinline) opt-in (comment only, bytes unchanged).
