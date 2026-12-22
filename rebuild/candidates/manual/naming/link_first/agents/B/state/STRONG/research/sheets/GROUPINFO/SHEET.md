# GROUPINFO

## Names
- Tree of map<unsigned long, CVertexGroupBlockOptimiser::CGroupInfo> (CGroupInfo in both PDBs). 00adac30 iterator::operator++; 00adba40 insert_unique(iterator hint, const value&). Landed 00ad94f0 names operator++ this way, 00adb740 names operator--.
- 00adae60 operator-- and 00adb740 insert_unique(const value&): right at HEAD.

## Rows to edit (symbols, recipe path and opt-ins: rows.tsv)
- 00adac30 (recipe that graded: /opt/fable_lane/p9_b5/handoff_GROUPINFO/src/00adac30.cpp): use the recipe.
- 00adba40 (recipe that graded: /opt/fable_lane/p9_b5/handoff_GROUPINFO/src/00adba40.cpp): use the recipe.

## Headers
- No header edit.

## Settled: do not decide again
- Nothing blocks: the finding was only that 00adac30 cannot stay strong. The recipe makes it an explicit instantiation (pick-any).

## Read or inferred
- Read: sources, recipes. 00adba40 graded RELOCATION_MATCH, 0 differing copies (4 at HEAD). 00adac30 graded MATCH, no differing copy (SR4/RECHECK.tsv, same code).

STATUS: READY
