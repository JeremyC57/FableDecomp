# LF1_SHOTDEF_1: NThingShot::CTCShotDefinitionBase::IsBlockable gets its PDB name

LF1 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF1_SHOTDEF_1.tsv`, `logs/edits.patch`). Built at 46c291b2ba. Gated at 46c291b2ba: `KIT_LF1_SHOTDEF_1_GATES_PASS` (`logs/land_check.log`).

**Rows (1).** 0x007BEE20 `?IsBlockable@CTCShotDefinitionBase@NThingShot@@QBE_NXZ` (was `?CanBeHitByMeleeStrike@CTCShotDefinitionBase@@QAEEXZ`).

**Headers.** Guarded add-only opt-in `FABLE_RETAIL_CTCSHOTDEFINITIONBASE_ISBLOCKABLE` in rebuild/include/engine/NThingShot_CTCShotDefinitionBase.h: `bool IsBlockable() const;` (non-virtual: sizeof unchanged).


**Link items cleared (1).** each row stops defining the shared stand-in spelling (a group-1 collision) and defines its own PDB spelling.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (1).** 007bee20 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: NThingShot::CTCShotDefinitionBase::IsBlockable gets its PDB name, 1 rows, 1 tracker moves (LF1 kit LF1_SHOTDEF_1)`
- Body: `Link-first group 1: 0x007BEE20 defined the shared stand-in CTCShotDefinitionBase::CanBeHitByMeleeStrike; it now defines the Ego_r/FableWin NThingShot::CTCShotDefinitionBase::IsBlockable (PShotDef->IsBlockable) on the shared class header (guarded add-only opt-in FABLE_RETAIL_CTCSHOTDEFINITIONBASE_ISBLOCKABLE). Built at 46c291b2ba: 1 moves expected (split_fixable -> agree_pdb).`
