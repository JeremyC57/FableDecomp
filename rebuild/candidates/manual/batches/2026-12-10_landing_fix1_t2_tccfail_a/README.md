# Landing fix1_t2 (2026-12-10, account A, agent FIX1): nine more landed tests made runnable on the Linux lane

Test-only, the t1 change: the tests of 0x00494430, 0x00494440, 0x00494460, 0x00494470, 0x00494490, 0x004944A0, 0x004944B0, 0x004944E0,
0x009E3820 and 0x009FA230 included their row as `../../../src/compiled/...`, which resolves to nothing in vland's shard work dir (cl then hangs
under Wine until the 180 s limit: TCC_FAIL). Each now includes `../src/compiled/...`. Non-strict: 8 MATCH + 2 RELOCATION_MATCH, all PASS. No
source, header, table, name, catalog, T3 or tracker change. Strict reads LEAF_MISMATCH on all ten (per-address stand-in classes in the
unchanged sources), as at HEAD: flagged for the naming lane, not fixed here.

- 0x009E3820 was taken out of this landing: T3 nf301 holds it (binder 0x009F9EE0 port onto engine/CPixelFormat.h). Its test fix is kept in the
  agent run (`$S/w23/agentFIX1/runs/t2_tccfail/tests/009e3820_test.cpp` form: include `../src/compiled/...`) for the run that closes nf301 there.
- Landed as three records of three rows (t2_tccfail_a / _b / _c): each HEAD test hangs to the 180 s cl limit, so nine HEAD rows overran the
  900 s HEAD-object budget of land_check's stale stage (twice); this README is the same in all three.
