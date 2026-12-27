TITLE='the string parser\'s inline constructor and its user, NROWS rows'
SUBJECT='the inline constructor of CStringParser and its user CParticleEmitterDatabase::Load (NROWS rows)'
BODY='The constructor of CStringParser is the inline one of its header now, in its own row 0x00404720 and in 0x00AE8D50, which had written it out a second time.'
PROBLEM='0x00404720 stood on hand-written classes and gave the shared address of `CCharString::NullChar` (0x0129AAF4) a name of its own. The constructor was a strong function although it stands in a header, and 0x00AE8D50 brought a second strong one.'
WHAT={}
ITEMS=['''**The constructor of CStringParser is an inline function.** FableWin.pdb has it at 0x01871F40 on line 134 of lib_string_parser.hpp; lines 132 and 133 are the default constructor (0x01AB0330) and the one with a const char* (0x01912510). So 0x00404720 goes from strong to pick-any, with a line in HOME_CHANGE.tsv, and 0x00AE8D50 (CParticleEmitterDatabase::Load) uses the header\'s constructor instead of its own strong one. The copies in 0x004959E0, 0x005248B0, 0x0083E1F0, 0x009BBCC0, 0x00AF4900 and 0x00AE8D50 equal the new home (comdat_cmp.py).''',
'''**Helpers that Fable.exe does not have.** An inline function is written out only where something uses it. 0x00404720 has two templates in an unnamed namespace for that, `construct` and `destroy`. `destroy` is there because the file also writes the deleting destructor of the class: with the destructor used once it gets the form of 0x004047D0, as in the landed file of that row.''']
TESTS='Both tests are written anew and link the row\'s object: they call the function by an alternate linker name and stop at any call that is not expected. The old ones were models that did not link the row. Fifteen controls were run, each with one error in the function or in the shared header that holds its body, and the tests failed on every one of them. Two of them call operator delete where the function must not.'
COMMENTS='The head comments name the PDBs, the callees by their shared names, and the helpers.'
TOP='''**On top: what needs reading**

- **One home goes from strong to pick-any**, 0x00404720, with the proof in HOME_CHANGE.tsv and in the paragraph on it below.
- **Two rows of the plan are not here.** 0x005DCF70 (CAnimationSet::Remove) and 0x00471A09 (the assignment of CAnimationEntry) follow in C_ANIMENTRY_1. With 0x00471A09 as pick-any, nine landed objects would keep a copy of it that differs from the home; that kit cures them.

'''
OPEN='''- 0x0129AAF4, `CCharString::NullChar`, keeps its second name in 0x005DCF70 until C_ANIMENTRY_1. The README of C_NULLCHAR_1 names this kit for it; that is no longer so.'''
FROM=', from the shared addresses that had more than one name'
SLOTLINE=''
