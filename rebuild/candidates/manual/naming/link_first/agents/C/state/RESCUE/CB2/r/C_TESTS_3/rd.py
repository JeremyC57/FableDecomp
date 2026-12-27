FROM=': tests that watch a function of the C library really watch it now'
TITLE='tests that watch a function of the C library, NROWS rows'
SUBJECT='tests that watch malloc, strncmp, _ftol2, _purecall, operator new or operator delete now define them (NROWS rows, tests only)'
BODY='Tests only: no source, header or name changes. The tests sent a function of the C library to a trap with an alternate linker name. The linker takes such a name only when nobody defines the function, and the C library does, so the traps never worked. The tests define the functions now.'
PROBLEM='The 26 tests wanted to stop when the row calls a certain function of the C library. They did it with `/alternatename:_malloc=_Unexpected` and the like. The linker uses an alternate name only for a symbol that nobody defines, and the C library defines all of these, so the line did nothing: a row that called the function would have passed the test.'
SLOTLINE=''; NOTE_TABLES=''; WHAT={}
ITEMS=['''**The tests by watched function.**

| Rows | Watched | What the test does now |
|---|---|---|
| 0x00437500, 0x00438020, 0x00438570, 0x00438770, 0x004387F0, 0x00438990, 0x00438A20, 0x0043A080, 0x0043A380 | malloc, strncmp, _ftol2 | defines all three as traps |
| 0x004381B0 | malloc, _ftol2 | defines both as traps |
| 0x00438AA0 | strncmp | defines it as a trap; the test had its own malloc already |
| 0x004D483F, 0x004D486F, 0x007876D0, 0x00900241, 0x009E99C0, 0x00F2D6E0, 0x00DE8370, 0x00E54E90, 0x00E72630, 0x00E7C010, 0x00E97070, 0x00E9E420, 0x00ECE7F0 | _purecall | defines it; it goes to the trap that the test has already |
| 0x0070E8B0 | operator delete | defines it as a trap: only two deleting destructors in the row\'s object call it, and nothing calls those |
| 0x00B94540 | operator new, operator delete | defines both; they count the live blocks, as the stand-ins of the test were meant to |''',
'''**malloc in the C_PGUI_1 tests.** The start of the program and printf use malloc themselves. So the trap is set from the first line of `main` on, and printf gets a buffer of its own; before that the test\'s malloc hands out memory.''',
'''**What a pure call does at HEAD.** It was tried in all thirteen rows, with a call of `_purecall` put into the function under test. The library\'s own `_purecall` crashes in our test programs, with a read of address 0. In six rows the program ended with the crash report of wine (five) or did not end within 25 seconds (0x004D483F); in the seven quest scripts the test\'s own exception filter printed "FAIL crash". So no such row passed, but nothing said why. Now the test prints that the call was not expected.''']
TESTS='Every test passes against its landed row. 45 controls were run, one for each watched name of each row: the function under test calls the watched function once, and the test has to fail. All of them failed. For 0x00B94540 there is one more, a delete of a block that was never handed out.'
COMMENTS=''
OPEN='- 0x007DB280, 0x008F1CD0, 0x008BEB40 and 0x0046642A have a dead line of the same kind for a function that their test does not need to watch. They stay as they are; the lines go when the rows get their next test.\n- 0x0070E8B0 has two names, as at HEAD: CAnimateThing::Update in its own row, UpdateFrameLogic in the calls of 0x0077D190 and 0x007F8E20. This kit does not touch those two rows.'
