# UNITS/pooled (P50STREAM) -- the libpk CPooledResource co-rows of 0x00C12E50

Ports the three landed CPooledResource co-rows off row-local models onto the shared libpk headers, so the new row 0x00C12E50
(STREAM/NEW) binds their header spellings without opening or widening splits (R-WFM4-4 (b)). Severable: lands on its own.

Land (land_scripted run dir = this folder):
1. Apply HEADERS/*.diff (or copy HEADERS/include/libpk/*.h) -- add-only, three new opt-in macros nobody else defines.
2. Apply relabel.tsv (headerless) to the catalog BEFORE the land step (land_scripted's recheck reads the catalog; the old names only WARN).
3. Land rows/ + tests/ over the three owner files (0x00C26550's PassPattern stays PASS_00c26550; the test prints it).
4. TABLE_CHANGES.tsv (2 deletes, 1 add), DESCRIPTIVE.tsv (3 adds, header line present), DEBT.tsv.
