TITLE='opinion definitions and the hero\'s opinion deed log write their own class tables, NROWS rows'
SUBJECT='class tables of the opinion definitions and the opinion deed log, and ~vector<EOpinionAttitudeType> by its own name (NROWS rows)'
BODY='COpinionDeedReactionDef (0x012361DC, 25 slots), COpinionSourceDef (0x01233FF4, 25 slots) and CTCHeroOpinionDeedLog (0x0125EA44, 28 slots) come out of the shared headers now and equal Fable.exe slot by slot. The vector destructor 0x00472033 and the deleting destructor 0x0047200D get their real names.'
PROBLEM='Two constructors and a copy constructor of the definitions and the destructor of the deed log stood on private copies of their classes with a few empty virtual functions, so the class tables they write had one to three slots. The destructor of the member `Attitudes` had the placeholder `_ForwardCall_00472033`, and the deleting destructor 0x0047200D was a hand-written function with a made-up name. 0x006C9C30 had its right name, but got it from a local class with an empty constructor that Fable.exe does not have.'
WHAT={'FABLE_RETAIL_COPINIONSOURCEDEF_IMPLICIT_CTOR':'takes the declaration of the default constructor away','FABLE_RETAIL_COPINIONDEEDREACTIONDEF_IMPLICIT_CTOR':'takes the declarations of the default constructor and the copy constructor away'}
ITEMS=['''**Three implicit constructors.** Ego_r.pdb and FableWin.pdb both mark 0x00456FFE, 0x00479574 (default constructors) and 0x00471F60 (copy constructor) as compiler-generated, in the class records. The classes declare none in these files, and each row equals Fable.exe that way. The homes change from strong to pick-any; all three stand on the MAY list.''',
'''**0x00472033 is `~vector<EOpinionAttitudeType>`.** Its only caller is the deleting destructor 0x0047200D, slot 0 of 0x012361DC, for the member COpinionDeedReactionDef::Attitudes. FableWin.pdb and Ego_d.pdb have the name. Fable.exe has the function as a 5-byte jump to the base destructor 0x00472038. The line of rebuild/oracles/descriptive_names.tsv for the placeholder is deleted.''',
'''**The deed log.** 0x006C5D70 uses the shared headers with the switches of its constructor 0x006C5A80. The tree\'s `_M_erase` stays a call there, as in Fable.exe (0x006C4F80). 0x0047200D and 0x006C9C30 are thin rows of 0x00479574 and 0x006C5D70. The one stand-in that step 4c counts is there: 0x006C5D70 calls the compiler's own `??_I` (vector destructor iterator, 0x00401400), whose landed row carries the name `VectorDestructorIterator`, as at HEAD.''',
'''**Thirteen unused copies of 0x00472033 stay.** 0x0047955B 0x0067C370 0x0067C4D0 0x0067C520 0x0067C6D0 0x0067C720 0x0067C7E0 0x0067C8B0 0x0067C9F0 0x0067CA70 0x0067CB20 0x0067D610 0x0067D6B0 hold a pick-any copy with 14 bytes: the base destructor is expanded where Fable.exe jumps to it. The owner\'s rule "Allow unused copies" (2026-12-23) covers them:

- (a) Nothing in these objects refers to the copy except its own debug record: read from the objects step 6b compiled with the kit, all relocations (class tables included) and weak aliases (logs/unused_copies.refs.txt).
- (b) The copies stand at HEAD under this name and the kit leaves them as they are. 0x0047955B includes a header of the kit; no other row of the thirteen includes one. The whole objects of all thirteen are the same before and after, apart from the path hash of an unnamed namespace (logs/whole_objects.txt).
- (c) Copy and home do the same, run on the same built objects: 60 runs each, every block run in both, both deliberate mistakes found, for each of the thirteen (logs/control/unused_copies.emu_valid.txt).
- (d) 0x00472033 stands before all thirteen in link_order.txt (line 3386; the first of them, 0x0047955B, line 3562).
- (e) Cures tried, eight forms. None leaves a row as good as it is now:
  1. An empty inline specialization of the destructor, size option and `inline_depth(0)` around it, on all eleven source rows (0x0067C4D0 and 0x0067D610 are thin rows of 0x0067C520, read in its object). The copy equals the home in all thirteen, but every row pays for it, read from the cured objects:
     - Four rows lose their own function: 0x0047955B, 0x0067C370, 0x0067C520 and 0x0067D610.
     - Nine rows keep it, and get a wrong copy that is USED: 0x0067C4D0, 0x0067C6D0, 0x0067C720, 0x0067C7E0, 0x0067C8B0, 0x0067C9F0, 0x0067CA70, 0x0067CB20 and 0x0067D6B0. Their copy of the deleting destructor `??_GCBlurredAttitudesDef` (0x0067C520) has 70 bytes and equals Fable.exe now; with the cure it has 62 and differs. The class table `??_7CBlurredAttitudesDef` in each of the nine objects refers to the weak `??_E`, whose default is this copy. An unused wrong copy would become a used one, which no rule allows. The copy of `~CBlurredAttitudesDef` (0x0067C370) goes from 49 equal bytes to 41 that differ.
  2. The same with STLport's body and without `inline_depth`, tried on 0x0047955B, 0x0067C370 and 0x0067C6D0: the copy stays 14 bytes.
  3. The size option at the end of the file, all thirteen rows: the copy stays 14 bytes, ten rows lose their own function.
  4. and 5. `inline_depth(0)` at the end, with and without the size option, all thirteen rows: the copy equals the home, twelve rows lose their own function, and 0x0067C6D0 calls a wrong name in place of the vector's copy constructor 0x0046EECF.
  6. An explicit instantiation: no effect.
  7. `~_Vector_base` as a function of its own without `inline`, eleven source rows: the copy stays 14 bytes.
  8. A forced inline specialization: the compiler still writes the copy, 14 bytes.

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
