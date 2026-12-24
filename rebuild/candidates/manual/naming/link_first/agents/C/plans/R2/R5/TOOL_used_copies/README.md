# TOOL_used_copies: no used copy is passed over

`TOOL_used_copies.patch` (paths from the repo root, made on FullDecomp-C 0427775b78, the four files are the same on FullDecomp-B 3c70fc5af4):

| File | Change |
|---|---|
| `coordinator/used_copies_refs.py` | A class table names slot 0 by the weak external `??_E`, whose default is the `??_G` copy. That counts as a reference to the copy. |
| `coordinator/used_copies_scan.py` | (1) `??_G` pairs of the list count although no code names them (`name_used` False). (2) New second part: every other pick-any copy of every object in `OBJ`, because the list is an old one and holds only pairs that stood in the wrong order. Home from the tables, else from the slot of Fable.exe's class table. A used copy without a home gets the line "not looked up" with home `-`; unused ones and per-file names are counted in the last line. `ROWS=file` limits the run to some rows. |
| `pk_all/pk_all.py` | New switch `--class-tables`: source `t`, the class table slot, for a copy that no other source knows. Without the switch the output is the same as before, so no gate changes. |
| `coordinator/test_used_copies.py` | 7 tests. They write their own small objects and exe; the last one compiles its own source and is skipped without a compiler. |

**Test.** Before the patch 6 of 7 fail (the compiler test does not depend on the patch), after it 7 of 7 pass:
`python3 -B tools/decomp_pipeline/linux_lane/lane_tools/coordinator/test_used_copies.py`
The test needs the whole `tools` folder (it imports verify_and_land) and FABLE_ROOT set to the tree under test. With only a part of the folder all but the compiler test fail with ModuleNotFoundError; that is no real failure.

**20 landed rows, old and new side by side** (used copies that do not equal the home; 4 chosen for the known cases, 16 at random):

| Row | old | new | | Row | old | new |
|---|---|---|---|---|---|---|
| 00B98B10 | 0 | 2 | | 0059D0B8 | 0 | 1 |
| 006E7630 | 0 | 2 | | 004D975C | 0 | 2 |
| 009ED190 | 1 | 4 | | 00559020 | 0 | 0 |
| 004ABE90 | 0 | 2 | | 00809A70 | 0 | 0 |
| 009F3520 | 0 | 0 | | 0041BE50 | 0 | 1 |
| 00E00610 | 0 | 0 | | 00AC1EC0 | 0 | 1 |
| 005E5F30 | 5 | 7 | | 00B44370 | 0 | 0 |
| 00661091 | 0 | 0 | | 00EF5670 | 0 | 1 |
| 0059B6CE | 0 | 0 | | 005179C0 | 1 | 1 |
| 0061A000 | 0 | 0 | | 00431DD0 | 0 | 0 |
| **all** | 7 | 24 | | | | |

I read the new lines one by one. `??_G` copies: 00B98B10 (homes 00B9C110, 00B9C130), 009ED190 (00413480, 00413780, 00414FC0), 006E7630 (006E7BD0, 006E70A0), 004ABE90 (004AB170), 00EF5670 (00CDF160), 005E5F30, 004D975C, 0041BE50, 00AC1EC0. One is no `??_G`: 0059D0B8 `_M_find` (home 005B1A8D), which the list does not hold.
"Not looked up": `??_GCBase` in 004ABE90 and `??1CTCAvoidRegionExit` in 004D975C.
`pk_all.py` on the same rows: old and new without the switch are the same on 20 of 20. With the switch three copies get an address and are EQ, and a fourth follows from them (00E00610: 00E00660; 004D975C: 004D97B2, then 004D97CE).

**For A to decide:** `kit/land_check.sh` calls pk_all in `pknew` and `pkold` (step 5). With `--class-tables` in both, a kit that gains a differing `??_G` copy stops as NEQ, not as a no-home copy. This patch does not do that.

**Not covered:** a class table whose own address no table knows gives no home; the copy then reads "not looked up".
`shape found elsewhere` still proves nothing for a 28 to 30 byte `??_G` copy: many classes have the same form.

**Larger run:** 5,334 rows (the ones this list's work compiled from head 56cd0826ed, not a random choice), about half a minute per script. Used copies that do not equal the home: old 912, new 2,567, and 612 "not looked up". The unused copies without a home (47,743) are only counted.
