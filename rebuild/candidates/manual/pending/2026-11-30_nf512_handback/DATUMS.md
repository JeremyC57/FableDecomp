# NF512 datums
- 0x013CAA28 (CTBaseSingletonNoDefaultAlloc<CDriveManager>::PClass): R1 changes no datum binding. Its datum_witnesses line for row
  0x0049E740 (NF511 P6) is REPLACED in DATUM_WITNESSES.tsv because R1 edits the row text (new row_sha1 8769c837...; the overlay put it in
  place of line 55, not beside it). 0x013CAA28 stays split_fixable at 2 spellings (PClass; g_DriveManager via 0x009A60D0, header lane).
- S2 binds no datum the table lacks (`_INVSQ2EXP_LOOKUP -> 0x013AC4F0` reproduced from the thin object).
