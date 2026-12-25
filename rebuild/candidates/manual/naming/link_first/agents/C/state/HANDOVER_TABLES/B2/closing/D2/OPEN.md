# D2: open work at the end (2026-12-25)

Landed: C_CTCTAB_2. C_CTCTAB_6 passed its gates (`kits/C_CTCTAB_6`). Nothing else of D2 is half built.

## CTC tables, order 2: shot definitions (14 tables, 17 rows) - drafts/shot_definitions
- `TABLES.tsv` has the tables and rows. `REPORT.txt` has the result of the table tool, row by row.
- With drafts that work: 004dc991, 007bbc65, 007bf2b0, 007bd80a. In the trial each own function kept its bytes and each table had its 44 slots; what was wrong were names of homes (next points). 007bf2b0 has one new copy (`~vector<CIntelligentPointer<const CThing> >`) that differs from its home.
- With drafts that fail: 004d545a, 004d5500, 004d5575 (the tool found no own function under the new name, or the class did not compile).
- No draft: 004d54b2 004db15e 004dca3a 004dca62 004dca91 004dcab9 004dcae9 007bd7ca 007bcf67 007bf460. For seven of these the tool stopped at tables of 21 slots in place of 44: no shared header has the whole virtual list of `NThingShot::CTCShotDefinitionBase`. Start with that header; the working drafts have the list.
- Class names: Fable.exe has these classes in the namespace `NThingShot`; several landed rows have them in the global one.
- Six homes need their PDB names in the same kit (`RENAMES.tsv`; both PDBs). None has a caller outside the tables.

## C_CTCLIST_1 (3 tables: CTCTargetingAI 0x012411FC, CTCThingOwner 0x012412A4, CTCParticleAttachmentTracker 0x01241AB4) - drafts/C_CTCLIST_1
- 004ddaed and 004ded6f: own functions keep their bytes, tables right in the trial (HEAD dccc8b1962). 004e0122 and 004e1261 are their deleting destructors. No tests, no build.
- 004dda37 (CTCTargetingAI) has no draft with the whole virtual list. The other files in `src/` are older drafts (kit list in CB3's STATE.md) and were not compiled again.
- They call the constructor 0x004B8920 by its STLport name; that home has to be renamed in the same kit.

## Homes whose callers have the right name now (OPEN_CALLERS.tsv of C_CTCTAB_6)
- 004e2763, 004e3ee1, 0075fc40: destructors made by the compiler. From the shared class they come out pick-any, and they are strong at HEAD: needs A's answer first.
- 004db72d, 004e4082, 0057988c: only the name is missing. 004df7ff: C_DEFTAB_3G.

- 005be119 (slot 48 of the tables of CTCInventoryClothing, CTCInventoryExperience, CTCInventoryMap, CTCInventoryQuests): landed as `?GetInventoryShoppingValidity@CTCInventoryBase@@QAE_NXZ`, right is `...@CTCInventoryBase@NInventory@@UAE_NXZ` (both PDBs). C cures it in its next CTC kit.

## Left out of C_CTCTAB_2
- 007783d0 (slot 0 of 0x0126A94C, CTCShop): as a thin row of 007744a0 it brings a new strong copy of `GetDef<CThingBaseDef>`. Pick-any gave 19 clashes; declared only changes the row's own function.
- 007f98e0 keeps a stand-in body of `GetSubDef`, as at HEAD; two attempts failed (README of the kit).

## The rest of the CTC and SCRIPT tables
`LEFT_TABLES.tsv`, `tt/M2.tsv`, `M3.tsv`, `S1.tsv`, `S3.tsv` in HANDOVER_TABLES/CB3 are still the lists; take off what C_CTCTAB_2, _6 and later kits have closed.

## Tools worth keeping - drafts/test_tools
`emu.py` runs one function of the exe in an emulator (package unicorn) and notes calls and written bytes; `gen6.py`, `spec6.py`, `dt6.py`, `hand6.py` write behaviour tests from that; `loc.py` lists classes that a draft still defines although a header has them; `hd.py` cuts the headers from HEAD again. Paths begin with `$S`, to be set by hand.
