# run t2_tccfail (agent FIX1, 2026-12-10): test-only include fix for the 10 landed tests outside the FIX list (coordinator request)

**Needs at landing:** 10 test files replaced (rows/rebuild/tests/...); one line each: `#include "../../../src/compiled/...` -> `#include "../src/compiled/...`.
No source, header, table, name, catalog, T3 or tracker change (EXPECTED_MOVES.tsv header only). Base: wt_BEH69 = main c9feb40cdc.

Rows: 00494430 00494440 00494460 00494470 00494490 004944a0 004944b0 004944e0 009e3820 009fa230.
New ns: 8 MATCH + 2 RELOCATION_MATCH, all PASS (WINS 10, EXIT 0). New strict: all LEAF_MISMATCH (unchanged stand-in sources: per-address classes
`CFrontendGameComponent_<addr>`, `FrontendInputActionNoOp_<addr>`, `CPixelFormatByteLengthView`, `CTexturePreallocatedView`), tests PASS.
Cause as in t1_tccfail (the old include resolves nowhere from vland's shard work dir; Wine cl hangs to the 180 s limit = TCC_FAIL).
HEAD grade not rerun here (10 x 180 s hangs); t1_tccfail/evidence/GRADE_head_ns.txt shows the mechanism on 0x00494480 / 0x009F9EE0.
The 8 WARNs in the ns grade are STANDIN_LEAF on the address-only catalog names (unchanged).
009fa230's test has one changed include; 009f9ee0's test (t1) includes 009fa230's source, so the two runs are independent.
