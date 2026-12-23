# respell_batch.py: three small gaps, so that no lane needs its own copy of the builder

Apply after `../respell_test_note/respell_test_note.patch` (`patch -p1`).
1. HEAD's flags for the HEAD object. A kit that changes CompilerFlags must compare against the object HEAD has. Read from CATALOG_EDITS.tsv beside KIT.tsv.
2. The leaf of a funclet row without a self line comes from the source's `// Leaf:` line, taken back to HEAD's name.
3. The hex offset column of LEAFEQ.tsv (one constant that becomes two), read from OFFSETS.tsv beside KIT.tsv. leafeq.py reads it already.

Without those files and without funclet rows nothing changes: B_REFPAIRS_1 built with and without the patch gives identical output (B4). B_VECCLEAR_3 built 31 of 31
rows with it. Tests: naming_batch/test_kit_side_files.py (in the patch). B's coordinator checked that it applies and that its tests pass.
