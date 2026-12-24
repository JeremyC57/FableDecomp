# respell_batch.py: rows that include a changed source join the kit

Patch for `lane_tools/naming_batch/respell_batch.py` and a test (`test_including_rows.py`, stands beside it). By account C, builder CB3, 24 December 2026.

**Why.** A landed thin or fold row (`#include "../src/compiled/..."`) compiles the source of another row. When a kit changed that source, the thin row was neither compiled nor listed, and only a later step of the gate found it (first case: 0x0122A790, which includes the file of 0x01224100).

**What changes.** After the edits the tool asks `naming_status.includers_of` which landed rows compile a changed source. Every such row outside the kit joins it: named on the screen, compiled with HEAD's text and with the kit's, and it must prove its own function like any owner. It gets its lines in rows.txt, OWNERS.tsv, LEAFEQ.tsv and OPTION_S.tsv; it stands in FILES.tsv only when its comment lines change. When the row it includes goes back, it leaves the kit too.

**Not covered**
- EH unwind funclet rows do not join this way: they are graded inside the parent's object.
- `DATUM_WITNESSES.tsv` is not refreshed; that stays by hand. FINDINGS.tsv names the row.

**What a builder notices.** A kit that edits a constructor whose deleting destructor is a thin row gets that row as an owner. The kit's row count grows by it.

**Test**
- `python3 test_including_rows.py`: 11 cases, no compiler. All fail on the file before the patch, all pass after it.
- Real kit without such rows (13 rows): prep and build with the old and the new file. Of 117 output files, 91 are byte-equal. The other 26 are the object files; they differ in the time stamp and in the debug section that holds the output path, all other sections and relocations are equal.
- Real kit with such rows (C_DISKFILE_1): 5 rows join (0x00401630, 0x00415C30, 0x004192B0, 0x009F6FC0, 0x0122A790), 22 rows proven. The lines of 0x0122A790 equal the ones that were written by hand for that kit.
- Tests of the folder: same results as before the patch.
