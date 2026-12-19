# LF1_NOHDR_1: six accessors and forwarders already declared on their shared headers get their PDB names (CTCInventoryBase, CThingCreatureBase, CTCBed, CInputProcessGameBase, CGamePlayerInterface)

LF1 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF1_NOHDR_1.tsv`, `logs/edits.patch`). Built at 49a5515c1c. Gated at 49a5515c1c: `KIT_LF1_NOHDR_1_GATES_PASS` (`logs/land_check.log`).

**Rows (6).** 0x00446110 `?IsEventContextSensitiveItemButton@CGamePlayerInterface@@QBE_NABVCInputEvent@@AAJ@Z` (was `?IsEventContextSensitiveItemButton@CGamePlayerInterface@@QAE_NABVCGameEvent@@PAK@Z`), 0x005BC4B6 `?SetSelectedCategoryIndex@CTCInventoryBase@NInventory@@QAEXJ@Z` (was `?Set@T@@QAEXH@Z`), 0x00661CC0 `?GetPersonalSpaceRadius@CThingCreatureBase@@SIMXZ` (was `_GetGlobal`), 0x00687C70 `?IsEventAssignableSpecialMoveButton@CInputProcessGameBase@@IBE_NABVCInputEvent@@@Z` (was `?Run_00445e30@Sub@@QAEXXZ`), 0x00687CE0 `?IsEventContextSensitiveItemButton@CInputProcessGameBase@@IBE_NABVCInputEvent@@AAJ@Z` (was `?Run_00446110@Sub@@QAEXXZ`), 0x00746810 `?Clear@CTCBed@@QAEXXZ` (was `?Init@@YIXPAUS@@@Z`).

**Headers.** No header change: every declaration is already on its shared header (NInventory_CTCInventoryBase.h SELECTEDCATEGORYINDEX, CThingCreatureBase.h PERSONALSPACE_PASS24, CTCBed.h CLEAR_PASS27, CInputProcessGameBase.h ISEVENTASSIGNABLESPECIALMOVEBUTTON / INPUTPROCESS_QUICKACCESS_PASS26). 0x00446110 keeps its landed row-local class view (only its signature changes).

**Note.** 0x00446110 is a group-4 row taken because the forwarder 0x00687CE0 calls the PDB spelling; respelling it keeps that call resolved (no new unresolved symbol).
**Dropped after gate 6b (first run).** 0x006F90B0 / 0x006F90C0 (NAnimationEvents::GetGameEventManager / GetSoundEventManager): the landed 0x006F9EE0 and 0x006FABF0 emit pick-any copies of both from the header inline, so a strong home clashes (S2_CST-2). Rule 3 shape: back to the coordinator as pilot-slot candidates.

**Oracle names (4).** ORACLE_EDITS.tsv sets the auto-re-candidates name of 0x005BC4B6 (`_global::SetMember_dword0x70_005bc4b6` -> `NInventory::CTCInventoryBase::SetSelectedCategoryIndex`), 0x00687C70 (`_global::Forward_IsEventAssignableSpecialMoveButton_via0x24_00687c70` -> `CInputProcessGameBase::IsEventAssignableSpecialMoveButton`), 0x00687CE0 (`_global::Forward_IsEventContextSensitiveItemButton_via0x24_00687ce0` -> `CInputProcessGameBase::IsEventContextSensitiveItemButton`), 0x00746810 (`NScript::CQ_GuildTrainingScript::CMeleeApprentice::Init` -> `CTCBed::Clear`).

**Link items cleared (6).** each row stops defining the shared stand-in spelling (a group-1 collision) and defines its own PDB spelling.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (7).** 00445e30 split_fixable -> agree_pdb; 00446110 split_unknown -> agree_pdb; 005bc4b6 split_fixable -> agree_pdb; 00661cc0 split_fixable -> agree_pdb; 00687c70 split_fixable -> agree_pdb; 00687ce0 split_fixable -> agree_pdb; 00746810 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: six accessors and forwarders already declared on their shared headers get their PDB names (CTCInventoryBase, CThingCreatureBase, CTCBed, CInputProcessGameBase, CGamePlayerInterface), 6 rows, 7 tracker moves (LF1 kit LF1_NOHDR_1)`
- Body: `Link-first group 1: 0x005BC4B6, 0x00661CC0, 0x00746810, 0x00687C70, 0x00687CE0 defined shared stand-ins; they now define their Ego_r/FableWin names (NInventory::CTCInventoryBase::SetSelectedCategoryIndex, CThingCreatureBase::GetPersonalSpaceRadius, CTCBed::Clear, CInputProcessGameBase::IsEventAssignableSpecialMoveButton / IsEventContextSensitiveItemButton), all already declared on their shared headers. 0x00446110 moves from a made-up CGamePlayerInterface signature to the PDB one its new caller 0x00687CE0 binds. Built at 49a5515c1c: 7 moves expected (split_fixable -> agree_pdb, split_unknown -> agree_pdb).`
