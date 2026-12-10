# Landing fix1_t1 (2026-12-10, account A, agent FIX1): two landed tests that could not run on the Linux lane

Test-only. 0x00494480 (MATCH) and 0x009F9EE0 (RELOCATION_MATCH) graded TCC_FAIL in the 2026-12-09 full scan: their tests included the row as
`../../../src/compiled/...`, which resolves to nothing inside vland's shard work dir; under Wine, cl then hangs until the 180 s limit instead of
reporting the missing file. Both tests now include `../src/compiled/...`; both read PASS. Row sources, headers, tables, names, catalog and T3 are
unchanged; no tracker move. Strict mode reads LEAF_MISMATCH on both (stand-in classes and short leaves), the same as HEAD: flagged, not fixed here.
Fourteen other landed tests use the same include form (listed in AGENT_README.md); they are queued to FIX1.
