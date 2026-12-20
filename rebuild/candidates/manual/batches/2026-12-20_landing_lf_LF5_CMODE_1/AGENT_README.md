# LF5_CMODE_1: Four NCreatureMode mode overrides (three IsRemoveOnDeactivate, one GetHoldingAnimIndex) define their PDB names instead of shared T::Get stand-ins

LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF5_CMODE_1.tsv`, `logs/edits.patch`). Built at 1d17ddcc40. Gated at 1d17ddcc40: `KIT_LF5_CMODE_1_GATES_PASS` (`logs/land_check.log`).

**Rows (4).** 0x00741FD0 `?IsRemoveOnDeactivate@CModeBriarRoseConcentrate@NCreatureMode@@UBE_NXZ` (was `?Get@T@@QAE_NXZ`), 0x008C36A0 `?IsRemoveOnDeactivate@CModeBriarRoseTeleportInvulnerable@NCreatureMode@@UBE_NXZ` (was `?Get@T@@QAE_NXZ`), 0x008C37B0 `?IsRemoveOnDeactivate@CModeBriarRoseTeleportIntangible@NCreatureMode@@UBE_NXZ` (was `?Get@T@@QAE_NXZ`), 0x008E3600 `?GetHoldingAnimIndex@CModeCarryingWeaponStand@NCreatureMode@@MBEJXZ` (was `?Get@T@@QAEHXZ`).

**Headers.** None changed. 0x00741FD0 uses engine/NCreatureMode_CModeBriarRoseConcentrate.h (which declares IsRemoveOnDeactivate); the other three classes have no shared header and are declared locally over the shared CModeStandBase, as the landed siblings 0x00743CB0 / 0x008D6540.

**Rows.** CModeBriarRoseConcentrate::IsRemoveOnDeactivate 0x00741FD0, CModeBriarRoseTeleportInvulnerable::IsRemoveOnDeactivate 0x008C36A0, CModeBriarRoseTeleportIntangible::IsRemoveOnDeactivate 0x008C37B0 (`mov al,1 ; ret`), CModeCarryingWeaponStand::GetHoldingAnimIndex 0x008E3600 (`or eax,-1 ; ret`, protected). All MATCH. Each address is a slot of its class's retail RTTI vftable (symbol map `vt`).
**Ownership.** link_first ownership; only codex and in-flight addresses are refused. LF5 (merged LF1 / LF3 collision queue).

**Link items cleared (4).** all four are group-1 collisions: 0x00741FD0 / 0x008C36A0 / 0x008C37B0 leave the made-up stand-in `?Get@T@@QAE_NXZ` (42 definers) and 0x008E3600 leaves `?Get@T@@QAEHXZ` (136 definers); each defines its own PDB spelling, the one its vftable slot names.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (4).** 00741fd0 standin -> agree_pdb; 008c36a0 standin -> agree_pdb; 008c37b0 standin -> agree_pdb; 008e3600 standin -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: Four NCreatureMode mode overrides (three IsRemoveOnDeactivate, one GetHoldingAnimIndex) define their PDB names instead of shared T::Get stand-ins, 4 rows, 4 tracker moves (LF3 kit LF5_CMODE_1)`
- Body: `Four NCreatureMode mode overrides (three IsRemoveOnDeactivate, CModeCarryingWeaponStand::GetHoldingAnimIndex) take their PDB names and leave the shared T::Get stand-ins. Built at 1d17ddcc40: 4 tracker moves expected (EXPECTED_MOVES.tsv).`
