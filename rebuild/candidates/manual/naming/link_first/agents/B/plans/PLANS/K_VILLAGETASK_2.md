# K_VILLAGETASK_2 CVillageTaskPickCrops: constructor and two table slots: READY, 3 rows; graded and tested 2026-12-23 (SR29)

CVillageTaskPickCrops on engine/CVillageTaskPickCrops.h (as K_VILLAGETASK did for CVillageTaskPatrol). No header edit.

- **0065eeff** constructor: name stays; it had row-local CVillageTask / CIntelligentPointer models. On the shared header it emits ??_7CVillageTaskPickCrops 0125a928.
- **0065ef86** = `?IsTaskAvailable@CVillageTaskPickCrops@@UBE_NXZ`, slot 4 of that table; it was a free function over a local struct S.
- **00860c00** = `?AssignCreatureToTask@CVillageTaskPickCrops@@UAEXABVCThing@@@Z`, slot 8; it was a non-virtual member with a CBaseObject* argument.

Both names are in Ego_r and FableWin with these prototypes. Neither row has a direct caller (only the table). The other seven slots bind landed names. No landed row binds an old name.

vtpre.sh: VTPRE OK, 2 rows with a class table (folder <lane>/K_VILLAGETASK_2). No VT_GONE line. No used differing copy. No address of OPEN.tsv is closed by it.

Last lines of 0065eeff: `#pragma optimize("", on)` is scaffolding, marked so in the text (as in 0065ee66).

Same kind of row left, not in this plan: 00860750 (Horn), 00860560 (Torch) and 00860e20 (SecuritySweep) are landed as non-virtual AssignCreatureToTask(CBaseObject*); they will stop the class table of 0065edba, 0065ed08 and 0065dce8 when those constructors take their shared headers. The text of 00860c00 fits them with another class name (retail bytes are the same; SecuritySweep has the member at +0x08).

To claim: nothing new (0065eeff 0065ef86 00860c00 are claimed).

Rows (3):

- 0065eeff `<plans>/src4/0065eeff.cpp`: RELOCATION_MATCH; test PASS; self stays
- 0065ef86 `<plans>/src4/0065ef86.cpp`: RELOCATION_MATCH; test PASS; new self ?IsTaskAvailable@CVillageTaskPickCrops@@UBE_NXZ
- 00860c00 `<plans>/src4/00860c00.cpp`: RELOCATION_MATCH; test PASS; new self ?AssignCreatureToTask@CVillageTaskPickCrops@@UAEXABVCThing@@@Z

Names that become equal to the original (2): 0065ef86 00860c00.

Lines table: `<plans>/K_VILLAGETASK_2_lines.tsv` (3 self, 3 source, 3 test, 1 call, 2 move, 1 stays_open). lmpre.sh: 0 new models, OK. closes.py: no name that is right today becomes split.
