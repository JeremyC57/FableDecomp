# runs/uSW (agent BEH32, 2026-12-06): the CThingSwitch.h ports of 0x0083C800 / 0x0083CA90 -- READY (stands on HEAD alone)

Worktree HEAD ab10da5cb4. No header changed. Selves unchanged (both Ego_r + FableWin, protected).

| address | self | grade |
|---|---|---|
| 0x0083C800 | `?TriggerPlayerResetWhenLeaves@CThingSwitch@@IAEXXZ` | RELOCATION_MATCH PASS strict headers + strict leaf (HEAD test) |
| 0x0083CA90 | `?SwitchTriggerPlayerOnlyOnceInArea@CThingSwitch@@IAEXXZ` | RELOCATION_MATCH PASS strict headers + strict leaf (HEAD test) |

The row-local C2DVector / C2DBoxF / NEntityEvents / CTCEntityEvents / CPlayer / CPlayerManager / CThing / CThingPhysical / CThingSwitch models
(BEH29 uSB's R522-7 in-place rebinds) replaced by the shared headers, reusing existing opt-ins only: CThingSwitch.h `_TRIGGERS` (TriggerRadius
+0xD0, Triggered +0xDC, TimesTriggered +0xE4), CThing.h `_GETTC_EXPANDED` (TCI_ENTITY_EVENTS 66) / `_STATEACCESS` (PeekPlayerManager),
CPlayerManager.h (GetPlayer by reference, const / non-const), CPlayer.h `FABLE_RETAIL_PLAYER` (GetPControlledCreature), CInitBaseClass.h
(IsValid), C2DBoxF.h `_CONTAINSPOINT_INLINE` (retail expands ContainsPoint in place; the out-of-line COMDAT copy is 0x00535CD0),
CTCEntityEvents.h `_ADDEVENT`, NEntityEvents_CEventTriggered.h, CThingPlayerCreature.h. The hero is the real CThingPlayerCreature* (HEAD cast
it to a local CThingPhysical); the Dead test is CThing::IsDead. First full compile of each was instruction-identical to retail.
Checks: pk EQ=4 NEQ=0 each; GATE2 OK 2/2; every relocation symbol is in Ego_r + FableWin and DEF at its landed row (logs/relocs.txt; operator
new and the CVectorMap LowerBound 0x0040F020 as HEAD). land_check pre (no-claim): PASS. No table line is witnessed by either row (nothing
stale); EXPECTED_MOVES: none (selves already agree; this retires the uSB R522-7 debt).
