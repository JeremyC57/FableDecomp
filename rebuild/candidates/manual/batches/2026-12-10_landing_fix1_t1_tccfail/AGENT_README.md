# run t1_tccfail (agent FIX1, 2026-12-10): test-only fix for 0x00494480 and 0x009F9EE0 (TCC_FAIL -> PASS)

**Needs at landing:** two test files replaced (rows/rebuild/tests/...); the row sources, catalog flags, tables, headers and names are unchanged.
No TABLE / HAND_TABLE / DESCRIPTIVE / CATALOG / T3 / self change. Base: wt_BEH69 = main c9feb40cdc, no stack.

| row | grade (HEAD -> new) | test (HEAD -> new) | change |
|---|---|---|---|
| 0x00494480 | MATCH -> MATCH | TCC_FAIL -> PASS | test include `../../../src/compiled/...` -> `../src/compiled/...` |
| 0x009F9EE0 | RELOCATION_MATCH -> RELOCATION_MATCH | TCC_FAIL -> PASS | same, both includes (0x009F9EE0 and 0x009FA230 sources) |

## Cause (verified)
verify_and_land writes the test text into its shard work dir (`<LANDVERIFY_WORK>/00/49/00494480/00494480.test.cpp`) and compiles it there.
`../../../src/compiled/...` then resolves against `<LANDVERIFY_WORK>/src/compiled/` (does not exist), and through the INCLUDE path
(`rebuild/include/../../../` = outside the repo) to nothing; under Wine cl.exe does not report the missing file but hangs until vland's
180 s limit (`TIMEOUT .../cl.exe ... .test.cpp` -> TCC_FAIL, evidence/GRADE_head_ns.txt). `../src/compiled/...` resolves through the
INCLUDE entry `rebuild/include` (= `rebuild/src/compiled/...`), the form 18 other landed tests use.

## Not clean / for the coordinator
- Strict mode (LANDVERIFY_STRICT_LEAF=1) reads LEAF_MISMATCH on both rows (test PASS): the unchanged sources name `// Leaf:` /
  catalog leaves that are not the full symbol, and both sources model `this` with stand-in classes (`CFrontendGameComponent_00494480`,
  `CTexturePreallocatedView`). Same at HEAD (sources unchanged). Out of this run's scope ("fix the test only"): FLAGS.tsv.
- 0x00494480 also warns STANDIN_LEAF (catalog name `_global::ReturnFalse_ret0_00494480` is address-only). Unchanged.
- 14 more landed tests use the same broken include form (x/broken_include_tests.tsv in $A; FLAGS.tsv): 00494430 00494440 00494460
  00494470 00494490 004944a0 004944b0 004944e0 009e3820 009fa230 and the FIX rows 00988a50 00989760 009df060 009e15e0
  (009e15e0 fixed in run r1_qd_erase). They should all read TCC_FAIL (cl hang) under vland on the Linux lane.
