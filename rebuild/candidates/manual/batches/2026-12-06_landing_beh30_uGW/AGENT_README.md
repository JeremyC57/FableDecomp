# runs/uGW (agent BEH30, 2026-12-06): 0x00661ED0 CThingCreatureBase::GetCombatManager onto the shared headers -- READY if the nf305 hold is skipped (ruling)

| address | self (old -> new) | grade |
|---|---|---|
| 0x00661ED0 | `?CThingCreatureBase_GetCombatManager@@YIPAVCCombatManager@@PAVCThingCreatureBase@@@Z` (free stand-in) -> `?GetCombatManager@CThingCreatureBase@@QAEAAVCCombatManager@@XZ` (Ego_r 0x0053CD20 + FableWin 0x01D8B270; already declared in engine/CThingCreatureBase.h) | RELOCATION_MATCH PASS, strict headers + strict leaf (first compile EQ) |

Body: `return GetWorld().GetCombatManager();` -- 0x004C7AA0 ?GetWorld@CThing@@IAEAAVCWorld@@XZ (BEH29 uSB's self) and FableWin's inline
?GetCombatManager@CWorld@@QAEAAVCCombatManager@@XZ (FABLE_RETAIL_CWORLD_COMBATMANAGER). No header change. **New test** (`tests/00661ed0_test.cpp`): HEAD's test
called the free stand-in and failed to link against the port; the new one links the row against a stub CThing::GetWorld and prints the registered
PassPattern `CTHINGCREATUREBASE_00661ed0_TEST PASS`. pk 0 NEQ; GATE2 OK; XCHECK OK.
Tables: TABLE_CHANGES deletes `?CThingCreatureBase_GetCombatBase@@YIPAXPAVCThingCreatureBase@@@Z 004c7aa0 00661ed0` (only emitter). EXPECTED_MOVES: none --
0x004C7AA0 stays split on its last made-up binder 0x00834760 (`?GetCamera@CThingCreatureBase@@QBEPAVCCamera@@XZ`, HELD), and 0x00661ED0 itself stays split
on its callers' made-up spellings (witnesses 0x0093E2D0 `?GetCombatManager@CThing@@QAEPAVCCombatManager@@XZ`, 0x008B0610 `?GetCombatManager@@YAPAVCCombatManager@@XZ`).
land_check pre: the real hold fires on **T3 nf305** (line 907: 0x00661ED0 `port`, "binder 0x008b0610 / 0x0093e2d0 / 0x00856b10 ... ports" -- the line is
about its binders, which this run does not touch; `logs/land_check_pre_noclaim_nf305hold.log`). With nf305 skipped (T3PORT) pre PASSES. RULINGS_NEEDED:
may it land with nf305 skipped (the line stays open on the three binders)?
