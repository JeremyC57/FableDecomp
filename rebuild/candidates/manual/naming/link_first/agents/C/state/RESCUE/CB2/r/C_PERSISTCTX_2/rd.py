TITLE='the text loaders of CPersistContext stand in one file, 7 rows'
SUBJECT='seven functions of lib_persist_context.cpp stand in one file, in the order of their source lines'
BODY='The two loaders for components each held a second strong CleanOutLine beside its row 0x009BB0D0, with other registers, and a second text of the constructor. FableWin.pdb has all seven functions in lib_persist_context.cpp. They stand in one file now, on engine/CPersistContext.h and engine/CStringParser.h, with the parameters and locals of FableWin.pdb. No device is needed and no shared header changes.'
PROBLEM='0x009BBCC0 and 0x009BC120 held a strong CleanOutLine beside its row 0x009BB0D0 (line 355 of the table of the double definitions), with other bytes than Fable.exe has there, and a second text of the constructor 0x009BADD0. 0x009BB0D0 and 0x009BBA40 modelled string, parser and context with classes of their own.'
WHAT={}
ITEMS=['''**One file, 7 functions**, at 0x009BADD0, in the order of the source lines of lib_persist_context.cpp (FableWin.pdb): the constructor (6-8), Init (33-44), CleanOutLine (196-208), TransferVectorLoadText (230-388), TransferObjectLoadText (405-427), TransferSubComponentLoadText (441-495) and TransferVectorOfSubComponentsLoadText (500-584). The other functions of that source file are not touched.''',
'''**The constructor.** lib_persist_context.cpp has four constructors; this one is `CPersistContext(CStringParser& parser, void (__fastcall* error_handler)(const CCharString&), bool use_defaults, const CDefinitionManager* pdef_manager, const CSymbolMap* psymbols, CCharString* pstring_to_clear)`. Its body is one call of Init with the same six parameters, as FableWin.pdb has it. The template that only wrote the constructor out in 0x009BADD0 is gone, and the row changes from pick-any to strong (TO_STRONG.tsv): it is an ordinary function of the .cpp. The only other landed objects that hold a copy are 0x009BBCC0 and 0x009BC120, both in this kit; the 24 other users call it.''',
'''**CleanOutLine.** Fable.exe has it at 0x009BB0D0. Six landed rows in other files call it; in this file TransferVectorLoadText calls it in three places and TransferVectorOfSubComponentsLoadText in one, and everywhere else the loaders expand it. The one text gives all of that: the bytes of 0x009BB0D0, the same calls and the same expansions.''',
'''**No device.** What is called and what is expanded comes out right by itself; no row has a flag or an Inline-budget line.''']
TESTS='All 7 tests are written anew and link their row; the old ones called models of their own. The loaders are tested with marked texts: the parts in braces have to be blank afterwards. Every case also asks that nothing else in the context changes, that the parser of the context stands where it stood, and that every string and every parser that the function makes is given back once. The cases of the old tests are kept (every command, every message, SingleTransfer, no string to clean, Finished set at the start). 46 controls, each with one error in the row, all fail.'
COMMENTS='The head comments name the source lines of FableWin.pdb.'
TOP='''**On top: what needs reading**

- **One name with a double definition is cured**: line 355 (CleanOutLine) of A's table.
- **0x009BADD0 changes from pick-any to strong** (TO_STRONG.tsv).
- **Behaviour of the original that looks odd and stays**: `v.clear(` without the closing bracket gives the message about the semicolon; `v.resize(n` without it gives no message at all; a sub-component without a semicolon is reported and loaded all the same, and stays in the text.

'''
OPEN='''- The other functions of lib_persist_context.cpp keep their files.
'''
FROM=', from A\'s table of the double definitions'
SLOTLINE=''
