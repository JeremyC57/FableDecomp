NF480 t1: table-only batch (no rows). Coordinator round 2 step 2: the 71 "not located" ENTRIES lines; 63 have a table line witnessed by the
caller row. Every witness was compiled from its HEAD source (no locks; clang precheck first; ref_scan480 --no-tests, one symbol per line with
the witness as the only candidate): 62 witnesses still reference the old spelling (REFS), so those lines stay and the callers stay
port-blocked (libclang missed the reference: header / template / implicit uses). 1 is stale: ?UpdateEvents@CKeyboardDX@@QAEXXZ at 0x00AB6240,
witness 0x00AB69F0. A second census over every landed source naming UpdateEvents (6 rows, compiled, NONE) clears the delete.
8 of the 71 lines had no table line any more (already resolved by earlier landings). Apply: apply_table.py TABLE_CHANGES.tsv.
