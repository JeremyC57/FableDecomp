"""readme8.py: the README draft on the head with C_NHEAD_3 and C_NTEXT_10 (accepted draft: readme_accepted.md); every change is one replacement"""
L='SCRATCH/lanes/CD2/'; t=open(L+'readme_accepted.md').read()
E=[('- **pi and -pi have no variables any more.**',"- **pi and -pi have no variables any more in this kit's rows.**"),
('76 changed rows, 12 shared headers','77 changed rows, 12 shared headers'),
('- **C_NTEXT_10 and C_NHEAD_3 have to land first.** C_NHEAD_3 brings','- **C_NTEXT_10 and C_NHEAD_3 have landed; this kit lies on both.** C_NHEAD_3 brought'),
("0x00C47F10, a row of both kits, takes them from there and calls 0x00C628A0 by its name of that kit, `GetLength`. The copy constructor","0x00C47F10, a row of both kits, takes them from there and calls 0x00C628A0 by its landed name `GetLength`. The copy constructor"),
('here its two calls get the names of their homes 0x00C16820 and 0x00C16800. The home of `GetLength` is outside this kit: on a head without C_NHEAD_3 `namepairs.py` shows this one pair (it did not fit at HEAD either). From C_NTEXT_10: Its `libpk/PKCStaticQueue.h`','here its two calls get the names of their homes 0x00C16820 and 0x00C16800. Six landed tests of C_NHEAD_3, those of 0x00C47F10, 0x01211D52, 0x01215910, 0x01215918, 0x01215920 and 0x0121592B, use names or records that this kit takes away; they are respelled, what they run and check stays; that of 0x00C47F10 sends the unknown type 6 in place of 9, which also shows a wrong bound of the jump table. C_NTEXT_10: its `libpk/PKCStaticQueue.h`'),
('- **Twenty-one rows join the kit; the order did not have them.**','- **Twenty-two rows join the kit; the order did not have them.**'),
('0x00C354A0 is the thread\'s destructor and 0x00C25C20 its caller.','0x00C354A0 is the thread\'s destructor, 0x00C25C20 and 0x00C259C0 its callers.'),
('The third caller 0x00C259C0 keeps a stand-in name until C_NMIX_21, as at HEAD.','The third caller 0x00C259C0 is the deleting destructor that the compiler writes for `delete` of a `PKCThreadManager`, `??_GPKCThreadManager@@QAEPAXI@Z`; at HEAD it had a generated stand-in name on a class `T`, and that name\'s descriptive line goes. Nothing in Fable.exe calls it or points to it.'),
('- **Ten functions turn from strong to pick-any.**','- **Eleven functions turn from strong to pick-any.**'),
('  - The eight others that turn are members of class templates: TMPLLIST.','  - Eight others that turn pick-any are members of class templates: TMPLLIST.'),
('- **In one row the text of the class `SOpenArgs`','  - 0x00C259C0 is a deleting destructor of the compiler, always pick-any; it needs no line in `HOME_CHANGE.tsv`.\n- **In one row the text of the class `SOpenArgs`'),
('- **Four functions exist only to make the compiler write a member function:** in 0x00C47EA0, 0x00C48740, 0x00C48770 and 0x00C48D90,','- **Five functions exist only to make the compiler write a member function:** in 0x00C259C0, 0x00C47EA0, 0x00C48740, 0x00C48770 and 0x00C48D90,'),
('- All 170 rows, the 76 changed and the 94 that run along,','- All 175 rows, the 77 changed and the 98 that run along,'),
('All 76 tests are new and link the object of their row; none of them links without it.','76 of the 77 tests are new, that of 0x00C47F10 is the landed one respelled; all link the object of their row and none of them links without it.'),
('so 74 landed rows outside the 76 read another text; nine more','so 74 landed rows outside the 77 read another text; nine more'),
('All 94 stand in `rows.txt` with their sources unchanged, 170 rows in all,','Four more are unwind rows of 0x00C16900, 0x00C354A0, 0x00C48800 and 0x00C48960. All 98 stand in `rows.txt` with their sources unchanged, 175 rows in all,'),
('1,652 landed rows by the list','1,693 landed rows by the list'),
('0x01211D40, 0x01213AC0','0x01211D40, 0x01211D52, 0x01213AC0'),('0x012143F2 (unwind','0x012143F2, 0x012143C0, 0x012157F0, 0x01215850 (unwind'),
('0x00C3A7D0 also stands in C_NTEXT_10; what that kit changes stays there.','0x00C3A7D0 was a row of C_NTEXT_10; its landed text stays.'),
('All names are descriptive. 76 rows and','All names are descriptive. 77 rows and')]
for a,b in E: assert t.count(a)==1,(t.count(a),a); t=t.replace(a,b)
open(L+'readme_nsound2.md','w').write(t); print('replacements',len(E))
