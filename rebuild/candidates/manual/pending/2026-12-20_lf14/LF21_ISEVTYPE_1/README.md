# LF21_ISEVTYPE_1: The slot-1 event-type filter at 0x006C4560 takes its FableWin name NEntityEvents::CIsEventOfType::operator() and gives CThingFilter_AICreatureHasProperty::operator() back to 0x006A75D0 alone

LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF21_ISEVTYPE_1.tsv`, `logs/edits.patch`). Built at a53ceab23e. Gated at a53ceab23e: `KIT_LF21_ISEVTYPE_1_GATES_PASS` (`logs/land_check.log`).

**Rows (1).** 0x006C4560 `??RCIsEventOfType@NEntityEvents@@QBE_NPBVCEventBase@1@@Z` (was `??RCThingFilter_AICreatureHasProperty@@QBE_NABVCThingAICreature@@@Z`).

**Headers.** none. engine/NEntityEvents_EventFilters.h's in-class operator() (FABLE_RETAIL_VILLAGER_INTERACTION_EVENT), emitted through an address-taking helper (scaffolding, GOTCHAS nf88 / nf387).

**Source.** main 2026-12-21: 0x006A75D0 / 0x006C4560 shared the HasProperty PDB spelling with different bodies (slot 48 vs slot 1).
**Side effect.** 0x006A75D0 (binder 0x009823D0) becomes the only definer of the HasProperty spelling: split_fixable -> agree_pdb (MOVES_ADD).
**Test.** The landed self-contained test is renamed to the CIsEventOfType model (same checks, same pass pattern).
**Rows.** MATCH (try at HEAD). **Home changes:** none. **Header changes:** none.

**Link items cleared (1).** group 1 collision: ??RCThingFilter_AICreatureHasProperty@@QBE_NABVCThingAICreature@@@Z loses 0x006C4560 (two definers -> one).

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (0).** .

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: The slot-1 event-type filter at 0x006C4560 takes its FableWin name NEntityEvents::CIsEventOfType::operator() and gives CThingFilter_AICreatureHasProperty::operator() back to 0x006A75D0 alone, 1 rows, 0 tracker moves (LF3 kit LF21_ISEVTYPE_1)`
- Body: `An entity-event type filter takes its real name instead of a creature-property filter name it had picked up from a look-alike function. Built at a53ceab23e: 0 tracker moves expected (EXPECTED_MOVES.tsv).`
