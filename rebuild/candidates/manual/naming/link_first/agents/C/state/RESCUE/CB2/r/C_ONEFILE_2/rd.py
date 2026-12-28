TITLE='CWideString in one file, 18 rows'
SUBJECT='18 functions of CWideString stand in one file, in the order of lib_wide_string.cpp; the wrong copies of five of them are gone (18 rows)'
BODY='The functions of lib_wide_string.cpp were built from 18 files, many with a class of their own and copies of the other functions. Seventeen functions stand in one file now, in the order of the source lines, on fable_string.h and with one set of flags; the body of UnassignString stays in the header. All 18 rows get a new test that links the object of the row.'
PROBLEM='The four operators + wrote strong copies of the functions they call, with other bytes than Fable.exe: AllocStringData with 90 and 64 bytes for 121, MakeOwnCopyOfData with 42 for 128, UnassignString with 59 for 62, the constructor from a text with 52 for 104 and operator+=(wchar_t) with 74 for 203.'
FROM=", from A's list of double definitions"
SLOTLINE=''
WHAT={'FABLE_RETAIL_CWIDESTRING_SETSTRING_DECL':'fable_string.h: SetString(const wchar_t*, long) is only declared; the file of this kit defines it at its place, lib_wide_string.cpp 458-484'}
TOP='''**On top: what needs reading**

- **The copies, and what Fable.exe calls** (realcall.py; the PDBs were searched for overloads and the tables for second homes):

| Row | Copy at HEAD | Bytes, copy and home | Fable.exe calls |
|---|---|---|---|
| 0x0099BE70, 0x0099BF30, 0x0099BFF0 | AllocStringData | 90, 121 | 0x0099B3C0, by way of MakeOwnCopyOfData 0x0099B560 |
| 0x0099C120 | AllocStringData | 64, 121 | the same |
| 0x0099BE70, 0x0099BF30, 0x0099BFF0, 0x0099C120 | MakeOwnCopyOfData | 42, 128 | 0x0099B560, by way of operator+= |
| 0x0099BE70, 0x0099BF30, 0x0099BFF0 | UnassignString | 59, 62 | 0x0099B4D0, in the row itself |
| 0x0099BFF0 | the constructor from a text | 52, 104 | 0x0099B6B0, in the row itself |
| 0x0099C120 | operator+=(wchar_t) | 74, 203 | 0x0099B9A0, in the row itself |

- **AllocStringData has two overloads in the PDBs**, `(const wchar_t*, long)` and `(unsigned long)`. The copies were stand-ins of the first, 0x0099B3C0. The second is 0x0099B380 in Fable.exe, 55 bytes, `new CWideStringData(length)`; it stands in UNREFERENCED_INCOMPLETE and gets no row. The other functions have one overload and one home each. After the kit all copies are equal to their homes.
- **One device**: `__forceinline` on SetString(const wchar_t*, long), with an Inline-budget line. Seven functions expand it in Fable.exe and call AllocStringData. Without it the constructor 0x0099B6B0, the two operators += for a text and a letter, and 0x0099BFF0 call SetString. The two means before it are closed. The flags were tried on the whole file with SetString in plain C++, and 0x0099B6B0 differs with every value:
  - /d2inlS 15, 20, 40 to 54: no change; the functions that call SetString differ, 0x0099B6B0, 0x0099B800, 0x0099B860, 0x0099B940, 0x0099B9A0, 0x0099BFF0 and 0x0099C1E0. From 55 on (55 to 58, 60, 80, 120, 200) AllocStringData is expanded everywhere, and up to 14 of the 18 differ, 0x0099B560, 0x0099B720, 0x0099B7D0, 0x0099BE70, 0x0099BF30 and 0x0099C120 among them.
  - /d2inlT 1, 50, every value from 56 to 100, every second one to 148, every tenth from 150 to 300, every hundredth to 2000, then 5000 and 20000. From 57 to 67 SetString is expanded and AllocStringData called, as in Fable.exe, but UnassignString is called too: 0x0099B6B0 has 64 bytes for 104, and 0x0099B800, 0x0099B860, 0x0099BFF0 and 0x0099C1E0 differ. From 68 to 83 SetString is called. From 84 on AllocStringData is expanded in 0x0099B6B0, 183 bytes; the fewest that differ are five, at 84, and from 150 on it is 13 or 14.
  - 89 pairs of both, S 30 to 1000 with T 57 to 2000: at least six functions differ, 0x0099B6B0 always.
 A direct text without SetString expands AllocStringData in 0x0099B6B0 and 0x0099B9A0.
- **/Gr on all 18 rows**; at HEAD two have it. operator+=(wchar_t) needs it for the call of `std::uninitialized_fill_n` 0x005123A0; the others have the same bytes with and without it.
- **Six homes become strong** (TO_STRONG.tsv): 0x0099AED0, 0x0099B3C0, 0x0099B510, 0x0099B560, 0x0099B7D0 and 0x0099B8D0. FableWin.pdb has their lines in lib_wide_string.cpp. Every row that wrote a pick-any copy of them is in the kit.
- **UnassignString 0x0099B4D0 stays pick-any** although its lines (556 to 578) are in the .cpp too: the body stands in fable_string.h, and rows outside the kit expand it from there.'''
ITEMS=['''**The file** is that of the constructor 0x0099AED0; the other 17 rows include it. In the order of the lines: the constructor, the destructor 0x0099B510, the constructor from a text 0x0099B6B0, the copy constructor 0x0099B720, Replace 0x0099C1E0, three operators = (0x0099B7D0, 0x0099B800, 0x0099B860), three operators += (0x0099B8D0, 0x0099B940, 0x0099B9A0), SetString, MakeOwnCopyOfData 0x0099B560, AllocStringData 0x0099B3C0 and four operators + (0x0099BE70, 0x0099BF30, 0x0099BFF0, 0x0099C120).''',
'''**The local classes are gone**: 0x0099B860, 0x0099BE70, 0x0099BF30 and 0x0099BFF0 had a CWideString of their own, the last three with a string and an iterator tag as well. AllocStringData is protected in both PDBs; the three rows had it public (`QAE`), and the one binding line with that spelling takes the right one.''',
'''**Four helper functions leave the rows** 0x0099AED0, 0x0099B510, 0x0099B7D0 and 0x0099B8D0, which only made the compiler write the function from the header. The same goes for the instances in 0x0099B3C0, 0x0099B4D0 and 0x0099B560.''']
TESTS='All 18 rows get a new test that links the object of the row. Of the old tests three did, 0x0099B6B0, 0x0099B720 and 0x0099C1E0; the other 15 ran a model of the function. The 4096 drawn cases of the old test of Replace, with the string itself as What or With, are carried over. The tests note every block and every letter buffer; at the end each block has as many owners as strings point to it, and one without an owner was deleted once together with its letters. 55 controls were run, each with one error in the function, and the tests failed on every one of them.'
COMMENTS='The head comments of all 18 rows are written anew.'
OPEN='''- Seventeen more functions of lib_wide_string.cpp keep files of their own, among them SetAsSubString 0x0099B770, Sprintf 0x0099BA70 and SetLength 0x0099BC50.
'''
