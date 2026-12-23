# K_VILLAGETASK constructor of CVillageTaskPatrol with its table slot: READY, 2 rows; graded and tested 2026-12-23 (SR29)

Takes 0065ee66 out of K_CTORDTOR (004c3d30 stays there). The text of 0065ee66 is unchanged; with engine/CVillageTaskPatrol.h it emits ??_7CVillageTaskPatrol 0125a900, whose slot 4 is 0065eef1.

**0065eef1** = `?IsTaskAvailable@CVillageTaskPatrol@@UBE_NXZ` (Ego_r and FableWin list the const virtual member; slot 4 of the table). The row was a free function over a local struct S; it is the member of the shared header now: `return CreatureAssignedToTask.GetPItem() == 0;`. It has no direct caller; the class table is its only reference. No other row binds the old name.

The other eight slots of the table bind landed names.

VT_GONE.tsv of the kit (tab-separated): `0065ee66  ??_7CIntelligentPointerConstThing@@6B@  0065ee66  ??_7?$CIntelligentPointer@$$CBVCThing@@@@6B@` (same table 01237f1c under its true name, emitted by the row itself). Ready file: <lane>/VT_GONE.tsv. With it vtpre.sh gives: VTPRE OK, 1 row with a class table.

0099a380 stays split because of rows of account C, as K_CTORDTOR says.

Twin outside this plan: 0065ef86 is `?IsTaskAvailable@CVillageTaskPickCrops@@UBE_NXZ` under the same kind of name; it will stop the class table of 0065eeff when that row takes the shared header.

To claim: 0065eef1 (0065ee66 is claimed for K_CTORDTOR). No header edit.

Rows (2):

- 0065ee66 `<plans>/src4/0065ee66.cpp`: RELOCATION_MATCH; test PASS; self stays
- 0065eef1 `<plans>/src4/0065eef1.cpp`: RELOCATION_MATCH; test PASS; new self ?IsTaskAvailable@CVillageTaskPatrol@@UBE_NXZ

Names that become equal to the original (1): 0065eef1.

Lines table: `<plans>/K_VILLAGETASK_lines.tsv` (2 self, 2 source, 2 test, 2 call, 1 move, 2 stays_open). lmpre.sh: 0 new models, OK. closes.py: no name that is right today becomes split.
