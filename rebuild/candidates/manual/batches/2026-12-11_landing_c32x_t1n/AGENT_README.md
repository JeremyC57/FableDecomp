# C32X run t1n: Codex pass 32 row 0x006A03A0 CCreatureAction_UseObject::Initialise (new row; cleared by run t1)

Row: 0x006A03A0 `?Initialise@CCreatureAction_UseObject@@UAEXXZ`. New row, C32V run form.
- Codex's source and test are unchanged; the test is Codex's bucket-A includes-row form.
- PDB sets: egor, fablewin. No BOUNDS line (the extent ends in padding).
- STATUS before: HELD on TRK:005e3a50 (the callee's global self would have split). Run t1 clears it.

## Gates
- **Grade:** RELOCATION_MATCH PASS, strict and plain. Purity genuine. No banned text.
- **pk_all:** 6 EQ, 11 EQ_AMBIG, 31 NOADDR, no NEQ. The EQ_AMBIG lines are all `??_GCCharString@@QAEPAXI@Z`, the known R-PK-GSELF-2 case (as 0x007FF2F0). DEBT.tsv carries the line.
- **objcheck9:** 1 bad at HEAD (the std:: `sort` spelling, unbound). 0 bad with t1's self symbols and this run's table adds applied (evidence/OBJCHECK9_after_t1.txt).
- **Link:** 17 definers, 0 own duplicates at HEAD. Relinked with t1's three new objects: 0 own duplicates (evidence/LINK_with_t1.txt). The other duplicates listed there are pre-existing between definers: the comparator in the three sort rows, and a CLandscapeBackgroundPatch deleting destructor.

## Table (TABLE_CHANGES.tsv: two adds, witness 0x006A03A0)
- `??$sort@PAVCCharString@@@std@@YIXPAVCCharString@@0@Z` -> 0x005E3A50 (t1's new self spelling).
- `?GetDummyObjectNamesStartingWith@CTCGraphicAppearance@NGraphicAppearance@@...` -> 0x004BDD70.

## Tracker
- evidence/TRACKER_SIM.tsv (read by the lander): the increment on top of t1, 0x006A03A0 `-` -> agree_pdb.
- evidence/TRACKER_SIM_combined_t1_t1n.tsv: t1 + t1n together, the eight moves above plus 0x006A03A0.

## T3_PORT_QUEUE lines settled
None. T3_PULL.tsv is empty.

## Landing order
After t1.
