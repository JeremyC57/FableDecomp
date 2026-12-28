TITLE='three Main functions of the empty personal script without hidden compiler flags, 3 rows'
SUBJECT='three entity scripts of the empty personal script come out with plain compiler flags (3 rows)'
BODY='CUndeadFellow::Main, CLookAtMe1::Main and CMeanBandit::Main of NScript::CPersonalScript_EmptyScript stand as real function bodies in the shared header, behind one switch each, and compile to the bytes of Fable.exe with plain /O2 /Oy. The hidden flags /Og- /d2vol8 and /d2inlT28, one optimize pragma and five inline_depth places are gone. Four wrong copies of deleting destructors are gone with them.'
PROBLEM='0x00EF87D0 needed `/Og- /d2vol8`, `#pragma optimize("g", on)` and inline_depth at five places, 0x00EF4320 the hidden flag `/d2inlT28`, and the objects of all three held a wrong deleting destructor of CIsThingAlive.'
WHAT={}
ITEMS=['''**Flags.** Two catalog lines change (CATALOG_EDITS.tsv):

| Row | Flags at HEAD | Flags now |
|---|---|---|
| 0x00EF87D0 | `/O2 /Oy /W3 /Og- /d2vol8` | `/O2 /Oy /W3` |
| 0x00EF4320 | `/O2 /Oy /W3 /d2inlT28` | `/O2 /Oy /W3` |

The six Inline-budget lines and the pragmas of 0x00EF87D0 are gone too. 0x00EF5CB0 has no flags of its own.''',
'''**Header: engine/CPersonalScript_EmptyScript.h, only added lines.** Each of the three classes has a switch of its own (FABLE_RETAIL_UNDEADFELLOW_ORIGINAL_BODY, FABLE_RETAIL_LOOKATME1_ORIGINAL_BODY, FABLE_RETAIL_MEANBANDIT_ORIGINAL_BODY). With it the class has its constructor and its Main in the class text; without it every reader sees HEAD's text. The other 23 sources that read the header get the same text as before.

- CUndeadFellow's text stands twice in the header: without the switch at HEAD's place, with it behind CCinemaMan. Before CCinemaMan the compiler writes the shared predicate functions in another order, and this Main has 983 bytes instead of 1003. Moving HEAD's text would have changed what other rows read.
- GetParentScript is only declared in the three classes, as at HEAD. Its bodies stay in the rows 0x00EF42B0, 0x00EF1CF0 and 0x00EF4860, which define it strongly.''',
'''**The unit of 0x00EF87D0.** FableWin.pdb has all these classes in register_scripts.obj. VC7.1 writes the shared predicate functions by who asks for them first, so the file has the classes that come before CUndeadFellow there. 0x00EF5CB0 is a thin row of this file.''',
'''**Each helper of 0x00EF87D0 is needed**, measured by leaving one out (goal: Main 1003 bytes, no wrong copy):

| Left out | What comes out |
|---|---|
| the escort script | CTraderToEscort::Main 14596 (home 14510) |
| CAttackingBandit | deleting destructor of CIsThingAlive 30 (45), CTraderToEscort::Main 14414 |
| CBanditWalker | deleting destructor of the three-term CPredicate_And 75 (53) |
| CCinemaMan | CUndeadFellow::Main 983 |''',
'''**Forms tried, in short.**

- 0x00EF87D0 in the file of 0x00EF5FF0, plain flags: Main 951 with the body in the class, 983 with the copy constructor of CScriptThing in sight, 1003 with the class behind CCinemaMan as well. There the five Alloc functions came out with 155 bytes for 145. In a file of its own with the helpers no Alloc is written, and nothing is wrong.
- 0x00EF4320: 464 without the `for` macro around the header, 431 with ~CIsThingAlive in sight (11 orders of helpers and 3 of classes make no difference), 420 with the destructor only declared (home 0x00E241B0).
- The `for` macro: FableWin.exe tests a constant and jumps over the loop at the head of CMeanBandit::Main (0x03AF3CA0) and of CLookAtMe1::Main (0x03AEB110).
- 0x00EF4B40 CTestPerson::Main does not come out without `/d2inlT36` (1368 and 1241 bytes): Fable.exe calls the constructor 0x007E72A0 for the handle of the hero, and here it is expanded. The row stays as it is and is not in the kit.''',
'''**One copy differs from its home, as at HEAD, and nothing uses it:** the deleting destructor of CIsThingAlive 0x00CDF160 in 0x00EF4320, 30 bytes for 45. The link takes the home's. ~CIsThingAlive must not be in sight there, see above.''']
TESTS='''All three tests link the row's own object.

- **0x00EF4320** is written anew; HEAD's test ran a model of the function. It runs ten ways out, one at each question whether the thread ends, and three courses of the hero's clothes. Each run is compared as one line.
- **0x00EF87D0** keeps HEAD's nine runs. The predicates are the ones of the object now: their tables, what each part holds, and that all of them have ended before the first frame.
- **0x00EF5CB0** keeps HEAD's runs and also knows how much has happened at each question whether the script ends. The predicate is the one of the object.

Functions of the other scripts in the objects are stand-ins that end the test when they are called. 36 controls, each with one error in the function (13, 12 and 11): all fail their test.'''
COMMENTS='The heads of the three files name the plain flags, the unit and why a class or a destructor stands where it does.'
TOP='''**On top: what needs reading**

- **Scaffolding, not retail:** helpers in an unnamed namespace, each constructing one class, so that the compiler writes its table and its Main: seven in the file of 0x00EF87D0, one in that of 0x00EF4320. Both places are marked. Nothing calls them.
- **CUndeadFellow's text stands twice in the header**, once at each place; the reason is below.
- **One unused copy stays wrong as at HEAD**: the deleting destructor of CIsThingAlive in 0x00EF4320.
- **Two catalog flag lines change**, both to the plain flags.

'''
OPEN='''- 0x00EF4B40 keeps `/d2inlT36` and its two wrong copies.
- The unused copy in 0x00EF4320.
'''
FROM=', from the open tables'
SLOTLINE=''
