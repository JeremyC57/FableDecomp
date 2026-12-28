# C_MOVIE_5: three script functions stand on the real movie, handle and thing classes; their class tables come right

Account C kit, made on C's second machine. 3 rows, 3 new tests, no shared header, no switch, no flag. No own function changes a byte. Built with VC7.1 RTM (cl 13.10.3077) at 08b4dba430, gated at 6f159664fb.

**Copies that differ from their home** (uc_count.py): used: 2 total / 0 new (HEAD: 6); unused: 0 new (HEAD: 2, both gone).
**The two that stay, as at HEAD:** the deleting destructor of `NScript::CIsThingAlive` in 0x00EDF3A0 and 0x00EDFA00, 30 bytes, home 0x00CDF160 with 45. The class table of the predicate in the object refers to it. The home has `~CIsThingAlive` expanded; the rows call it (0x00E241B0), as Fable.exe does. Tried: the destructor's body in sight and `inline_depth(0)` round the end of the block. The own functions stay equal, but the copy keeps its 30 bytes and a second copy, `~CIsThingAlive` with 73 bytes instead of 84, comes new. The landed 0x00EF6D50, 0x00EF5C40 and 0x00E247A0 have the same 30 bytes.

**The owner's three tests**

- **Matches retail:** the three own functions equal Fable.exe, and so do the functions of the movie class that each object writes: `~CScriptGameResourceObjectMovieBase` 0x006E7B80 (66 bytes), its deleting destructor 0x006E7BD0 (87) and the release 0x006E7AB0 (53).
- **Behaves as retail:** the steps are HEAD's own; new tests run each function from its object through every exit.
- **Clean portable C++:** the real classes of the shared headers. Every pragma stands in `#ifdef _MSC_VER`; without them the steps are the same, only which calls are expanded changes.

**On top: what needs reading**

- **The fault.** The rows had local classes for the movie object, the scripted handle, the thing and the game interface. In 0x00EFC500 two class tables had stand-in names; in the two others the movie's deleting destructor had 46 bytes instead of 87, so slot 0 of its class table was wrong. Now all tables in the three objects are right (vtgate2). VT_GONE.tsv has the two stand-in tables and `??_7CPredicateBase@NScript@@6B@`, which the two Thunder rows do not write any more; the landed 0x00DA4E30 writes it.
- **Scaffolding, not retail: the movie object is ended by hand,** as in C_MOVIE_3. It is constructed in place, and each exit ends it through one of two small forced helpers, `EndMovie` and `EndMovieExpanded` (with `ReleaseMovie`). The original surely had a plain local variable. Reason: Fable.exe has both forms in one function, a call of the complete destructor at one exit and the destructor expanded at the others (table). Other forms were tried on 0x00DEB000 of C_MOVIE_3 only.
- **0x00EFC500: the thing and the handle are plain local variables now;** HEAD ended them by hand on stand-in classes. Fable.exe has their destructors expanded at the return in the first loop and calls them at the other returns; `#pragma inline_depth(0)` stands round those two returns.
- **0x00EDF3A0 and 0x00EDFA00** use the switches of their landed sibling 0x00EE3140, `CTH_Whisper::Main`: the predicate is constructed in place and calls the copy of the thing 0x004ABE90, while the copies that two calls take by value are expanded. HEAD wrote that difference with a constructor of its own.
- **The class of 0x00EFC500 is declared in the file,** on `CLevelScriptBase<CQ_SunnyvaleMasterData>` (engine/CLevelScriptBase.h), as in its landed sibling 0x00EFC4F0. No shared header has it. Evidence for the base: in FableWin.exe the class's constructor 0x03AFDC50 calls 0x017B436E, which jumps to 0x03B09FF0, `??0?$CLevelScriptBase@VCQ_SunnyvaleMasterData@NScript@@@@`. The landed 0x00EFC4C0 derives the class from `CLevelScriptBase<CDanyalTestScriptsData>` (constructor 0x03B2F8D0 there): that base is wrong at HEAD. It enters no name of that function, and it stays for a later kit.

| Row | Function (NScript) | Its bytes, equal | Fable.exe calls ~MovieBase 0x006E7B80 at | expands it, with the release 0x006E7AB0 called at |
|---|---|---|---|---|
| 0x00EDF3A0 | `CV_TravellingHeroesScript::CTH_ThunderBoy::Main` | 1387 | 0x00EDF8C7 | 0x00EDF756, 0x00EDF890 |
| 0x00EDFA00 | `CV_TravellingHeroesScript::CTH_ThunderGirl::Main` | 1387 | 0x00EDFF27 | 0x00EDFDB6, 0x00EDFEF0 |
| 0x00EFC500 | `CPersonalScript_AardvarkScript::Main` | 721 | 0x00EFC74B | 0x00EFC761, 0x00EFC798 |

## Evidence

- **Logic against HEAD's text:** the bodies of the two Thunder rows were converted by a script that changes names only, and puts one ending of the movie behind each of HEAD's three "pause off" (HEAD had a local variable there, ended by the compiler). 0x00EFC500 was written by hand after HEAD's steps; its three "pause off" and three endings are HEAD's.
- **Before the build, on trial objects:** strong-definition check 0 clashes; clash check 0 pairs, so no pair of HEAD was let through; call targets 39 functions compared, 0 new differences; home selections 0 changed; local class models 0 new. Rows outside the kit that include a source of it: 0. Descriptive lines in the kit: 0. Unwind rows of renamed parents: 0, all in the kit.
- **For every copy that is replaced** (owner's rule): `~CScriptGameResourceObjectMovieBase` has one home, 0x006E7B80, and one name in the three PDBs, without overloads; the release is the destructor of `CCountedPointer<CScriptGameResourceObjectMovieBase>`, one home, 0x006E7AB0 (name in FableWin.pdb and Ego_d.pdb). The calls are in the table above.
- **Marks that steer expansion:** `inline_depth(0)` in two of the three helpers of each file and round two returns of 0x00EFC500; the three helpers are forced; the `Inline-budget` line of each file names them.
- **On the built objects:** access letters of every name in the objects against the PDBs (access_def.py): objects 3 of 3 missing none | names with another letter 0. The used copies are the same as above.
- **Tests.** Each runs the row's own function from the row's object, none links without it. Stand-ins for the game, the things, the handle and the texts; the test tells the same steps by itself and compares. The thread ends at every point where the function asks. The Thunder rows: the wait for control, the talk (alive or not, a line of 0 to 2 frames), both waits for the scene, the way out in and out of sight. 0x00EFC500: control after 0 to 3 frames, alive or not, a line of 0 to 3 frames. Counted on each run: one construction and one ending for each movie and handle, the pause taken back before the ending, every text, thing and counted block given back. Tests outside the kit that take in a source of it: 0 (logs/testinc.log). No stand-in of a test is shadowed by the C library (altstage.py).
- **Control:** 130 errors, one at a time, in the own functions: jumps turned round, members and numbers moved. The tests notice 127. The three others are another number than 1 for `true`, which is only tested for zero.

## Not checked

- Whether an old version of the source had the endings written out; the PDBs do not say.
- The order of functions in a linked image.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

The kit changes none of these 2 copies. They come from classes in the rows that this kit does not touch; what they do differently was not run. 2 of them are used: a class table or a function of the same object refers to them, so they remain open work (last column). Nothing refers to the other 0.

| Copy | Landed function | Rows | Used (open work) in |
|---|---|---|---|
| `??_GCIsThingAlive@NScript@@UAEPAXI@Z` | 0x00CDF160 | 2: 0x00EDF3A0 0x00EDFA00 | 0x00EDF3A0 0x00EDFA00 |

## Landing
- Queue subject: `land: three script functions stand on the real movie class (C_MOVIE_5)`
- Body: `Their objects had class tables of stand-in classes or a wrong function in slot 0. The movie object is ended by hand. No own function changes a byte.`
