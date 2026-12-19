# LF1_BERSERK_1: CTCBerserk::CanBerserkBlock gets its PDB name

LF1 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF1_BERSERK_1.tsv`, `logs/edits.patch`). Built at 27e5d76f3c. Gated at 27e5d76f3c: `KIT_LF1_BERSERK_1_GATES_PASS` (`logs/land_check.log`).

**Rows (1).** 0x0078BEF0 `?CanBerserkBlock@CTCBerserk@@QBE_NXZ` (was `?CanBeHitByMeleeStrike@CTCShotDefinitionBase@@QAEEXZ`).

**Headers.** Guarded add-only opt-in `FABLE_RETAIL_CTCBERSERK_CANBERSERKBLOCK` in rebuild/include/engine/CTCBerserk.h: `bool CanBerserkBlock() const;` (non-virtual: sizeof unchanged).


**Oracle names (1).** ORACLE_EDITS.tsv sets the auto-re-candidates name of 0x0078BEF0 (`CTCShotDefinitionBase::CanBeHitByMeleeStrike` -> `CTCBerserk::CanBerserkBlock`).

**Link items cleared (1).** each row stops defining the shared stand-in spelling (a group-1 collision) and defines its own PDB spelling.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (1).** 0078bef0 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CTCBerserk::CanBerserkBlock gets its PDB name, 1 rows, 1 tracker moves (LF1 kit LF1_BERSERK_1)`
- Body: `Link-first group 1: 0x0078BEF0 defined the shared stand-in CTCShotDefinitionBase::CanBeHitByMeleeStrike; it now defines the Ego_r/FableWin CTCBerserk::CanBerserkBlock (PDef->CanBlockWhileBerserked) on the shared class header (guarded add-only opt-in FABLE_RETAIL_CTCBERSERK_CANBERSERKBLOCK). Built at 27e5d76f3c: 1 moves expected (split_fixable -> agree_pdb).`
