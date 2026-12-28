# C_CARDPOS_1: vector<CCardPositionsDef>::_M_fill_insert on the shared headers

Account C link-first kit, two rows, 0x004F9DF8 and 0x004F9CFC, no header, no name. 0x004F9DF8 leaves its own STLport and its own CCardPositionsDef and uses stlport/fable_containers.h and engine/CCardPositionsDef.h.

**On top.**

- **No exception and no differing copy.** The earlier draft of this kit wrote a deleting destructor of CCardPositionsDef with 28 bytes where 0x004EBE96 has 38. Account A found the cure (COORDINATION_LOG.md, 2026-12-28 08:10 UTC); it was measured again here and is in the row. Nothing is needed in slot_copy.tsv.
- **~CCardPositionsDef 0x004F9CFC turns from strong to pick-any** (MAY line of account A). The class records of Ego_r.pdb and FableWin.pdb mark the destructor as made by the compiler, and FableWin.pdb has the function (tc_register.obj) without a line. The 25 bytes agree: they store no class table. The row is now the object of its caller 0x004F9DF8 (call at 0x004F9F3B). HEAD wrote the destructor by hand; with it strong, the pick-any copy in the new object of 0x004F9DF8 would be a second definition.
- **Four inline devices** are in 0x004F9DF8, each measured alone; the `// Inline-budget:` line names them.
- **Not in this kit:** the comment in stlport/fable_containers.h that names this row comes with C_FILLINSERT_1. The switch FABLE_RETAIL_CCARDPOSITIONSDEF_DTOR_NOVTABLE of engine/CCardPositionsDef.h has no user after this kit; it goes with the next kit that touches that header.

## What was wrong

0x004F9DF8 had an STLport and a CCardPositionsDef of its own, with a table of its own making. With the shared class the object writes the real table 0x012439DC, whose 25 slots have the functions of Fable.exe.

## The destructor, called and expanded

- **What Fable.exe has.** The row calls ~CCardPositionsDef 0x004F9CFC at 0x004F9F3B. The deleting destructor 0x004EBE96 expands it and calls ~vector<C2DVector> 0x00440D60 at 0x004EBE9C. In ~CCardPositionsDef itself ~vector is expanded.
- **What gives it.** The table shows what each device does and what happens when it alone is left out.

| device | what it gives | left out alone |
|---|---|---|
| `#pragma optimize("s", on)` as the first line | a unit compiled for size | row 505 bytes for 362, deleting destructor 40 for 38 |
| /d2inlS16 | the deleting destructor expands ~CCardPositionsDef | deleting destructor 28 bytes, it calls ~CCardPositionsDef |
| FABLE_RETAIL_STLP_THING_FILL_EXIT_PASS33 | the row calls ~CCardPositionsDef for the copy of x | row 370 bytes |
| `#pragma inline_depth(1)` round the class header | the deleting destructor calls ~vector | deleting destructor 44 bytes, the free in place |

- **Range of the flag.** S15 is too small (28 bytes); S16, S17, S20 and S40 are right.
- **Flag alone.** Without the other devices no value works: up to S10 the copy is short, at S13 the row expands the destructor, and at S16 the copy has the free in place.

## Names

No name changes. No PDB lists `vector<CCardPositionsDef>::_M_fill_insert`, because the PDB builds use another STL; the name is STLport 4.6's.

## Tests

- **0x004F9DF8 has a new test that links the row's object.** At HEAD it was a model. It inserts with room (more and fewer elements behind the position than new ones, an element of the vector itself as x) and without room, where the growing function gets the arguments. Each definition and each block that is made for the copy of x is given back exactly once.
- **0x004F9CFC has a new test that links the row's object;** at HEAD it was a model. With and without a block of positions: the block is freed once, then the base destructor runs once, and the definition is not written to.
- **Control.** In the object one instruction at a time was changed and the test linked with it. 0x004F9DF8: 32 changed objects, 31 fail; the one that passes only has a larger stack frame. 0x004F9CFC: 2 changed objects, 2 fail.

## Proof

- **Bytes.** Both rows equal Fable.exe over their whole length, and every call and data reference goes to the address it has in Fable.exe.
- **Class table that leaves.** HEAD's object of 0x004F9DF8 wrote a table ??_7CDefPointeeBase@@6B@ of its own class; the row 0x0042D910 writes the real one, 0x01230BA0.
- **Tables.** Both objects hold the class table 0x012439DC. Every slot and every length agrees with Fable.exe (vtgate2.py, vtown.py), and slot 0 of each table was read apart (slot0.py). 
- **Copies that the row uses.** usedcopies.py: 0 used copies and 0 unused copies differ from their home.
- **Copies outside the kit (step 6b).** 0 clashes, 0 copies that differ.
- **Selection change (step 7d).** One home, 0x004F9CFC, goes from strong to pick-any. It stands in HOME_CHANGE.tsv and on the MAY list of home_change.py.
- **Step 7b (owner link).** No unresolved name and no double definition is gained.
- **Tests.** 2 rows have a test and pass it with the text of the kit (kit_tests.log).
- **Call targets (step 4c).** 15 references read, 0 to a wrong address or value.
- **Things (ROWDATA).** 2 rows read. They hold no constant, string or table of their own to compare.
- **Local models.** local_models.py: 2 sources, 0 new models. No row lays a local class over another object by a cast (viewcheck: 0).

**Names closed.** EXPECTED_MOVES.tsv is empty.

**NONAME lines** (calls to a name without a home, in the object of the row): none.

**Signature check** (pdb_sig_check.py): 0 names with another signature than in the PDBs.

**LEFT.tsv.** No line: the build proved all 2 rows that have a HEAD object.

**Not checked.** The game was not run.

## Open work

- None in these rows.

**Gate.** The full gate passed on FullDecomp-C 92fe81cc62; stage sha 0b2f23d76faed1cd6f887e75bdb464c38237a24d.

## Landing

- Queue subject: land: the fill insert of the card positions vector uses the shared classes, and its element's destructor is defined once
- Body: 2 rows. 0x004F9DF8 leaves its own STLport and its own CCardPositionsDef for the shared headers; its object has no copy that differs from its home. 0x004F9CFC, the compiler-made destructor, is a pick-any copy in the same object. Both have a test on the row's object.
