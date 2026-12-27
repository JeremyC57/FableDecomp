TITLE='opinion definitions and the hero\'s opinion deed log write their own class tables, NROWS rows'
SUBJECT='class tables of the opinion definitions and the opinion deed log, and ~vector<EOpinionAttitudeType> by its own name (NROWS rows)'
BODY='COpinionDeedReactionDef (0x012361DC, 25 slots), COpinionSourceDef (0x01233FF4, 25 slots) and CTCHeroOpinionDeedLog (0x0125EA44, 28 slots) come out of the shared headers now and equal Fable.exe slot by slot. The vector destructor 0x00472033 and two deleting destructors get their real names.'
PROBLEM='Two constructors and a copy constructor of the definitions and the destructor of the deed log stood on private copies of their classes with a few empty virtual functions, so the class tables they write had one to three slots. The destructor of the member `Attitudes` had the placeholder `_ForwardCall_00472033`, and the deleting destructors 0x0047200D and 0x006C9C30 were hand-written functions with made-up names.'
WHAT={'FABLE_RETAIL_COPINIONSOURCEDEF_IMPLICIT_CTOR':'takes the declaration of the default constructor away','FABLE_RETAIL_COPINIONDEEDREACTIONDEF_IMPLICIT_CTOR':'takes the declarations of the default constructor and the copy constructor away'}
ITEMS=['''**Three implicit constructors.** Ego_r.pdb and FableWin.pdb both mark 0x00456FFE, 0x00479574 (default constructors) and 0x00471F60 (copy constructor) as compiler-generated, in the class records. The classes declare none in these files, and each row equals Fable.exe that way. The homes change from strong to pick-any; all three stand on the MAY list.''',
'''**0x00472033 is `~vector<EOpinionAttitudeType>`.** Its only caller is the deleting destructor 0x0047200D, slot 0 of 0x012361DC, for the member COpinionDeedReactionDef::Attitudes. FableWin.pdb and Ego_d.pdb have the name. Fable.exe has the function as a 5-byte jump to the base destructor 0x00472038. The line of rebuild/oracles/descriptive_names.tsv for the placeholder is deleted.''',
'''**The deed log.** 0x006C5D70 uses the shared headers with the switches of its constructor 0x006C5A80. The tree\'s `_M_erase` stays a call there, as in Fable.exe (0x006C4F80). 0x0047200D and 0x006C9C30 are thin rows of 0x00479574 and 0x006C5D70.''',
'''**Thirteen unused copies of 0x00472033 stay.** 0x0047955B 0x0067C370 0x0067C4D0 0x0067C520 0x0067C6D0 0x0067C720 0x0067C7E0 0x0067C8B0 0x0067C9F0 0x0067CA70 0x0067CB20 0x0067D610 0x0067D6B0 hold a pick-any copy with 14 bytes: the base destructor is expanded where Fable.exe jumps to it. The owner\'s rule "Allow unused copies" (2026-12-23) covers them:

- (a) Nothing in these objects refers to the copy except its own debug record: step 6b on the built objects, and the relocations and weak aliases of each object.
- (b) The copies stand at HEAD under this name and the kit leaves them as they are. 0x0047955B includes a header of the kit; its whole object is the same before and after (logs/whole_objects.txt). No other row of the thirteen includes one.
- (c) Copy and home do the same: 60 runs each, every block run in both, both deliberate mistakes found, for each of the thirteen (logs/control/unused_copies.emu_valid.txt).
- (d) 0x00472033 stands before all thirteen in link_order.txt (line 3386; the first of them, 0x0047955B, line 3562).
- (e) Cures tried, eight forms: an empty inline specialization of the destructor with `inline_depth(0)` around it; the same with STLport\'s body; the size option at the end of the file; `inline_depth(0)` at the end, with and without the size option; an explicit instantiation; `~_Vector_base` as a function of its own without `inline`; a forced inline specialization. Only `inline_depth(0)` at the end makes the copy equal in all thirteen, and twelve rows lose their own match with it. The thirteenth, 0x0067C6D0, then calls a wrong name in place of the vector\'s copy constructor 0x0046EECF. The empty specialization costs it two other copies, of 0x0067C370 and 0x0067C520.

- Cures tried for 0x0047955B 0x00472033: see the list above.
- Cures tried for 0x0067C370 0x00472033: see the list above.
- Cures tried for 0x0067C4D0 0x00472033: see the list above.
- Cures tried for 0x0067C520 0x00472033: see the list above.
- Cures tried for 0x0067C6D0 0x00472033: see the list above.
- Cures tried for 0x0067C720 0x00472033: see the list above.
- Cures tried for 0x0067C7E0 0x00472033: see the list above.
- Cures tried for 0x0067C8B0 0x00472033: see the list above.
- Cures tried for 0x0067C9F0 0x00472033: see the list above.
- Cures tried for 0x0067CA70 0x00472033: see the list above.
- Cures tried for 0x0067CB20 0x00472033: see the list above.
- Cures tried for 0x0067D610 0x00472033: see the list above.
- Cures tried for 0x0067D6B0 0x00472033: see the list above.
''']
TESTS='0x0047200D and 0x00472033 have new tests; the old ones worked on models under the made-up names. Every row\'s test was run with the new text and passes.'
COMMENTS='The head comments of the seven rows name the shared headers and the class tables now; what they said about local models went with the models.'
