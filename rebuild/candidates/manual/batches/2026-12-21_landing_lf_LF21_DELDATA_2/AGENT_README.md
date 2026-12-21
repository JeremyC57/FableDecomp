# LF21_DELDATA_2: CCombatManager::FillCombatSequenceList stores CCountedPointer<CCombatSequenceBase>::DeleteData by its FableWin name instead of the made-up DestroyCombatSequence (follow-up to LF21_DELDATA_1)

LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF21_DELDATA_2.tsv`, `logs/edits.patch`). Built at 08fddf0b07. Gated at 08fddf0b07: `KIT_LF21_DELDATA_2_GATES_PASS` (`logs/land_check.log`).

**Rows (1).** 0x006EC4F0 (self unchanged): its call to 0x006EE3D0 binds `?DeleteData@?$CCountedPointer@VCCombatSequenceBase@@@@SIXPAX@Z` (was `?DestroyCombatSequence@@YIXPAX@Z`).

**Headers.** none. The row includes engine/CCountedPointer.h and declares the DeleteData specialization, so it references the home 0x006EE3D0 without emitting a copy.

**Edit.** The row-local `void __fastcall DestroyCombatSequence(void*)` declaration is replaced by engine/CCountedPointer.h plus `template<> void FABLE_FASTCALL CCountedPointer<CCombatSequenceBase>::DeleteData(void*);` (declaration only, so the unit's local CCombatSequenceBase model, which has no virtual destructor, emits no differing DeleteData copy). VC7.1 reports C4506 (no definition for the inline member) for that declaration; main accepted it (2026-12-21): it changes no bytes, and the declaration-only specialization is the landed R4b precedent (0x00D67890). The object only references the home. Leaf unchanged (RELOCATION_MATCH), NEQ list unchanged; the only object change is the relocation name.
**Left.** The row keeps its pre-existing local CCombatSequenceBase / count-block models (a full port onto engine/CCombatSequenceBase.h + CCountedPointer is a separate follow-up).
**Tests unchanged.** The behaviour test carries a self-contained copy of the HEAD text.
**Home changes:** none. **Header changes:** none.

**Link items cleared (1).** unresolved binding resolved: 0x006EC4F0 -> 0x006EE3D0 (?DeleteData@?$CCountedPointer@VCCombatSequenceBase@@@@SIXPAX@Z; the made-up ?DestroyCombatSequence@@YIXPAX@Z keeps no reference).

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (1).** 006ee3d0 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CCombatManager::FillCombatSequenceList stores CCountedPointer<CCombatSequenceBase>::DeleteData by its FableWin name instead of the made-up DestroyCombatSequence (follow-up to LF21_DELDATA_1), 1 rows, 1 tracker moves (LF3 kit LF21_DELDATA_2)`
- Body: `The combat manager's sequence-list builder names the combat-sequence deleter by its real name. Built at 08fddf0b07: 1 tracker moves expected (EXPECTED_MOVES.tsv).`
