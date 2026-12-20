# LF7_COMPARE_2: Three CGameScriptThing message queries call the PDB-named CBasicString<char>::Compare through fable_string.h instead of the made-up Compare_00411570 (Compare family C, definers reduced 7 -> 5)

LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF7_COMPARE_2.tsv`, `logs/edits.patch`). Built at a9be9bd496. Gated at a9be9bd496: `KIT_LF7_COMPARE_2_GATES_PASS` (`logs/land_check.log`).

**Rows (1).** 0x008D04E0,008D29C0,008D0730 (self unchanged): its call to 0x00411570 binds `?Compare@?$CBasicString@D@@KIJPBD0@Z` (was `?Compare_00411570@@YIJPBD0@Z`).

**Headers.** None changed. Each row includes the shared fable_string.h (FABLE_RETAIL_CCHARSTRING, FABLE_RETAIL_CCHARSTRING_FORCEINLINE_EQ / _FORCEINLINE_TEXT_EQ, existing opt-ins) in place of its local CBasicString / CCharStringData / CCharString model; the two definers also set the existing body opt-in FABLE_RETAIL_CBASICSTRING_COMPARE_BODY (the 0x00D21B40 / LF7_COMPARE_1 form).

**Homes:** 0x00411570 CBasicString<char>::Compare (`?Compare@?$CBasicString@D@@KIJPBD0@Z`), form rule 3 (b) (the body in the guarded header opt-in FABLE_RETAIL_CBASICSTRING_COMPARE_BODY; the home row's explicit instantiation unchanged). Copies retired: 2 strong same-TU stand-ins `?Compare_00411570@@YIJPBD0@Z` (0x008D04E0, 0x008D29C0; 40 bytes each). Each row's new pick-any copy of the home spelling is comdat_cmp IDENTICAL to the home object's.
**Rows.** 0x008D04E0 CGameScriptThing::MsgIsKilledBy and 0x008D29C0 CGameScriptThing::MsgIsHitBySpecialAbilityFrom (definers of the stand-in); 0x008D0730 CGameScriptThing::IsBeingCarriedBy (declared it only; it now declares nothing local and binds the home through the header's declaration). Every leaf is leafeq-equal HEAD v new under the one map line ?Compare_00411570@@YIJPBD0@Z -> ?Compare@?$CBasicString@D@@KIJPBD0@Z (299 / 484 / 233 bytes); pk_all gains no NEQ copy.
**0x008D04E0 source.** The header's PStringData is protected (Ego_r TPI), so the row's hand-split empty-name test (`killer.PStringData == 0 ? strcmp("", "") : Data == ""`) is written `killer == ""`, the header's text operator== expanded in place by the existing opt-in FABLE_RETAIL_CCHARSTRING_FORCEINLINE_TEXT_EQ: the same null / non-null arms, same bytes.
**Not in this kit (family C).** 0x008D19A0, 0x008D1FD0, 0x008D2BB0, 0x008D2D90 and 0x008D2F80 keep the stand-in: on fable_string.h they grade DIFFER (same size, two loads swapped in the loop tail) from the header's nested CCharString::operator== -> CBasicString::operator== layer (coordinator ruling 2026-12-20: type-record check first). The stand-in stays defined by them and the other families; nothing is left unresolved.
**Ownership.** link_first ownership; LF7 (successor of LF5, merged LF1 / LF3 collision queue).

**Link items cleared (1).** renamed / definers reduced: ?Compare_00411570@@YIJPBD0@Z loses 2 of its strong definers (family C 7 -> 5; 34 -> 31 overall with LF7_COMPARE_1) and 1 declarer; 0 link items cleared (the stand-in stays).

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (0).** .

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: Three CGameScriptThing message queries call the PDB-named CBasicString<char>::Compare through fable_string.h instead of the made-up Compare_00411570 (Compare family C, definers reduced 7 -> 5), 1 rows, 0 tracker moves (LF3 kit LF7_COMPARE_2)`
- Body: `Three CGameScriptThing message queries (0x008D04E0, 0x008D29C0, 0x008D0730) move onto fable_string.h and call CBasicString<char>::Compare (0x00411570) by its PDB name; the made-up Compare_00411570 loses two strong definers. Built at a9be9bd496: 0 tracker moves expected (EXPECTED_MOVES.tsv).`
