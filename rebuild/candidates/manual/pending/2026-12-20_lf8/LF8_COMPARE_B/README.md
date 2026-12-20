# LF8_COMPARE_B: Six CQuestManager quest-name lookups call the PDB-named CBasicString<char>::Compare through fable_string.h instead of the made-up Compare_00411570 (Compare family B, definers reduced)

LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF8_COMPARE_B.tsv`, `logs/edits.patch`). Built at 6ccde3c04c. Gated at 6ccde3c04c: `KIT_LF8_COMPARE_B_GATES_PASS` (`logs/land_check.log`).

**Rows (1).** 0x004AFFA0,004B0030,004AF670,004AF740,004B2490,004B3900 (self unchanged): its call to 0x00411570 binds `?Compare@?$CBasicString@D@@KIJPBD0@Z` (was `?Compare_00411570@@YIJPBD0@Z`).

**Headers.** None changed. Each row includes the shared fable_string.h (FABLE_RETAIL_CCHARSTRING, plus FABLE_RETAIL_CCHARSTRING_NULLSTRING for 0x004AF670) in place of its local CCharStringData / CCharString model and string helper, and sets the existing body opt-in FABLE_RETAIL_CBASICSTRING_COMPARE_BODY (the 0x00D21B40 / LF7_COMPARE_1 form). No new opt-in.

**Homes:** 0x00411570 CBasicString<char>::Compare (`?Compare@?$CBasicString@D@@KIJPBD0@Z`), form rule 3 (b) (the body in the guarded header opt-in FABLE_RETAIL_CBASICSTRING_COMPARE_BODY; the home row unchanged). Copies retired: 2 strong same-TU stand-ins `?Compare_00411570@@YIJPBD0@Z` (0x004AFFA0, 0x004B0030; 40 bytes each). Each row's new pick-any copy of the home spelling is comdat_cmp IDENTICAL to the home object's.
**Rows.** Definers: CQuestManager::RemoveBoastsForScript 0x004AFFA0, RemoveAcceptedBoastsForScript 0x004B0030. Declarers: GetAvailableQuestCardDefNameFromScriptName 0x004AF670, GetIndexFromRegisteredQuest 0x004AF740, SetQuestAsPersistent 0x004B2490, AddQuestRegion 0x004B3900 (they declared the stand-in; each now carries a pick-any copy of the home, IDENTICAL to it). Hand ports: each row's comparison is the plain `a == b` on CCharString (the header's nested CCharString::operator== -> CBasicString<char>::operator==). The local helpers that loaded the key's data block once by hand are gone: with Compare's body visible VC7.1 knows the call writes no memory and keeps the block in a register across the calls, as retail does. Each grades RELOCATION_MATCH, leafeq PASS against HEAD with the Compare map; pk_all gains no NEQ copy.
**Tests.** The rows' behaviour tests are standalone models (their own local Compare_00411570); unchanged.
**Ownership.** link_first ownership; LF8 (successor of LF7 / LF5, merged LF1 / LF3 collision queue).

**Link items cleared (1).** renamed / definers reduced: ?Compare_00411570@@YIJPBD0@Z loses 2 strong definers (22 -> 20 after LF7_COMPARE_3) and 4 declarers; 0 link items cleared (the stand-in stays). Family B is complete with this kit.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (0).** .

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: Six CQuestManager quest-name lookups call the PDB-named CBasicString<char>::Compare through fable_string.h instead of the made-up Compare_00411570 (Compare family B, definers reduced), 1 rows, 0 tracker moves (LF3 kit LF8_COMPARE_B)`
- Body: `Six CQuestManager lookups (quest cards, registered quests, boasts, active quests) move onto fable_string.h and call CBasicString<char>::Compare (0x00411570) by its PDB name; the made-up Compare_00411570 loses two strong definers and four declarers. Built at 6ccde3c04c: 0 tracker moves expected (EXPECTED_MOVES.tsv).`
