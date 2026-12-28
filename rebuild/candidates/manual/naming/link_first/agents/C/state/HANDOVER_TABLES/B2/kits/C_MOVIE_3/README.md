# C_MOVIE_3: seven script functions stand on the real movie class; their class table comes right

Account C kit, made on C's second machine. 7 rows, 7 new tests, no shared header, no switch, no flag. No own function changes a byte. Built with VC7.1 RTM (cl 13.10.3077) at 21fc1e10c2, gated at 6c03b2a55f.

**Copies that differ from their home** (uc_count.py): used: 0 total / 0 new; unused: 0 new. At HEAD each of the seven had one unused copy that differs; all seven are gone.

**The owner's three tests**

- **Matches retail:** all seven own functions equal Fable.exe, and so do the three functions of the movie class that each object writes: `~CScriptGameResourceObjectMovieBase` 0x006E7B80 (66 bytes), its deleting destructor 0x006E7BD0 (87) and the release 0x006E7AB0 (53).
- **Behaves as retail:** the steps are HEAD's own; new tests run each function from its object through every exit.
- **Clean portable C++:** the real classes of the shared headers. Every pragma stands in `#ifdef _MSC_VER`; without them the steps are the same, only which calls are expanded changes.

**On top: what needs reading**

- **The fault.** Each row had local classes for the movie object, among them `CScriptGameResourceObjectBaseDtor`, whose class table stood in the place of `??_7CScriptGameResourceObjectBase@@6B@` 0x0126008C (VT_GONE.tsv: seven lines). Now the rows use engine/CScriptGameResourceObjectMovieBase.h and the headers of their scripts, and both class tables in each object are right (vtgate2).
- **Scaffolding, not retail: the movie object is ended by hand.** It is constructed in place (`new (movie_storage) MovieBase`) and each exit ends it through one of two small forced helpers, `EndMovie` and `EndMovieExpanded` (with `ReleaseMovie`). HEAD did the same on its local classes. The original surely had a plain local variable. Reason: Fable.exe has both forms in one function, a call of the complete destructor at some exits and the destructor expanded at others (table). With a plain local variable VC7.1 gives one form or the other: measured for 0x00DEB000 with /d2vol 3 to 14, with /Og- and without it (then without /d2vol). The six others were not measured.
- **The helpers' names are descriptive,** local to each file; no name of theirs is in the class tables or oracles.
- **One row gets its right name in the object: 0x00DEB000.** Its `// Leaf:` line and its caller 0x00DEA3F0 had the name of the three PDBs already; the object still wrote `?DealWithHeroHittingMe@CVictimsBrother@@QAEXXZ`.

| Row | Function | Its bytes, equal | Fable.exe calls ~MovieBase 0x006E7B80 at | expands it, with the release 0x006E7AB0 called at |
|---|---|---|---|---|
| 0x00DEB000 | `CQ_RansomVictimScript::CVictimsBrother::DealWithHeroHittingMe` | 636 | 0x00DEB1F0, 0x00DEB20D | 0x00DEB25E |
| 0x00EB10C0 | `CMurderTwistSheriff::DoBecomingSuspiciousOfHero` | 1274 | 0x00EB1289, 0x00EB12B0 | 0x00EB1399, 0x00EB159C |
| 0x00EB15C0 | `CMurderTwistSheriff::DoGivingRewardToHero` | 1010 | 0x00EB171C, 0x00EB194E, 0x00EB196C | 0x00EB1760, 0x00EB1994 |
| 0x00EB19C0 | `CMurderTwistSheriff::DoSayingWellDoneToHero` | 1274 | 0x00EB1B89, 0x00EB1BB0 | 0x00EB1C99, 0x00EB1E9C |
| 0x00EB23E0 | `CMurderTwistSheriffGuard::DoAskingHeroToSpeakToBoss` | 1298 | 0x00EB25B8, 0x00EB2885, 0x00EB28AB | 0x00EB25E8, 0x00EB262C, 0x00EB28D4 |
| 0x00EB3740 | `CMurderTwistSheriffGuard::DoSayingThankYouToHero` | 1108 | 0x00EB38F9, 0x00EB3B4E | 0x00EB3931, 0x00EB3B76 |
| 0x00EB4F80 | `CMurderTwistAssassin::DoRemindingHeroToKillSheriff` | 1044 | 0x00EB5123, 0x00EB5387 | 0x00EB515B, 0x00EB5358 |

Exits that end the same way share one call in Fable.exe and in our object, so a source has more endings than the table has places.

## Evidence

- **Logic against HEAD's text:** six bodies were converted by a script that changes names only (0x00DEB000 by hand, in the same way): `Game->` to `Game.`, `movie` to `speech_movie`, `DestroyOutOfLine` to `EndMovie`, `DestroyInline` to `EndMovieExpanded`, and the numbers of two enums to their PDB names. No step was added, moved or left out; the endings of each kind were counted against HEAD's, row by row, and are the same. Each path that starts a movie takes the pause back and ends the object once; the tests count it.
- **Before the build, on trial objects:** strong-definition check 0 clashes; clash check 0 pairs, so no pair of HEAD was let through; call targets 57 functions compared, 0 new differences; home selections 0 changed; local class models 0 new. Rows outside the kit that include a source of it: 0. Descriptive lines in the kit: 0. Unwind rows of renamed parents: 0, all in the kit.
- **For every copy that is replaced** (owner's rule): `~CScriptGameResourceObjectMovieBase` has one home, 0x006E7B80, and one name in the three PDBs, without overloads; the release is the destructor of `CCountedPointer<CScriptGameResourceObjectMovieBase>`, one home, 0x006E7AB0 (name in FableWin.pdb and Ego_d.pdb). The calls are in the table above.
- **Marks that steer expansion:** `inline_depth(0)` in two of the three helpers of each file, and the three helpers are forced; the `Inline-budget` line of each file names them. The pragma has to open and close inside the helper: around it, the compiler writes `~CScriptGameResourceObjectMovieBase` in that mode, with 19 bytes instead of 66.
- **On the built objects:** access letters of every name in the objects against the PDBs (access_def.py): objects 7 of 7 missing none | names with another letter 0. The used copies are the same as above.
- **Tests.** Each runs the row's own function from the row's object, none links without it. Stand-ins for the game, the thing, the handle and the texts; the test tells the same steps by itself and compares: spoken to or not, hit in each way, alive or not, a line of 0 to 2 frames (0x00DEB000: 3), and the thread ending at every point where the function asks. Counted on each run: one construction and one ending for each movie, the pause taken back before the ending, every text and every thing handle given back. Tests outside the kit that take in a source of it: 0 (logs/testinc.log). No stand-in of a test is shadowed by the C library (altstage.py).
- **Control:** 625 errors, one at a time, in the own functions: jumps turned round, members and numbers moved. The tests notice 592. The other 33 have no effect: 31 are another number than 1 for `true`, which is only tested for zero; two are the filler `lea ecx,[ecx]` before a loop.

## Not checked

- Whether an old version of the source had the endings written out; the PDBs do not say.
- The order of functions in a linked image.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

None in the rows of this kit.

## Landing
- Queue subject: `land: seven script functions stand on the real movie class (C_MOVIE_3)`
- Body: `Their objects had a class table of a stand-in class in the place of CScriptGameResourceObjectBase's. The movie object is ended by hand, as before. No own function changes a byte.`
