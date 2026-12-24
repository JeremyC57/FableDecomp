# C_JUMPROLL_1: the unit of CPlayer::InitInterfaces makes retail's own deleting destructors and full class tables

Account C link-first kit, 4 rows and two add-only opt-ins in shared headers. 65 more rows include the changed unit without a text of their own (Option S thin rows); they are not in the kit and change nothing in their files.

## What was wrong

0x00488D10 `CPlayer::InitInterfaces` builds the player's 66 input processes, so its object holds their class tables and the deleting destructors in slot 0. Two of those copies were in use and differed from Fable.exe, in this row and in the 65 thin rows:

| Copy | Home | At HEAD | Fable.exe |
|---|---|---|---|
| `??_GCInputProcessJumpingAndRolling` | 0x0048D390 | 30 bytes, calls a destructor of the class that no function in Fable.exe is | 48 bytes: destroys the two lists at +0x3C and +0x38 (0x0048CA60, 0x0048CA00), then calls ~CAInputProcess 0x00A0D3D0 |
| `??_GCInputProcessCombat` | 0x0048D680 | 30 bytes: the deque at +0x28 was modelled as plain bytes | 40 bytes: destroys the deque (0x0048D520), then the same call |

Besides, each of the 66 class tables in the object had one slot, the destructor. In Fable.exe they have nine to eleven.

## What changes

| Row | Change | Basis |
|---|---|---|
| 0x00488D10 | seven switch lines. The destructor of CInputProcessJumpingAndRolling is left to the compiler; the position tracker has its deque; the three destructors the copies call are declared only; the class tables get all slots (FABLE_RETAIL_INPUTPROCESS_VTABLE, an existing opt-in) | the bytes of the two homes; the tables in Fable.exe |
| 0x0048D680 | ``CInputProcessCombat::`scalar deleting destructor'``, emitted by the compiler on the shared class (was the free function `CInputProcessCombat_CompositeScalarDeletingDestructor` with casts) | slot 0 of the class table 0x012380B4, whose RTTI locator names CInputProcessCombat |
| 0x00691130 | `CInputProcessQuestCompletionUI::ProcessInput` is virtual (`UAE`, was `QAE`) | Ego_r.pdb and FableWin.pdb; slot 4 of its class table 0x01237E00 holds the address (at 0x01237E10) |
| 0x0068B2E0 | `CInputProcessInventoryExperienceScreen::ProcessInput`, the same | Ego_r.pdb and FableWin.pdb; slot 4 of its class table 0x012377D4 holds the address (at 0x012377E4) |

The last two rows are here because the full tables name them: with the old names two of the 66 tables would have asked for functions that no row has. They use the retail view of engine/CInputProcessGameBase.h now, which declares the class table; the queries they call keep their names.

**Headers.** Both opt-ins are add-only and off by default. With them off, every including row compiles to the same object.
- engine/CInputProcessJumpingAndRolling.h: `FABLE_RETAIL_CINPUTPROCESSJUMPINGANDROLLING_IMPLICIT_DTOR` leaves the destructor undeclared. Ego_r.pdb has it out of line; Fable.exe has it only inside 0x0048D390.
- engine/CJoystickPositionTracker.h: `FABLE_RETAIL_CJOYSTICKPOSITIONTRACKER_DEQUE_MEMBER` gives the member RecentPositions its type, `std::deque<C2DVector>` (Ego_r.pdb), in place of 0x28 bytes. The size stays 0x28.

The switches for `~_List_base` and `~deque` exist already in stlport/fable_containers.h and stlport/fable_deque.h.

## Proof

- **Bytes.** Every row's own function was compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length. All 4 are equal, and every call and data reference with a known name goes to the address it has in Fable.exe. The thin rows were graded again with the changed unit: every own function is still equal and no used copy differs. logs/thin_rows.tsv lists them row by row, with the used differing copies at HEAD beside it.
- **Class tables.** vtgate2.py compares every slot with Fable.exe: all 66 input-process tables in the object of 0x00488D10 and the one in the object of 0x0048D680 are complete, and each slot names the function this kit or HEAD has at that address. At HEAD none of the 66 was complete.
- **Copies.** usedcopies.py finds no copy in the four objects that differs from its home, the deleting destructors that only a class table uses included. The checked list also holds the including row 0x0068F470, which the kit does not edit: three PeekTC copies in it differ from their homes (0x0065654A, 0x0059422B, 0x005C155B). Nothing uses them, and they are as at HEAD.
- **Copies outside the kit (step 6b).** None that differs. 66 landed objects outside the kit define ``CInputProcessCombat::`scalar deleting destructor'``, nearly all of them the thin rows; each copy is identical to the function of 0x0048D680 (comdat_cmp).
- **Selection change (step 7d).** The home 0x0048D680 goes from strong to pick-any: a deleting destructor, which the compiler writes with the class table. 66 landed objects outside the kit define it too; all are identical pick-any copies (see step 6b above).
- **Tests.** The test of 0x0048D680 is new: it deletes an object through the class table and checks the order (deque, base, free). The old one only printed its line. The other three are unchanged. All 4 pass, and so do the tests of the 73 including rows (logs/kit_tests.log, 77 rows).
- **Link (step 7b).** The kit's rows link without LNK2005 (HEAD: 66 lines).
- **Including rows (--headers).** 79 rows and tests include one of the changed headers or the unit. For 75 the text after the preprocessor differs, because the headers have more lines: rows and tests of this kit, the 65 thin rows, 0x00486C20 and 0x00691AD0, which have a text of their own with the same headers, and six rows that switch nothing on (0x00633420, 0x006338D0, 0x006339B0, 0x00633A60, 0x00636B70, 0x0068F470). Step 4 graded all 77 rows again on the staged kit: every own function equals Fable.exe. The object of 0x00633420 was compared as a whole file with the old and the new headers: only the time stamp differs.
- **Local models.** No row brings a new class of its own (local_models.py: 0 new).

**Names closed.** EXPECTED_MOVES.tsv: 3 (0x0048D680, 0x0068B2E0, 0x00691130). No name of A's wait list.

**LEFT.tsv.** Empty.

**Still open.** 0x0068B2E0 calls 0x005FB140 by the stand-in `PanMap(CMousePosition)`; the reader's list has the right name (`C2DVector`), as open work of another kit.

**Not checked.** The game was not run.

**Gate.** The full gate passed on FullDecomp-C 877a516d25; stage sha 4b926d0492872e021d66f07f2bd0e534b7804dbc.

## Landing

- Queue subject: land: the unit that builds the player's input processes makes retail's deleting destructors and full class tables
- Body: two used copies in the object of CPlayer::InitInterfaces, and in the 65 rows that share its text, differed from Fable.exe: the deleting destructors of the jumping-and-rolling and the combat input process. The first class leaves its destructor to the compiler now, the second has its deque. All 66 class tables have their full slots; for that two ProcessInput functions take their virtual PDB names. Every own function still equals Fable.exe. Two add-only opt-ins.
