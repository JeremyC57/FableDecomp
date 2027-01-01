# C_FRONTEND_1: six functions of the old main menu stand in one file again

Six rows, one header, no new name. 0x004963A0 is the unit; 0x004944C0, 0x00494520, 0x00494680, 0x00494770 and 0x00495FE0 become thin rows of it.

**What was wrong at the head.** The object of `CFrontendGameComponent::Input` 0x004963A0 held strong bodies of ClearString, SetMode and the three GetMaxVisible functions, which have rows of their own. Linked together they clash (7b at the head: 6 lines LNK2005/LNK1169, with the kit 0). The unit had a class of its own instead of the shared header, and called GetSaveNames 0x00495830 and GetProfileNames 0x004959E0 by the private spelling (`CIX`); both PDBs have them public (`SIX`).

**Why one file.** FableWin.pdb has all six in frontend_game_component.cpp: Input lines 225 to 657, GetMaxVisibleProfileNumber 684, GetMaxVisibleWorldNumber 750, GetMaxVisibleSaveNumber 785, SetMode 998, ClearString 1220. In Fable.exe they stand between 0x004944C0 and 0x00496CF0, among other functions of that class. Input depends on their bodies, not only on their declarations; the unit says where (comment "Shape").

**A correction of mine.** The landed comment said that the bodies have to stand before Input, and I had planned the unit in the order of the addresses. That is not needed: with Input first and the five behind it, Input, SetMode and ClearString are equal to Fable.exe as well, and the functions stand in the object in the same order. The unit now has the order of the lines in FableWin.pdb, and the comment says that the bodies have to be in the file.

## Changes

- engine/CFrontendGameComponent.h: switch `FABLE_RETAIL_CFRONTENDGAMECOMPONENT_INPUT`, off by default, ten private declarations, as approved.
- 0x004963A0: the class from the shared header, event types by name, the functions in the order of FableWin.pdb, the two public spellings.
- five thin rows, each with a short comment head of its own.
- Six new tests on the unit's object. Before, one test used the row's object (0x004944C0). They share tests/00/49/CFrontendGameComponentInputFixture.h, which account A committed as 4ef049f77e.
- TABLE_CHANGES.tsv: one line, ClearString as the self name of 0x004944C0. It had none, so nothing compared it.
- LABELS, MANIFEST_RELABEL, ORACLE_EDITS: the three STLport labels 0x00978A00, 0x009789B0 and 0x0097ADA0, as approved. 0x00978A00 carried the name of the float heap. No source of these rows changes.

## Results

- builder, at f2092f2092: 6 rows proven, 3 renames, 5 thin rows, 1 table line, 0 lines left
- header proof: 22 rows read the changed header; 6 have a different text, the six of the kit
- strict leaf and headers: 7 of 7 PASS (0x004944C0 is listed twice in logs/strict_leaf.log)
- shared-header warnings: none left in the six rows. HDR_AS_HEAD.txt is therefore empty.
- tests: 6 of 6 PASS
- 3d: orphan_check rc 0
- 6: 127 references, 0 bad; 6b: 0 clashes
- 7b: gained 0 with the unit as one object (logs/ownlink_unit.log). The second run, which links each thin row as an object of its own, prints "gained 1" for Input and the note that it does so.
- tracker: 0 moves, 0 expected
- package gate PASS, pre-check PASS

Wrong variants: 365, each with one mistake in the unit, run against the row's own staged test (logs/variants.txt, how to run: logs/control/RUN.txt). 362 are rejected. The three others replace `highlight > max` by `highlight >= max`; at equality the function then writes the value that is already there, so they are not mistakes. An earlier run showed a gap in my test: it started every screen with CreateGame off, so a missing `CreateGame = false` was not seen. It now starts half of them with it on.

Hand-written files: the header lines, the six rows, the six tests, LABELS.tsv (3 lines), MANIFEST_RELABEL.tsv (3), ORACLE_EDITS.tsv (3), HDR_AS_HEAD.txt (emptied).

## For the reviewer

- Question: the pass line of 0x004944C0 still says `ClearTextInput`, the former stand-in name, because its catalog entry asks for that line. One line in CATALOG_EDITS.tsv and one in the test would cure it. I have not done it without your yes.
- ClearString is called by no function of Fable.exe.

## Not checked

- No full link and no run of the game.
- The other functions of frontend_game_component.cpp keep their own files.

## Landing

- Queue subject: `land: Input of the old main menu and the five functions it needs are one file, as in Fable.exe`
- Body: `The object of CFrontendGameComponent::Input 0x004963A0 held second strong bodies of ClearString, SetMode and the three GetMaxVisible functions. The six are one unit now, on the shared header, with the public names of GetSaveNames and GetProfileNames from both PDBs. All six have tests that run the unit's object. Three STLport labels are corrected as well.`
