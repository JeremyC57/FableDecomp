# GROUPRANGE

## Names
- 005d8676 _Rb_tree<unsigned long, pair<const unsigned long, long> >::equal_range: right at HEAD, no edit.
- 00ad9470 CVertexGroupBlock::RemoveLast(unsigned long): right at HEAD; only its callee's name changes.

## Rows to edit (symbols, recipe path and opt-ins: rows.tsv)
- 00ad9470 (recipe that graded: /opt/fable_lane/p9_b5/handoff_GROUPRANGE/src/00ad9470.cpp): use the recipe.

## Headers
- No header edit.

## Settled: do not decide again
- The blocking copies are HEAD debt: both homes are pick-any and keep their names, so step 6b does not stop 00ad9470 alone. 00ad9470 may land without 005d8978.
- 005d8978, route 1 (draft): FABLE_RETAIL_STLP_TREE_ERASE_KEY becomes ..._ERASE_KEY_DECL_ONLY. The row then only refers to erase(const K&) 005d8730, which retail calls and which it binds right already; no copy of the three functions is left.
- Route 2, if the caller's code changes (the key's address then escapes): FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE with FABLE_RETAIL_STLP_LIST_SIZE_DISTANCE, visible bodies as in retail's headers.

## Read or inferred
- Read: sources, stlport/fable_map.h, binder index. 00ad9470 graded RELOCATION_MATCH, 0 differing copies. Inferred: that the 005d8978 draft matches.

STATUS: READY (00ad9470 alone); READY TO TRY with 005d8978 (compile it from src/)
