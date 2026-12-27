# C_SCRIPTBASE_1: complete class tables for CScriptBase, the health bar script and a quest card test

Account C kit, made on C's second machine. 4 rows and the includer 0x00EFFCD0 (5 in the row list), 3 new tests, one shared header with one more declaration behind a switch that is off by default. No own function changes a byte, no compiler flag changes. Built with VC7.1 RTM (cl 13.10.3077) at 24f5090763, gated at 7664050240.

**On top: what needs reading**

- **No home changes its selection, and no row gets another name.**
- **0x00CBD4F0 becomes a thin row**: it includes the source of the constructor 0x00CB8110 and has no code of its own (Option S). At HEAD it had a second model of the class with a constructor that differs from 0x00CB8110 (73 bytes for 82).
- **0x00CB8110 keeps local containers.** With the shared ones its function has 73 bytes for 82.
- **The kit corrects tables and copies; it cures no fault in behaviour.**

## 1. What changes, and why

| Row | At HEAD | Now |
|---|---|---|
| 0x00CB8110, constructor of `CScriptBase` | the local class has one virtual function; its table 0x012C1648 has one slot of five | the class has the five of engine/CScriptBase.h: destructor, `RegisterMain`, `Main`, `Init`, `OnPersist`; the base class comes from engine/CBaseClassNonCopyable.h |
| 0x00CBD4F0, its deleting destructor | a second local model, the same short table | thin row of 0x00CB8110 |
| 0x00EFF930, `ShowTargetedThingsHealth` | local `CScriptThing` with stand-in slots and a table of 77 slots of 79; local script class | engine/CScriptThing.h and engine/CShowTargetedThingHealthScript.h; no local class is left |
| 0x00EEEF70, `CTestQuestCard1Script::Main` | `CScriptThing::IsAlive` as a body in the row, 21 bytes; its home 0x004AB130 has 28 | the body of the shared header (`CSCRIPTTHING_INLINE_ISALIVE`) |

- **0x00EEEF70 was named open in C_SPAWNEDHDR_4** (its wrong copy of `IsAlive`); it is cured here.
- **Why `CScriptBase` stays in the row 0x00CB8110:** the shared header has opaque containers, and its form with typed members is `novtable`, while this constructor stores the class table.
- **engine/CShowTargetedThingHealthScript.h**: `ShowTargetedThingsHealth` behind `FABLE_RETAIL_CSHOWTARGETEDTHINGHEALTHSCRIPT_THREAD`, a declaration only (Ego_r.pdb, FableWin.pdb; public). One other row sees the header, 0x00EFFCD0. With the switch off its text differs only in the line number inside the name of a size check (`fable_static_assert_N`); compiled with the new header its function equals its home as at HEAD. It stands in the kit's row list for that reason; its source does not change.

## 2. Evidence

- **Before the build, on 4b37a93047:** own functions equal in 4 of 4 rows. 5 class tables, 175 slots, every one right by name. Calls and data targets of 21 functions compared with their homes: no wrong name. 88 symbols that stand in both objects keep their selection. Strong-definition check: 0 clashes. The kit adds no class model to a row (local_models.py: 0 new).
- **Used copies** (uc_count.py): none differs from its home. At HEAD one did, `IsAlive` in 0x00EEEF70. Two unused copies of 0x00CBD4F0 that differed are gone.
- **On the built objects:** access letters of every name in the objects against the PDBs (access_def.py): objects 4 of 4 missing none | names with another letter 0. The used copies are the same as above.
- **Tests.** The first three rows have a new test that runs the row's own function from the row's object. The constructor: every field, the empty list, and the four functions called through the class table. The deleting destructor: called through slot 0 with four values of the flag. The health bar: three scenes of seven frames with every call in order, every way out, and the owner counts afterwards. The expected calls were taken from a run and then read against the source. 0x00EEEF70 keeps its landed test, which passes.
- **Control:** each of the 36 conditional jumps of these functions was turned round, one at a time; the tests notice all 36.

## 3. Counts by list entry

- **Four rows have their class tables right**: every slot name right, and no copy that a slot uses, or that such a function calls, differs from its home.

## 4. Not checked, and left out

- The two late returns of 0x00EFF930 keep their `inline_depth` regions, as at HEAD (`Revisit: inline-depth`).
- The order of functions in a linked image.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

None in the rows of this kit.

## Landing
- Queue subject: `land: complete class tables for CScriptBase and two script rows (C_SCRIPTBASE_1)`
- Body: `The local classes of three rows declared one or 77 of their virtual functions; they declare them all now. The fourth gets the shared body of CScriptThing::IsAlive.`
