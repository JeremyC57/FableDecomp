# C_TESTS_1: 17 behaviour tests that four landed kits name but did not bring, 17 rows

Account C link-first kit: behaviour tests that four landed kits describe and do not contain. No function changes: every row's own bytes are Fable.exe's before and after.

## 1. What changes

17 rows get another test. No source, header or name changes; four rows get another PassPattern in the catalog.

**PassPattern** of the catalog (CATALOG_EDITS.tsv): 0x007D5F10 PASS_007d5f10 -> 007d5f10_TEST PASS, 0x007D79A0 CLandscapeBackgroundPatch_007d79a0_TEST PASS -> 007d79a0_TEST PASS, 0x007DCA70 CLandscapeBackgroundPatch_007dca70_TEST PASS -> 007dca70_TEST PASS, 0x008F2AC0 CLandscapeBackgroundPatch_008f2ac0_TEST PASS -> 008f2ac0_TEST PASS.

**Why.** The texts of these 17 tests lay in the work folder of the builder and never became part of a kit, so the landed rows kept their old tests. The kit has 17 rows.

**Tests that link the row's object (8).**

| Row | Kit | What the test checks | Test at HEAD |
|---|---|---|---|
| 0x007DB280, 0x008F1CD0 (constructors) | C_TAVERN_1 | the base constructor runs first with the same owner; the vectors and pointers are zero; every other byte stays; slot 0 of the class table is the deleting destructor | a copy of the text |
| 0x007D5F10 (deleting destructor) | C_TAVERN_1 | both effect pointers are released in order, the base destructor runs once after them, the object is freed only with bit 0 of the flags | only printed PASS |
| 0x007D79A0, 0x007DCA70, 0x008F2AC0 (deleting destructors) | C_TAVERN_1 | the same | a copy of the text |
| 0x00AE89E0, 0x00AE8A80 (`GetEmitterTemplate`, two overloads) | C_PSCTAB_1 | with a bank, without one, and handle 0, where the two overloads differ | a copy of the text or a model |

**Tests that do not link the row (9).** 0x005EC0F0, 0x007D7520, 0x007D7FD0, 0x008EF390, 0x008F1720 (C_TAVERN_1), 0x008C3A70, 0x008C3A80, 0x008C3A90 (C_JACKRUSH_1) and 0x004AA360 (C_PERSTAB_1). They follow the names, members and parameters of the landed rows, but they test a copy of the text, as at HEAD, and say nothing about the row's object.

**Four tests failed as they were first written.** 0x007D5F10, 0x007D79A0, 0x007DCA70 and 0x008F2AC0 did not pass against the landed rows. The rows are right; the tests were wrong, for two reasons:
  - Each test sent the function under test to its own trap (`Unexpected`) with one linker line. The harness first links a test alone. With that line this worked, so the row's object was never used. The line is gone.
  - The PassPattern of the catalog did not fit the text that the test prints. For 0x007D5F10 it was `PASS_007d5f10`; for the other three it named a foreign class (`CLandscapeBackgroundPatch_<address>_TEST PASS`). `CATALOG_EDITS.tsv` sets it to `<address>_TEST PASS` in these four rows.

**Deliberate errors.** All eight tests that link their row were run against a copy with an error, and all eight failed as they should:
  - The four deleting destructors have no text of their own. One error serves for all four: in a copy of engine/CTCTavernGameCardBase.h the member `ParticleEffects` has plain pointers, so nothing releases the effects.
  - 0x007DB280 writes one member more (`CurrentPlayerCards`), 0x008F1CD0 leaves out `HighlightedCard(0)`.
  - 0x00AE89E0 does not test handle 0, 0x00AE8A80 does.
  The nine other tests had no such trial.

The four destructor tests do not check that the vectors' own blocks (Cards, Pack and the others) are freed; they count only the deletes of the object itself.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. The row texts are those of HEAD.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse.
- Slot names against the homes: all 434 slots of the 4 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- No used copy in the kit's objects differs from its home.

## 3. Open work

- The nine tests that hold a copy of the text could link their rows.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 17.
- Behaviour tests (`logs/kit_tests.log`): 17 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 17 rows pass, 0 stop.
- Call targets (step 4c): C_TESTS_1: 61 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_TESTS_1: 17 rows read, 0 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 17 row objects, 0 clashes; 0 new self names, 0 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 0.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_TESTS_1 renamed homes 0 call sites 0 groups to look at 0
- Local classes (`local_models.py`): 0 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 381 names, 0 wrong.
- Pre-check with all steps (1 to 4, 3d, 5, 4c, 4d, 6b, 6, 7b): passed on this build (`logs/precheck.log`, last line).
- **Selection change (step 7d).** No home changes.
- Full gate, all steps, on this stage: GATES_PASS on c506676432 (`logs/land_check.log`).

## Landing

- Queue subject: land: 17 behaviour tests that four landed kits name but did not bring (17 rows, tests only)
- Body: Tests only: no source, header or name changes. The READMEs of C_TAVERN_1 (11 tests), C_JACKRUSH_1 (3), C_PSCTAB_1 (2) and C_PERSTAB_1 (1) described tests that their kits did not contain. Four catalog lines get another PassPattern.
