# C_CLEAN_1: eight invented constructors and a shortened RenderUpdate go; the compiler writes their functions in the right object

Ten rows. Nine become thin rows, 0x006B42F0 gets one switch more. No header changes, no name changes, no address moves.

**What was wrong at the head.** Nine functions that VC7.1 makes by itself (six scalar deleting destructors, two implicit destructors, one exit function) stood in files of their own. To get them out of the compiler, each file held a function that Fable.exe does not have:

| row | function | now written in the object of | what goes |
|---|---|---|---|
| 0x00B2F6E0 | deleting destructor of CEngineSurfaceCompositionManager | 0x00B2CB40 | constructor of 9 bytes |
| 0x00412B00 | deleting destructor of CUserProfileManager | 0x0040CEC0 | constructor of 9 bytes |
| 0x009E16E0 | deleting destructor of CRenderManager2D | 0x009D9A30 | constructor of 11 bytes |
| 0x004942A2 | deleting destructor of CSubtitleRenderer | 0x0049166E | constructor of 11 bytes |
| 0x00A555C0 | deleting destructor of C3DAnimation2 | 0x00A4EE10 | constructor of 9 bytes |
| 0x00732690 | deleting destructor of CTCSpotLight | 0x00731D40 | constructor of 11 bytes |
| 0x007DFAF0 | destructor of CTCWallMountEffects | 0x007DF610 | constructor of 50 bytes |
| 0x007E24D0 | destructor of CTCFishingRod | 0x007E2450 | constructor of 32 bytes |
| 0x01229390 | exit function of `interpolated_theme` | 0x006B42F0 | CEnvironment::RenderUpdate of 125 bytes (Fable.exe: 1,543) |

Each of these nine was a strong second body under the name of the real function, which the row in the third column holds.

**0x006B42F0.** Its object held a copy of vector<CThemeChannel>::resize (108 bytes) that differs from 0x006B6D90 (112 bytes). With the existing switch `FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY` the function is only declared and called. RenderUpdate stays equal to Fable.exe; the object has 17 functions instead of 33.

**Strong to pick-any: none.** All nine functions are pick-any at the head already. CTCWallMountEffects and CTCFishingRod declare no destructor; FableWin.pdb lists both destructors in tc_wall_mount_effects.obj and tc_fishing_rod.obj, where their constructors and deleting destructors are too. Ego_r.pdb agrees for CTCWallMountEffects; for CTCFishingRod it has the constructor in tc_fishing_rod.obj but the one copy of the deleting destructor in tc_fish.obj, a file that also uses the class. The PDBs differ there; FableWin.pdb and the order of Fable.exe decide, where the three stand together: 0x007E2450, 0x007E24B0, 0x007E24D0. So there is no HOME_CHANGE.tsv.

## One differing copy outside the kit: 0x00443E20

The object of ~CSubtitleRenderer 0x00443E20 holds the deleting destructor of CSubtitleRenderer with 30 bytes; 0x004942A2 has 28. The file is compiled for speed, 0x004942A2 for size. It is there at the head, the kit does not change it. Account A writes the DIFFCOPY_OK.txt line at the review.

Proof that it does the same (logs/00443e20_004942a2.emu_valid.txt, scripts in logs/control): 60 runs, flags 0, 1, 2, 3, 0x7ffffffe and 0x80000001, ten runs each, 3 of 3 blocks in both. The destructor is called once with the object, delete exactly when bit 0 is set, the object is returned. The 4 mistakes of the tool and 9 further ones are noticed. The code of the destructor itself is not run there; its call is noted with its object.

The cure is a later kit: Ego_r.pdb has this destructor in player_gui.obj, so 0x00443E20 belongs to ~CPlayerGui 0x0043A570, which holds the member.

Other copies: I compiled the 56 landed files whose text builds, destroys, derives from, makes or holds one of the eight classes (logs/measured.txt). Besides the eight owners, four hold copies, all equal to Fable.exe: 0x00B2D1B0, 0x00408990, 0x00A4EEC0, 0x00731DB0. 0x00443E20 is the only different one.

## Results

- builder at 346677a110: 10 rows proven, 0 renames, 0 table lines, 0 predicted moves, 0 lines left
- strict leaf and headers: 10 of 10 PASS, all rows graded with strict headers
- tests: 10 of 10 PASS; all ten run the object of the row or of its owner, and none links without it (logs/selflink.txt)
- 3d: orphan_check rc 0
- 6: 46 references, 0 bad; 6b: 0 clashes
- 7b with the thin rows' owners linked once: rc 0, 0 lines LNK2005/LNK1169 (head: 2, RenderUpdate in 0x006B42F0 and 0x01229390, and the closing error line). The eight constructors do not show there, because the check links only the rows of the kit and the constructors' rows are not in it. The second run links each thin row as an object of its own; it prints 2 lines, as at the head, gained 0.
- package gate PASS, pre-check PASS
- shared-header warnings: none left. HDR_AS_HEAD.txt is therefore empty.

Wrong variants: 188, all rejected (logs/variants.txt). 75 are changes in the machine code of the nine compiler-made functions, which have no text (logs/control/varo.py); 113 are changes in the text of RenderUpdate (varr.py).

Hand-written: the text of the ten rows, the ten tests, HDR_AS_HEAD.txt (emptied). The tests of the nine come from logs/control/mkt.py.

## For the reviewer

- The comment heads of the nine rows are shortened: title, name, address, identity and callees stay. Paragraphs about the text that is gone (layout, shape, flags, naming notes) went with it.
- The 6b check prints 2 lines of older debt, both of the landed file 0x0040CEC0, which the thin row 0x00412B00 now includes: its object also holds CUserProfileManager::GetConfigOptionsDefaultsDef 0x004083E0 as a second strong body and GetDefaultProfileName 0x004065D0 as a pick-any copy. The kit does not touch that file.
- The test of 0x006B42F0 is new. The old one ran a model of its own, not the object.

## Not checked

- No full link and no run of the game.
- Files that reach one of the eight classes only through a header are not in the search for copies.

## Landing

- Queue subject: `land: nine functions the compiler makes come from the real constructor's file, without invented constructors`
- Body: `Six deleting destructors, two implicit destructors and the exit function of interpolated_theme had files of their own, each with an invented short constructor (or a shortened RenderUpdate) under the real function's name. They are thin rows of the real functions now. CEnvironment::RenderUpdate 0x006B42F0 no longer brings a vector::resize that differs from Fable.exe's. All ten rows have tests that run the object.`
