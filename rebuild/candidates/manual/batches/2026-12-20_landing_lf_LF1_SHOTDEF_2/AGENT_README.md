# LF1_SHOTDEF_2: NThingShot::CTCShotDefinitionBase::CanBeHitByMeleeStrike defines its PDB name, and its caller binds it

LF1 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF1_SHOTDEF_2.tsv`, `logs/edits.patch`). Built at 06392aa6b8. Gated at 06392aa6b8: `KIT_LF1_SHOTDEF_2_GATES_PASS` (`logs/land_check.log`).

**Rows (1).** 0x007BEFA0 `?CanBeHitByMeleeStrike@CTCShotDefinitionBase@NThingShot@@QBE_NXZ` (was `?CanBeHitByMeleeStrike@CTCShotDefinitionBase@@QAEEXZ`).

**Headers.** engine/NThingShot_CTCShotDefinitionBase.h: guarded opt-in FABLE_RETAIL_CTCSHOTDEFINITIONBASE_CANBEHITBYMELEESTRIKE (declaration only).

**Body.** `mov ecx,[ecx+38h] ; mov al,[ecx+81h] ; ret` (PShotDef +0x38 -> CThingShotDef::IsHittableByMelee +0x81).
**Folded binder.** 0x00857250 calls it through the TCI_SHOT_DEFINITION (0x77) lookup on the shared header.
Ownership (main ruling 1): link_first ownership; only codex and in-flight addresses are refused. Resumed by LF5 after the 2026-12-19 stop (kit sources from rebuild/candidates/manual/wip/2026-12-19).

**Oracle names (1).** ORACLE_EDITS.tsv sets the auto-re-candidates name of 0x007BEFA0 (`CTCShotDefinitionBase::CanBeHitByMeleeStrike` -> `NThingShot::CTCShotDefinitionBase::CanBeHitByMeleeStrike`).

**Link items cleared (1).** 0x007BEFA0 (C_strong): it stops defining the shared made-up stand-in and defines its PDB spelling, which the binder 0x00857250 calls.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (1).** 007befa0 split_unknown -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: NThingShot::CTCShotDefinitionBase::CanBeHitByMeleeStrike defines its PDB name, and its caller binds it, 1 rows, 1 tracker moves (LF1 kit LF1_SHOTDEF_2)`
- Body: `NThingShot::CTCShotDefinitionBase::CanBeHitByMeleeStrike 0x007BEFA0 takes its PDB name; 0x00857250 binds it. Built at 06392aa6b8: 1 moves expected (split_unknown -> agree_pdb).`
