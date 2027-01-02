# C_CLEAN_2: the destructor of CSubtitleRenderer comes from the object of ~CPlayerGui

Seven rows and one shared header. 0x00443E20 becomes a thin row of 0x0043A570. Five landed thin rows of 0x0043A570 keep their text and are in the kit because their object changes. No name changes, no address moves.

**What was wrong at the head.** The file of 0x00443E20 had its own CSubtitleRenderer, its own vectors and, to make the compiler write the destructor, a constructor without arguments (200 bytes) that Fable.exe does not have. Fable.exe's constructor is 0x0049166E and takes a CGraphicDataBank. The object also held a deleting destructor with 30 bytes; 0x004942A2 has 28. That was the copy which needed a DIFFCOPY_OK.txt line in C_CLEAN_1. It is gone now.

**Now.** ~CPlayerGui 0x0043A570 ends its member SubtitleRenderer at +0x18 (the call at 0x0043B032), so VC7.1 writes ~CSubtitleRenderer into its object. For that the header has to give the members of CSubtitleRenderer their types. 0x0043A570 stays equal to Fable.exe (2,770 bytes), and its object holds 0x00443E20, also equal (360 bytes).

## Which object: the PDBs differ

FableWin.pdb has ~CSubtitleRenderer in subtitle_renderer.obj, Ego_r.pdb in player_gui.obj. Ego_r.pdb decides, because Fable.exe agrees with it: 0x00443E20 stands between 0x00443CF0 ~CDrawMiniMap, 0x00443D70 ~CDrawQuestInfo and 0x00443F90 vector<CEnginePrimitiveHandle>::resize, and Ego_r.pdb has the two destructors in player_gui.obj as well. The functions of subtitle_renderer.cpp stand from 0x0048DB46 to 0x004942C3. Both PDBs have the deleting destructor in subtitle_renderer.obj; it stands there, 0x004942A2.

## The header

engine/CSubtitleRenderer.h gets the switch `FABLE_RETAIL_CSUBTITLERENDERER_IMPLICIT_DTOR`, off by default, allowed by account A. It gives the base CBaseClassNonCopyable and the types of Ego_r.pdb for the members with a destructor, and declares no destructor. It stops with #error if it is used together with one of the six switches that type the same members.

- Every retyped member has a static assert on its offset: TextGroupTag 0x30, TextInfoQueue 0x34, Text 0x5C, NameText 0x60, five button texts 0x64 to 0x74, six vectors 0x94 to 0xD0. The size of the class, 0x120, was there already.
- CSetTextInfo, the element of the queue: nine asserts, eight offsets and the size 0x1C. The members are those of Ego_r.pdb. In Fable.exe the constructor 0x0048DDF6 writes all eight, the destructor 0x0043E3D0 ends the four strings, and 0x00493C25 steps by 0x1C.

**Header proof.** 562 source and test files reach the header by an include at some depth, up to six files away, CPlayerGui.h among the ways (reach.py). They belong to 509 landed rows. The preprocessed text of all 509 is the same with the header of the head and with the new one: 0 differ (equiv_check.py, run by equiv_all.sh). Counter-check: with a class planted in the header 481 differ; in the other 28 the preprocessor never reaches the include, which stands behind a switch they do not set. So no row can change besides 0x0043A570 and the rows that include it. logs/header_reach.txt has the list. The builder's own search goes three headers deep: 476 rows, the seven rows of the kit differ, all seven proven.

## Functions in the object of 0x0043A570

113 at the head, 145 now. None of the 113 changed and none is gone. Of the 32 new ones five have a landed home, and all five are equal to it: 0x00443E20, 0x0040F2C0, 0x0040EC50, 0x00412130, 0x00442870. The other 27 have no row (STLport helpers of the vectors and the element destructors). 19 functions of the object in all have a landed home; all are equal (logs/object.txt).

**Strong to pick-any, pick-any to strong: none.** home_change.py --report: 7 rows measured, 7 unchanged, 0 changed (logs/home_change.txt). 0x00443E20 was pick-any at the head already. So there is neither a HOME_CHANGE.tsv nor a TO_STRONG.tsv.

## Results

- builder at 76bd208090: 7 rows proven, 0 renames, 0 table lines, 0 predicted moves, 0 lines left
- strict leaf and headers: 7 of 7 PASS, all rows graded with strict headers
- tests: 7 of 7 PASS; all seven run the object, and none links without it (logs/selflink.txt)
- 3d: orphan_check rc 0
- 6: 92 references, 0 bad; 6b: 0 clashes, 0 HEAD debt
- 7b: rc 0, 0 double definitions with 0x0043A570 linked once. The second run links all seven rows as objects of their own; then the one file is there seven times and the link prints 7 lines (head: 6, without 0x00443E20), gained 0
- package gate PASS, pre-check PASS
- shared-header warnings: none left. HDR_AS_HEAD.txt is therefore empty.

**The tests.** All seven are new and run the object. The old ones of 0x0043A570, 0x00443E20 and 0x004405D0 ran a model of their own, those of 0x00444F20 and 0x00440CB0 only printed the pass line; the two others ran the object already and did not know the new outside names. Each test writes down which call has to come with which address, in the order of Fable.exe, and compares the object afterwards.

Wrong variants: 506 changes in the machine code, 503 rejected (logs/variants.txt). For 0x0043A570 every second place was changed (382), for the other six every place (124). The three that are not noticed lie in 0x0043A65C..0x0043A663, a second release of a pointer that the code has just set to zero; that code never runs in Fable.exe either.

Hand-written: the header, the texts of 0x0043A570 and 0x00443E20, MODEL.tsv. The seven tests come from logs/control/mkt.py.

## For the reviewer

- 0x0043A570 uses two existing switches more: `FABLE_RETAIL_STLP_QUEUE`, and `FABLE_RETAIL_STLP_DEQUE_DTOR_DECL_ONLY`, because Fable.exe calls ~deque<CSetTextInfo> 0x004427D0 there (0x00443F71).
- `FABLE_RETAIL_CSUBTITLERENDERER_DTOR` stays in the header; six landed rows still use it: 0x0043B570, 0x00437CE0, 0x00644263, 0x0064427C, 0x00644295, 0x01228B70. I did not touch them.

## Not checked

- No full link and no run of the game.

## Landing

- Queue subject: `land: the subtitle renderer's destructor comes from the file that ends the player's screen display`
- Body: `The destructor of CSubtitleRenderer 0x00443E20 had a file with its own copy of the class and a constructor that Fable.exe does not have. The compiler writes it now in the object of ~CPlayerGui 0x0043A570, which holds the member, as in Ego_r.pdb. CSubtitleRenderer.h gets the real member types behind a switch. All seven rows of the object have tests that run it.`
