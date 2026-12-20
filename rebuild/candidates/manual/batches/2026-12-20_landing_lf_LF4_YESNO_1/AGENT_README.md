# LF4_YESNO_1: CPlayer::UninitModeYesNoQuestion takes its PDB spelling, which the CPlayer mode table binds

LF4 link-first hand kit (group 2, wrong bindings). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF4_YESNO_1.tsv`, `logs/edits.patch`). Built at 1621355589. Gated at 1621355589: `KIT_LF4_YESNO_1_GATES_PASS` (`logs/land_check.log`).

**Rows (1).** 0x00633670 `?UninitModeYesNoQuestion@CPlayer@@AAEXW4EPlayerMode@@PAVCProcessedInput@@@Z` (was `?UninitModeClickPastText@CPlayer_Methods@@QAEXJPAVCProcessedInput@@@Z`).

**Headers.** None changed. The row uses the engine/CPlayer.h retail branch (scoped_ptr members InputProcessYesNoQuestion +0x144, InputProcessRightStickLookAround +0x170), as the landed sibling CPlayer::UninitModeBerserk 0x006339B0.

**Caller.** The landed CPlayer mode-table initialiser 0x0121AF20 (store at 0x0121B169) binds 0x00633670 under `?UninitModeYesNoQuestion@CPlayer@@AAEXW4EPlayerMode@@PAVCProcessedInput@@@Z`, which no object defined (an unresolved external at the link). LF1 report: 0x006334F0 is the real UninitModeClickPastText.
**Test.** The HEAD test is respelled to the member.
**Gate numbers.** Step 5 pk_all NEQ 0 gained (EQ 0, NOADDR 2); step 6b 1 row object, 0 clashes, 0 HEAD debt, the new self defined by no landed object outside the kit; step 7d LEAFEQ PASS on 0x00633670 (29 bytes, 2 relocations); step 7b owner link 0 LNK2005 gained; step 8 moves 1 expected 1.

**Oracle names (1).** ORACLE_EDITS.tsv sets the auto-re-candidates name of 0x00633670 (`CPlayer::UninitModeClickPastText` -> `CPlayer::UninitModeYesNoQuestion`).

**Link items cleared (1).** 0x00633670 now defines the spelling the mode table 0x0121AF20 binds (an unresolved external before).

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (1).** 00633670 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CPlayer::UninitModeYesNoQuestion takes its PDB spelling, which the CPlayer mode table binds, 1 rows, 1 tracker moves (LF4 kit LF4_YESNO_1)`
- Body: `Link-first: 0x00633670 carried a made-up name on a method-carrier view while the landed CPlayer mode table 0x0121AF20 binds the Ego_r/FableWin private member spelling, which no object defined. The row now defines that member on engine/CPlayer.h with the same bytes. Built at 1621355589: 1 moves expected (split_fixable -> agree_pdb).`
