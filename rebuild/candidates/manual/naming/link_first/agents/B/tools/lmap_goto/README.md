# lmap.py maps goto labels

Patch `lmap_goto_label.patch` against 06fe9ae974 (`patch -p1`). Three files: coordinator/kit/lmap.py, coordinator/kit/land_check.sh, and the new
naming_batch/test_lmap_goto.py.

**Problem.** VC7.1 writes a `goto` label of the source as `$<identifier>$<number>`. The number shifts when a header adds symbols before it, as for
`$L<number>`, but lmap.py maps `$L` labels only. So leafeq fails for a function that is equal otherwise. In 0x00689DF0 the one difference
is `$notRedefined$4401` against `$notRedefined$4410`.

**Change.**
- lmap.py maps such a label by its place (leaf and value), as a `$L` label, and only to a label with the same identifier.
- It counts only as a label if it is a static symbol (storage class 3) of type 0 in a code section. An external, a static function, a datum, an undefined
  symbol and a string literal `$SG<number>` are never mapped. Two labels with one identifier at one place are left out.
- A label whose identifier starts with L or T (`$Lost$5`) was taken for a `$L` or `$T` label and mapped without a look at the identifier. It now has to keep
  its identifier, so the check is stricter there.
- land_check.sh step 7c drops the kit's own goto label lines and regenerates them, as it does for `$L` and `$T`. Step 7d needs no change: it calls lmap.py.

**Unchanged.** leafeq.py and objeq_rename.py still compare size, bytes and relocations; a wrong pair stops there. comdat_cmp.py resolves `$L` labels
only, so a pick-any copy with a goto label can still read DIFFERENT when only the number differs. That errs on the safe side, and I left it.

**Tests.** `python3 naming_batch/test_lmap_goto.py`: 15 tests, all pass. Ten of them have to fail to map or compare: identifier differs, place differs, two labels
change places, external, static function, static datum, undefined symbol, string literal, a `$L` label against a goto label, one identifier twice at one place. Five tests fail
with the old lmap.py. test_leafeq_cap_lmap.py (7 tests) still passes.

**Real pair.** 0x00689DF0 at HEAD against its new text: FAIL with 15 map lines before, PASS with 16 after (3827 bytes, 223 relocations).

Checked by the B coordinator on 2026-12-23: the patch applies to FullDecomp-B, both test files pass, and the real pair gains exactly the one goto label. The whole gate has not been run with the patched land_check.sh.
