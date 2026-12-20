# LF7_COMPARE_3: Nine quest, faction and lip-sync string comparisons call the PDB-named CBasicString<char>::Compare through fable_string.h instead of the made-up Compare_00411570 (Compare families B and E, definers reduced)

LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF7_COMPARE_3.tsv`, `logs/edits.patch`). Built at 22cfb494ee. Gated at 22cfb494ee: `KIT_LF7_COMPARE_3_GATES_PASS` (`logs/land_check.log`).

**Rows (1).** 0x004B2FE0,004B3060,004B3260,004B33E0,004B35E0,004B91F0,004B0F10,006B9460,00702B10,00A26530 (self unchanged): its call to 0x00411570 binds `?Compare@?$CBasicString@D@@KIJPBD0@Z` (was `?Compare_00411570@@YIJPBD0@Z`).

**Headers.** None changed. Each row includes the shared fable_string.h (FABLE_RETAIL_CCHARSTRING) in place of its local CCharStringData / CCharString model; the nine definers also set the existing body opt-in FABLE_RETAIL_CBASICSTRING_COMPARE_BODY (the 0x00D21B40 / LF7_COMPARE_1 form). No new opt-in.

**Homes:** 0x00411570 CBasicString<char>::Compare (`?Compare@?$CBasicString@D@@KIJPBD0@Z`), form rule 3 (b) (the body in the guarded header opt-in FABLE_RETAIL_CBASICSTRING_COMPARE_BODY; the home row unchanged). Copies retired: 9 strong same-TU stand-ins `?Compare_00411570@@YIJPBD0@Z` (0x004B2FE0, 0x004B3060, 0x004B3260, 0x004B33E0, 0x004B35E0, 0x004B91F0, 0x006B9460, 0x00702B10, 0x00A26530; 40 bytes each). Each row's new pick-any copy of the home spelling is comdat_cmp IDENTICAL to the home object's.
**Rows.** Definers: CQuestManager::OnQuestStartScreenDisplayed 0x004B2FE0, InitializeDaySection 0x004B3060, UninitializeDaySection 0x004B3260, InitializeNightSection 0x004B33E0, UninitializeNightSection 0x004B35E0, std::find_if 0x004B91F0, CFaction::IsAlliedWithFaction 0x006B9460, CTCDayOrNightOnlySupport slot 6 0x00702B10, CMeshDataBank::FindLipSyncAnimation 0x00A26530. Declarer: CQuestManager::PrepareQuestsWhenFinalQuestIsActivated 0x004B0F10 (declared the stand-in; it now binds the home through the header declaration). Each grades RELOCATION_MATCH on the header's nested CCharString::operator== (no flat form needed); pk_all gains no NEQ copy.
**Tests.** The rows' behaviour tests are standalone models (their own local Compare_00411570); unchanged.
**Ownership.** link_first ownership; LF7 (successor of LF5, merged LF1 / LF3 collision queue).

**Link items cleared (1).** renamed / definers reduced: ?Compare_00411570@@YIJPBD0@Z loses 9 strong definers (31 -> 22 with LF7_COMPARE_1 / _2) and 1 declarer; 0 link items cleared (the stand-in stays).

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (0).** .

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: Nine quest, faction and lip-sync string comparisons call the PDB-named CBasicString<char>::Compare through fable_string.h instead of the made-up Compare_00411570 (Compare families B and E, definers reduced), 1 rows, 0 tracker moves (LF3 kit LF7_COMPARE_3)`
- Body: `Nine string comparisons in CQuestManager, std::find_if, CFaction, CTCDayOrNightOnlySupport and CMeshDataBank move onto fable_string.h and call CBasicString<char>::Compare (0x00411570) by its PDB name; the made-up Compare_00411570 loses nine strong definers and a declarer. Built at 22cfb494ee: 0 tracker moves expected (EXPECTED_MOVES.tsv).`
