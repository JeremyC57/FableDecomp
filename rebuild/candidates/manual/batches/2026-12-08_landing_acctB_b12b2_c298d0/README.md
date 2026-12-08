# B landing, 2026-12-08 (Account B): 0x00C298D0 std::vector<PKCHandleBasedMemoryPool::CHandleInfo>::_Insert_n

Source: the park50 primary and fixture (`pending/2026-12-04_interior_rows/00c298d0/`); the row source is unchanged, and the fixture has
one change, below. This row was matched on 2026-12-08 under the genuine VS .NET 2003 include set (`READY_was_00c298d0.md`).
It was held for two items that A has since closed:

- **Four callee respellings.** NFB1 `acctB_c298` (`batches/2026-12-08_landing_nfb1_c298`): `_Xlen` / `_Ufill` are now protected, and
  0x00C28FA0 / 0x00C29340 are now `std::fill` / `std::_Uninit_copy` (`NAME_FIXES_done_by_A.tsv`).
- **A toolset marker.** `Compiler = 'rtm-vs2003'` (verify_and_land `use_vs2003`, env `FABLE_VC71_VS2003`).

**Catalog.** `/O2 /Oy /W3 /EHsc /Gr /MD`, `Compiler = 'rtm-vs2003'`, 542 bytes (BOUNDS_FIX line 61's re-cut, now applied).
- `/MD` follows A's F-NFB1-1: libpk's TU flags, as on the landed `_Xlen`.

**Result at today's HEAD.**
- RELOCATION_MATCH under strict headers, no WARN.
- The test passes (15960 insertion and alias cases).
- Pick-any on the lander's object: pk_all 10 EQ, 37 NOADDR, 0 NEQ (`PK_ALL_00c298d0.txt`).
- Callee bindings (pass26 `pickany_vs_retail`): EQ for copy_backward 0x00C29250, _Uninit_copy 0x00C29340, _Uninit_fill_n
  0x00C294B0 and _Ufill 0x00C29840.
- No header changes, so there are no includers to recheck.
- Regraded from the catalog at the merged HEAD (`recheck.py`, which carries `Compiler`, then `--recheck-landed`): RELOCATION_MATCH PASS;
  the built test prints `00c298d0_TEST PASS (15960 insertion and alias cases)`.

**Fixture change (the only one).** The park50 fixture declared `extern template ... _Insert_n` to link to the row object.
- The harness compiles tests `/Od` with the static runtime. Linking that to the `/MD` row object fails (LNK2005 on msvcprt's
  `basic_string`, LNK4098).
- Defining `_MT` / `_DLL` in the test graded TCC_FAIL in the harness (the compile error was not read; a manual repro of that compile hung
  under wine and was stopped).
- So the fixture is self-contained, like A's landed 0x00C28DC0 `_Xlen` test. `insert()` instantiates the same `_Insert_n` from the
  same genuine `<vector>`.

**Catch blocks 0x00C29A30 / 0x00C29A3C.** These lie inside this 542-byte body (handler addresses of FuncInfo HandlerTypes at
.rdata 0x0136CE18 / 0x0136CE28), so their bytes now match through the parent.
- They are handled like the other interior rows (`pending/2026-12-04_interior_rows/README.md`): kept in the manifest pending the
  owner's interior-row ruling, with a BOUNDS_FIX `skip` line (0x00C29A3C already had one) and an UNMATCHED status that names the parent.
