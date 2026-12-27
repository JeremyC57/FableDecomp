TITLE='the console\'s history and its command lines stand on CConsole, NROWS rows'
SUBJECT='nine functions of CConsole and the text constructor of CConsoleCommandLine stand on the shared classes, with the access letters of the PDBs (NROWS rows)'
BODY='The rows stood under a class CConsole_Retail or on a CConsole of their own, with hand-written lists, maps and strings. They stand on engine/CConsole.h now, whose history members are the STLport list and the list iterators of the PDBs. The text constructor of CConsoleCommandLine moves into its header, where FableWin.pdb has it.'
PROBLEM='The rows wrote CConsole, CConsoleCommandLine, the list and the map of inputs out by hand. 0x009EB260 stood under the made-up class CConsole_Retail, and 0x009EAF80 called 0x009EAC80 by the name ResetHistory, while the row of 0x009EAC80 is ScrollToHistoryBeginning: one address with two names.'
WHAT={
'FABLE_RETAIL_CCONSOLE_HISTORY':'CConsole.h: CommandLineHistory, VisibleHistoryStart, VisibleHistoryFinish and HistoryPos with the types of all three PDBs, at the same offsets, and the declarations of the eight private members that work on them',
'FABLE_RETAIL_CCONSOLECOMMANDLINE_TEXT_CTOR_BODY':'CConsoleCommandLine.h: the body of the constructor from a CCharString, as an inline function'}
ITEMS=['''**The names and the access letters** stand in all three PDBs for all ten functions. SendMessageToUser and the constructor are public, the other eight are private. FableWin.pdb has the nine functions of CConsole in lib_console2.cpp in the order of its lines, so they stay strong.''',
'''**0x009EEA10, the constructor of CConsoleCommandLine from a CCharString, is an inline function.** FableWin.pdb has it at 0x030AC600 on line 235 of lib_console2.hpp, behind the default constructor (223) and the copy constructor (229). Fable.exe has it expanded in 0x009EB260. It goes from strong to pick-any, with a line in HOME_CHANGE.tsv.''',
'''**0x009EAF80, 0x009EAB80 and ResetHistory.** The callee 0x009EAC80 had two names: its own row is ScrollToHistoryBeginning, this row called it ResetHistory. FableWin.pdb\'s copy of AddCommandLineToHistory (0x030ADF80) calls size, pop_back, push_front and ScrollToHistoryBeginning, and the row does the same now. ResetHistory is another function: it sets the history position to begin() (FableWin 0x030AF410). SetHistoryMode calls it first (FableWin 0x030AEF31). Fable.exe has it expanded in 0x009EAB80, and its own copy is 0x009EAA40.''',
'''**0x009EB220** had a helper `FindInput` of its own around the map\'s search. It calls `find` of the shared map now, whose search is the function 0x009EED20.''',
'''**0x009EC710, RunTextCommand,** was claimed with these rows. It stands on the shared classes already and needs no change, so it is not in the kit.''']
TESTS='All ten tests are written anew; the old ones were models that did not link the row. They call the function by an alternate linker name and stop at any call that is not expected. The history tests compare the whole console and all nodes before and after the call. 25 controls were run, each with one error in the function or in the shared header, and the tests failed on every one of them. Two of them give the dropped node back never and twice.'
COMMENTS='The head comments name the PDBs, the source lines, the callees by their shared names, and what is expanded.'
TOP='''**On top: what needs reading**

- **One home goes from strong to pick-any**, 0x009EEA10, with a line in HOME_CHANGE.tsv.
- **Used copies that differ from Fable.exe: none at HEAD, none with the kit** (usedcopies.py over the ten objects). With the kit two copies are written that nothing uses: ResetHistory in 0x009EAB80 and `std::less<CCharString>::operator()` in 0x009EB220 (booked in PK_DEBT.tsv, equal to the copy in 0x00501450; with a declaration of the search only, the row\'s own code changes).
- **ResetHistory** is not the function that 0x009EAF80 calls, as the old text had it (see the paragraph on it below).

'''
OPEN='''- 0x009EAA40 is ResetHistory (nine bytes: the history position is set to begin()). It has no row, so 0x009EAB80 has it `inline`.
- FableWin.pdb\'s copies go through six more small functions of the two classes: IsUserEntry, IsGuessMode, IsHistoryMode, CopyBackBufferToFrontBuffer, UnsetGuessMode and UnsetHistoryMode. The rows read and write the members in their place. Fable.exe has them expanded, and none of them has a row.
- CConsoleCommandLine::Reset (lib_console2.cpp 401) and SetString (428) are ordinary functions in FableWin.pdb and stay inline in the header, as at HEAD: Fable.exe has them expanded.
- The other rows of CConsole with a class of their own are not in this kit.
'''
FROM=', from the shared addresses that had more than one name'
SLOTLINE=''
