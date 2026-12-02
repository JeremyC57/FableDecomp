# WM4OPIN unit run OPIN (1 row, unit 004538eb): owner 0x004538EB COpinionSet::COpinionSet onto engine/CTCCreatureOpinionOfHero.h

The new row 0x00700AE0 (../../NEW) lands after this run with verify_and_land; its gates were graded on top of this unit (overlay =
HEADERS/rebuild/include). This unit is severable: it removes a HEAD LNK2005 (link D) and adds none, so it may land without NEW.

- HEADERS_OPIN.diff: +18 / -0. Every added line is inside the new nested opt-in FABLE_RETAIL_COPINIONSET_CTOR_SIZE_BODY, which needs CTOR_INDEX.
  - The CTOR_INDEX constructor is declared `inline` (noinline kept) and defined after the class under `optimize("s", on)` ... `("", on)`. This is the NF184 CAnimInit form, Fidelity: scaffolding.
  - No includer defines the macro: equiv_check 0 / 66 differ; the planted token flags 66 / 66.
  - objeq sample: 5 rows, every symbol RAW_EQUAL.
- rows/004538eb.cpp:
  - The row-local `class COpinionSet` and its strong definition are gone. The constructor is now the header's.
  - An nf86 / nf88 placement helper makes the TU emit it as a pick-any COMDAT.
  - Leaf RAW_EQUAL, 33 bytes, 1 relocation, NoDuplicates -> Any. The self is unchanged.
  - Gained: `??2@YAPAXIPAX@Z` (EQ 0x00405C10) and the hashed helper.
- tests/004538eb_test.cpp: a real test on the engine header. It replaces the HEAD stand-in test and keeps the PassPattern `CApprenticeSpeedTest_004538eb_TEST PASS`; the mutation probe FAILs.
- Tables:
  - TABLE_CHANGES / HAND_TABLE_CHANGES are empty: the one witnessed line (fill ctor -> 0x004516E7) reproduces.
  - relabel / CATALOG / DESCRIPTIVE / T3_PULL are empty (no T3 line names 0x004538EB or 0x004516E7).
  - EXPECTED_MOVES has no move. The tracker shows 0 moves and 0 new splits.
- Evidence: evidence/, and the gate table in ../../GATES.md.
- Lock owner WM4OPIN, released at hand-back.
