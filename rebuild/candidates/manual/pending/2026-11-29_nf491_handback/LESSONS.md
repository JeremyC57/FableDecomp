# NF491 lessons

- **clang ignores `-fdefault-calling-conv=fastcall` on i686 without sse2.** ASTContext only returns CC_X86FastCall when the target has
  sse2; add `-msse2` or a /Gr row's free functions still mangle `YA` (0x004138D0). Static members then mangle `SI`, as VC7.1 /Gr does.
- **An identity compare is not a null test.** `q == p` with a non-null `q` stays `q == (&p)` (0x006473B9, NF489 p1, landed); only a
  compare against a null constant (or a PointerToBoolean cast, `!p`) is the R489-3 hold.
- **Landed tests are NOT always standalone.** b1 / b2's tests happened to be behaviour models (no edit, all PASS), but 10 b3 tests link
  against the row object and declare the self: after the self retype they LINK_FAIL until the test's declaration takes the same type
  (sr491 with role `test`, no flags; batches/b3/tests/). Run the locator over every unit row's landed test as a caller.
- **Importing a generator for its helpers runs its main** unless the main is guarded; hdrdecl491's first launch died on that.
- **rank489's pointer -> reference family strips const**: `T *` -> `T const &` is in it. Cut per position (ptr2ref / ptr2cref / dropped
  const) before generating, or the self lands on `AAV` where the PDB is `ABV` (objgate NOT_EQ, 22 rows in the first b1 run).
- **ref_scan's scope rule must not require encoded template arguments** (`VCWideString` of `?$CPersistTraits@VCWideString@@`): every
  template-member census came out NONE, which mkspec would have read as a unit of one.
- **finalize491 rewrites <b>_hold/RESULTS.tsv.** Keep manual holds in HOLDS.tsv (finalize reads it) rather than writing the hold dir first.
- **Export S before finalize491**: its lock.sh calls fail silently-ish ("S not set") and report LOCK_LOST.
- **Two hdrdecl491s processes must not share an output directory** (the stub file sits next to the output).
