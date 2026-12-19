# LF1_NOHDR_2: CThing::SetCurrentThingManager and CThingCreatureBase::GetSex get their PDB names

LF1 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF1_NOHDR_2.tsv`, `logs/edits.patch`). Built at 8ec0f19c4e. Gated at 8ec0f19c4e: `KIT_LF1_NOHDR_2_GATES_PASS` (`logs/land_check.log`).

**Rows (2).** 0x004C74F0 `?SetCurrentThingManager@CThing@@SIXAAVCThingManager@@@Z` (was `?g_CurrentThingManager_013b8a1c@@3PAXA`), 0x00661FF0 `?GetSex@CThingCreatureBase@@QBE?AW4ESex@@XZ` (was `?CountReferences@@YIHPAUOuter@@@Z`).

**Headers.** No header change: both are declared on their shared headers (CThing.h SETCURRENTTHINGMANAGER, CThingCreatureBase.h GETSEX).

**Note.** 0x004C74F0 now writes ?PCurrentThingManager@CThing@@0PAVCThingManager@@A (the established spelling of 65 landed rows) instead of its row-local data stand-in for 0x013B8A1C.

**Link items cleared (2).** each row stops defining the shared stand-in spelling (a group-1 collision) and defines its own PDB spelling.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (0).** .

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CThing::SetCurrentThingManager and CThingCreatureBase::GetSex get their PDB names, 2 rows, 0 tracker moves (LF1 kit LF1_NOHDR_2)`
- Body: `Link-first group 1: 0x004C74F0 and 0x00661FF0 defined shared stand-ins; they now define CThing::SetCurrentThingManager (storing the established static PCurrentThingManager) and CThingCreatureBase::GetSex (PDef->Sex) through their shared headers. Built at 8ec0f19c4e: 0 moves expected (none).`
