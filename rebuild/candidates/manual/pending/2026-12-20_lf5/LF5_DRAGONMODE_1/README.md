# LF5_DRAGONMODE_1: Three NCreatureMode dragon / epic-spell mode overrides define their PDB names instead of one made-up CModeDragonRearUp spelling

LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF5_DRAGONMODE_1.tsv`, `logs/edits.patch`). Built at 50b02d0f54. Gated at 50b02d0f54: `KIT_LF5_DRAGONMODE_1_GATES_PASS` (`logs/land_check.log`).

**Rows (3).** 0x008D69F0 `?OnActivate@CModeDragonRearUp@NCreatureMode@@UAEXXZ` (was `?OnActivate@CModeDragonRearUp@@QAEXXZ`), 0x008D69D0 `?OnDeactivate@CModeDragonGetHit@NCreatureMode@@UAEXXZ` (was `?DragonRear_BaseActivate@@YIXPAUCModeDragonRearUp@@@Z`), 0x008D6AA0 `?OnDeactivate@CModeHitByEpicSpell@NCreatureMode@@UAEXXZ` (was `?DragonRear_BaseActivate@@YIXPAUCModeDragonRearUp@@@Z`).

**Headers.** None changed (no shared header models these mode classes; local declarations over the shared engine/CModeStandBase.h with the define set of the landed 0x008E7CF0).

**Rows.** Each is the qualified CModeStandBase base call (OnActivate 0x008621A0 / OnDeactivate 0x00861D00), then `if (ParentThing.GetType() == 1) ((CThingAICreature&)ParentThing).SuspendAI(on, this);` (CClass::Type +0x10; SuspendAI 0x00833A10 with true on activate, false on deactivate), as the landed 0x008E7CF0. All three RELOCATION_MATCH; the old local ModeBase / SomeState models are retired for the shared headers.
**Ownership.** link_first ownership; only codex and in-flight addresses are refused. LF5 (merged LF1 / LF3 collision queue).

**Link items cleared (3).** group-1 collision: the made-up `?OnActivate@CModeDragonRearUp@@QAEXXZ` had three definers (0x008D69D0, 0x008D69F0, 0x008D6AA0) and no referencer; each row now defines the PDB spelling its retail vftable slot names, and the stand-in disappears.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (3).** 008d69d0 standin -> agree_pdb; 008d69f0 standin -> agree_pdb; 008d6aa0 standin -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: Three NCreatureMode dragon / epic-spell mode overrides define their PDB names instead of one made-up CModeDragonRearUp spelling, 3 rows, 3 tracker moves (LF3 kit LF5_DRAGONMODE_1)`
- Body: `Three creature-mode overrides (CModeDragonRearUp::OnActivate, CModeDragonGetHit::OnDeactivate, CModeHitByEpicSpell::OnDeactivate) take their PDB names on the shared CModeStandBase header and leave one made-up spelling they all defined. Built at 50b02d0f54: 3 tracker moves expected (EXPECTED_MOVES.tsv).`
