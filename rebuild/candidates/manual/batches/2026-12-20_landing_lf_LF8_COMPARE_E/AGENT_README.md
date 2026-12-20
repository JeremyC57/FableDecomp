# LF8_COMPARE_E: Four narrator, symbol-map and particle-system name lookups call the PDB-named CBasicString<char>::Compare through fable_string.h instead of the made-up Compare_00411570 (Compare family E declarers)

LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF8_COMPARE_E.tsv`, `logs/edits.patch`). Built at d2eb6465b7. Gated at d2eb6465b7: `KIT_LF8_COMPARE_E_GATES_PASS` (`logs/land_check.log`).

**Rows (1).** 0x009C7EF0,009E50C0,00AEE180,00AEE1E0 (self unchanged): its call to 0x00411570 binds `?Compare@?$CBasicString@D@@KIJPBD0@Z` (was `?Compare_00411570@@YIJPBD0@Z`).

**Headers.** None changed. Each row includes the shared fable_string.h (FABLE_RETAIL_CCHARSTRING) in place of its local CCharStringData / CCharString model and string helper, and sets the existing body opt-in FABLE_RETAIL_CBASICSTRING_COMPARE_BODY (the 0x00D21B40 / LF7_COMPARE_1 form). No new opt-in.

**Homes:** 0x00411570 CBasicString<char>::Compare (`?Compare@?$CBasicString@D@@KIJPBD0@Z`), form rule 3 (b) (the body in the guarded header opt-in FABLE_RETAIL_CBASICSTRING_COMPARE_BODY; the home row unchanged). Copies retired: none (all four rows only declared the stand-in). Each row's new pick-any copy of the home spelling is comdat_cmp IDENTICAL to the home object's (the two 0x00AEE1x0 rows compiled with their catalogued /Oa).
**Rows.** Declarers: NGameText::CDataBank::ConvertNarratorNameToIndex 0x009C7EF0, CSymbolMap::FindFirstSymbolWithVal 0x009E50C0, CParticleEmitter::GetPParticleSystemFromName 0x00AEE180 and its const twin 0x00AEE1E0. Hand ports: each comparison is the plain `a == b` on CCharString. 0x009C7EF0's loop becomes the plain index loop (with Compare's body visible VC7.1 rotates it and walks a cursor itself; the HEAD cursor form now CSEs the array base and grades DIFFER). Each grades RELOCATION_MATCH, leafeq PASS against HEAD with the Compare map; pk_all gains no NEQ copy.
**Not in this kit.** Family E's last definer 0x00787F29 CTCMeleeTrap::InitialiseStrikeAnimation stays on the stand-in for now: it also defines a strong same-TU CBasicString<char>::operator== (??8, home 0x004A93C0) and is a size TU, so it needs its own port.
**Tests.** The rows' behaviour tests are standalone models; unchanged.
**Ownership.** link_first ownership; LF8 (successor of LF7 / LF5, merged LF1 / LF3 collision queue).

**Link items cleared (1).** renamed / declarers reduced: ?Compare_00411570@@YIJPBD0@Z loses 4 declarers (each now binds the home); 0 definers removed, 0 link items cleared (the stand-in stays).

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (0).** .

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: Four narrator, symbol-map and particle-system name lookups call the PDB-named CBasicString<char>::Compare through fable_string.h instead of the made-up Compare_00411570 (Compare family E declarers), 1 rows, 0 tracker moves (LF3 kit LF8_COMPARE_E)`
- Body: `Four name lookups in NGameText::CDataBank, CSymbolMap and CParticleEmitter move onto fable_string.h and call CBasicString<char>::Compare (0x00411570) by its PDB name instead of declaring the made-up Compare_00411570. Built at d2eb6465b7: 0 tracker moves expected (EXPECTED_MOVES.tsv).`
