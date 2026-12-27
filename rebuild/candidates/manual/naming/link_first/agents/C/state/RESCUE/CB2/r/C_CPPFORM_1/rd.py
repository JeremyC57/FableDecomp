TITLE='functions of a .cpp file that were landed as inline ones, NROWS rows'
SUBJECT='ContainsRegion, two constructors and a destructor of the chunked file are ordinary functions again, in one file with the functions that expand them (NROWS rows)'
BODY='CQuestManager::CActiveQuest::ContainsRegion, the constructor and the destructor of CChunkedFileChunk and the constructor of CChunkedFileRawDataChunk were pick-any. FableWin.pdb has all four on lines of a .cpp file. They are strong now. The functions that Fable.exe has them expanded in stand in the same file: ReadFromFile of the super chunk with its two constructors and its destructor, and two functions of CQuestManager.'
PROBLEM='The four functions were written `inline`, so that several rows could expand them without a second strong definition. In the retail source they are ordinary functions, and the functions that expand them stand in the same source file. 0x00AA8360 had a class family of its own beside the shared headers.'
WHAT={}
ITEMS=['''**Why the four are strong.** srclines.py on FableWin.pdb gives lines of a .cpp file for each: ContainsRegion quest_manager.cpp 2867-2874, the constructor of CChunkedFileChunk lib_chunked_file.cpp 161-164, its destructor 170-171, the constructor of CChunkedFileRawDataChunk 655-658. A second reading agrees: Fable.exe has them expanded only in functions of the same source file. TO_STRONG.tsv has a line for each.''',
'''**The file of 0x00AA8830** (CChunkedFileSuperChunk::ReadFromFile) had seven functions of lib_chunked_file.cpp already. The two constructors of the super chunk, 0x00AA8360 and 0x00AA83B0, and its destructor 0x00AA8490 are in it now; they expand the constructor and the destructor of CChunkedFileChunk. The functions stand in the order of their addresses in Fable.exe. The three get /GS, the flag of that file; none of them has a buffer that needs a check, and their bytes do not change.''',
'''**The file of 0x004B01B0** (CQuestManager::IsRegionValidInRegionLockingMode) has ContainsRegion 0x004AFD80 and IsActiveQuestInRegion 0x004AFDD0 as well now, in the order of their addresses. The file-local helper that took the address of ContainsRegion to keep a copy of it is gone.''',
'''**engine/CQuestManager.h.** The two inline bodies of ContainsRegion behind FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST_REGIONLOCK are one declaration now, and FABLE_RETAIL_CQUESTMANAGER_CONTAINSREGION_BOOL_ARMS is gone: the three rows of this kit were its only users. The comment "Not with _CONTAINSREGION" went with them: both switches may stand together now, and the function is declared once. Two more rows use the switch, 0x004B3860 and 0x004B3A20; neither calls ContainsRegion.''']
TESTS='Nine of the ten tests are written anew; the old ones were models that did not link the row. The test of 0x00AA8830 does not change; it is a model too (see "Open work"). The new ones call the function by an alternate linker name and stop at any call that is not expected. The chunk tests compare every byte of the object. That of the destructor 0x00AA8490 holds chunks in both arrays, one of them twice and one that somebody else holds too, and counts each release and each block that is freed. That of 0x004B01B0 runs every choice of four quest names, one of them unknown. 25 controls were run, each with one error in the function, and the tests failed on every one of them.'
COMMENTS='The head comments name the PDB, the source lines, the callees and what is expanded.'
TOP='''**On top: what needs reading**

- **Four homes go from pick-any to strong**: 0x004AFD80, 0x00AA7590, 0x00AA75C0 and 0x00AA76D0, each with a line in TO_STRONG.tsv. The reason is the source line in FableWin.pdb.
- **Three rows get /GS**, because they join a file that is compiled with it: 0x00AA8360, 0x00AA83B0 and 0x00AA8490. CATALOG_EDITS.tsv has the lines.
- **One shared header changes**, engine/CQuestManager.h, for five rows; three of them are in this kit.

'''
OPEN='''- The test of 0x00AA8830 is a model of the function with classes of its own and does not link the row.
- 0x005FD0F0 calls ContainsRegion through a class of its own.
- home_change.py lists 0x004AFD80, 0x00AA7590, 0x00AA75C0 and 0x00AA76D0 among the homes that may go from strong to pick-any. By the source lines they should not.
- 0x00ABC890, 0x00ABC7B0, 0x009FC5C0 and 0x0083FBC0 were on the same list of pick-any rows. They are strong already.
'''
FROM=', from the list of pick-any rows whose source is a .cpp file'
SLOTLINE=''
