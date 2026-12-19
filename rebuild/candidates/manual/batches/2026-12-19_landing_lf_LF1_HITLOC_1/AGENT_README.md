# LF1_HITLOC_1: NHitLocations::CHitLocation's seven def accessors get their PDB names

LF1 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF1_HITLOC_1.tsv`, `logs/edits.patch`). Built at 47483580e4. Gated at 47483580e4: `KIT_LF1_HITLOC_1_GATES_PASS` (`logs/land_check.log`).

**Rows (7).** 0x00815230 `?IsDefendableAgainstShots@CHitLocation@NHitLocations@@QBE_NXZ` (was `?CanBeHitByMeleeStrike@CTCShotDefinitionBase@@QAEEXZ`), 0x00815240 `?IsDefendableAgainstMelee@CHitLocation@NHitLocations@@QBE_NXZ` (was `?CanBeHitByMeleeStrike@CTCShotDefinitionBase@@QAEEXZ`), 0x00815270 `?IsToPlayGetHitResponse@CHitLocation@NHitLocations@@QBE_NXZ` (was `?CanBeHitByMeleeStrike@CTCShotDefinitionBase@@QAEEXZ`), 0x00815280 `?IsToCauseDecapitionOnHit@CHitLocation@NHitLocations@@QBE_NXZ` (was `?CanBeHitByMeleeStrike@CTCShotDefinitionBase@@QAEEXZ`), 0x00815290 `?GetHitResponseActionType@CHitLocation@NHitLocations@@QBE?AW4EActionRegisteredType@@XZ` (was `?M@C00815290@@QAEKXZ`), 0x008152A0 `?GetHitKnockdownActionType@CHitLocation@NHitLocations@@QBE?AW4EActionRegisteredType@@XZ` (was `?M@C008152a0@@QAEKXZ`), 0x008152B0 `?GetHitKnockdownDeathActionType@CHitLocation@NHitLocations@@QBE?AW4EActionRegisteredType@@XZ` (was `?M@C008152b0@@QAEKXZ`).

**Headers.** No header change: the accessors are declared in rebuild/include/engine/NHitLocations_CHitLocation.h (FABLE_RETAIL_HITLOCATIONS_BOUND).


**Oracle names (6).** ORACLE_EDITS.tsv sets the auto-re-candidates name of 0x00815230 (`CTCShotDefinitionBase::CanBeHitByMeleeStrike` -> `NHitLocations::CHitLocation::IsDefendableAgainstShots`), 0x00815240 (`CTCShotDefinitionBase::CanBeHitByMeleeStrike` -> `NHitLocations::CHitLocation::IsDefendableAgainstMelee`), 0x00815270 (`CTCShotDefinitionBase::CanBeHitByMeleeStrike` -> `NHitLocations::CHitLocation::IsToPlayGetHitResponse`), 0x00815290 (`_global::GetMember_dword0x4_deref0x48_00815290` -> `NHitLocations::CHitLocation::GetHitResponseActionType`), 0x008152A0 (`_global::GetMember_dword0x4_deref0x50_008152a0` -> `NHitLocations::CHitLocation::GetHitKnockdownActionType`), 0x008152B0 (`_global::GetMember_dword0x4_deref0x54_008152b0` -> `NHitLocations::CHitLocation::GetHitKnockdownDeathActionType`).

**Link items cleared (7).** each row stops defining the shared stand-in spelling (a group-1 collision) and defines its own PDB spelling.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (6).** 00815230 split_fixable -> agree_pdb; 00815240 split_fixable -> agree_pdb; 00815280 split_fixable -> agree_pdb; 00815290 split_fixable -> agree_pdb; 008152a0 split_fixable -> agree_pdb; 008152b0 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: NHitLocations::CHitLocation's seven def accessors get their PDB names, 7 rows, 6 tracker moves (LF1 kit LF1_HITLOC_1)`
- Body: `Link-first group 1: 0x00815230, 0x00815240, 0x00815270, 0x00815280 defined the shared stand-in CTCShotDefinitionBase::CanBeHitByMeleeStrike and 0x00815290 / 0x008152A0 / 0x008152B0 row-local ?M@C<addr> stand-ins; they now define the Ego_r/FableWin accessors CHitLocation::IsDefendableAgainstShots / IsDefendableAgainstMelee / IsToPlayGetHitResponse / IsToCauseDecapitionOnHit / GetHitResponseActionType / GetHitKnockdownActionType / GetHitKnockdownDeathActionType. Retail 0x00815220 / 0x00815250 / 0x00815260 / 0x008152C0 have no rows yet. Built at 47483580e4: 6 moves expected (split_fixable -> agree_pdb).`
