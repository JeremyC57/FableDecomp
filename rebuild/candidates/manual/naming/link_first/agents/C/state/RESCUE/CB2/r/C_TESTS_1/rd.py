FROM=': behaviour tests that four landed kits describe and do not contain'
TITLE='17 behaviour tests that four landed kits name but did not bring, NROWS rows'
SUBJECT='17 behaviour tests that four landed kits name but did not bring (NROWS rows, tests only)'
BODY='Tests only: no source, header or name changes. The READMEs of C_TAVERN_1 (11 tests), C_JACKRUSH_1 (3), C_PSCTAB_1 (2) and C_PERSTAB_1 (1) described tests that their kits did not contain. Four catalog lines get another PassPattern.'
PROBLEM='The texts of these 17 tests lay in the work folder of the builder and never became part of a kit, so the landed rows kept their old tests.'
SLOTLINE=''; NOTE_TABLES=''; WHAT={}
ITEMS=['''**Tests that link the row's object (8).**

| Row | Kit | What the test checks | Test at HEAD |
|---|---|---|---|
| 0x007DB280, 0x008F1CD0 (constructors) | C_TAVERN_1 | the base constructor runs first with the same owner; the vectors and pointers are zero; every other byte stays; slot 0 of the class table is the deleting destructor | a copy of the text |
| 0x007D5F10 (deleting destructor) | C_TAVERN_1 | both effect pointers are released in order, the base destructor runs once after them, the object is freed only with bit 0 of the flags | only printed PASS |
| 0x007D79A0, 0x007DCA70, 0x008F2AC0 (deleting destructors) | C_TAVERN_1 | the same | a copy of the text |
| 0x00AE89E0, 0x00AE8A80 (`GetEmitterTemplate`, two overloads) | C_PSCTAB_1 | with a bank, without one, and handle 0, where the two overloads differ | a copy of the text or a model |''',
'''**Tests that do not link the row (9).** 0x005EC0F0, 0x007D7520, 0x007D7FD0, 0x008EF390, 0x008F1720 (C_TAVERN_1), 0x008C3A70, 0x008C3A80, 0x008C3A90 (C_JACKRUSH_1) and 0x004AA360 (C_PERSTAB_1). They follow the names, members and parameters of the landed rows, but they test a copy of the text, as at HEAD, and say nothing about the row\'s object.''',
'''**Four tests failed as they were first written.** 0x007D5F10, 0x007D79A0, 0x007DCA70 and 0x008F2AC0 did not pass against the landed rows. The rows are right; the tests were wrong, for two reasons:
  - Each test sent the function under test to its own trap (`Unexpected`) with one linker line. The harness first links a test alone. With that line this worked, so the row's object was never used. The line is gone.
  - The PassPattern of the catalog did not fit the text that the test prints. For 0x007D5F10 it was `PASS_007d5f10`; for the other three it named a foreign class (`CLandscapeBackgroundPatch_<address>_TEST PASS`). `CATALOG_EDITS.tsv` sets it to `<address>_TEST PASS` in these four rows.''',
'''**Deliberate errors.** All eight tests that link their row were run against a copy with an error, and all eight failed as they should:
  - The four deleting destructors have no text of their own. One error serves for all four: in a copy of engine/CTCTavernGameCardBase.h the member `ParticleEffects` has plain pointers, so nothing releases the effects.
  - 0x007DB280 writes one member more (`CurrentPlayerCards`), 0x008F1CD0 leaves out `HighlightedCard(0)`.
  - 0x00AE89E0 does not test handle 0, 0x00AE8A80 does.
  The nine other tests had no such trial.

The four destructor tests do not check that the vectors' own blocks (Cards, Pack and the others) are freed; they count only the deletes of the object itself.''']
TESTS='See above.'; COMMENTS=''
OPEN='- The nine tests that hold a copy of the text could link their rows.'
