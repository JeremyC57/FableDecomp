# T1B3 hand-back (2026-12-08): no tier-1b row matched; 9 held

Agent T1B3 (brief `pending/2026-12-06_alloc_factories/BRIEF_T1B3.md`, rows `T1B3_ROWS.tsv`) matched none of the 30. Nothing lands.

| row | ours v retail | residue |
|---|---|---|
| 0x00EEA240 FollowThread | 270 v 318 | retail expands the two inline destructors at one exit only, calls ~CScriptThing at the other three |
| 0x00986830 BackAwayUpdate | 730 v 733 | retail reloads the creature from PBrain after the LowerBound call |
| 0x0062D190 EAUseProjectileWeaponThirdPerson | 493 v 492 | one register (console flag in `al` v `dl`) |
| 0x0062CBB0 EATempWorldEventForWhateverYouWant | 671 v 673 | one register (PhysicsTC pointer kept in `esi`) |
| 0x00985A60 MarriageCommentUpdate | 752 v 752 | zero register and exit layout; a named `bool result` gives the single exit but grows the frame 0xEC → 0xF0 |

Re-held without an attempt: 0x0052AD00 (needs the full CThing virtual model: a virtual-ness change in engine/CThing.h, owner / ruling),
0x00D720E0 (after the 0x00D72160 ctor port), 0x0062B8E0 (after the 0x004379A0 port), 0x00E200B0 (the destructor-split cause above).
21 larger script rows not attempted. Best sources are in `held/`; the agent's findings are in AGENT_NOTES.md (round summary at the end).

Coordinator: queued under `PRIORITY t1b3`. Proposed bindings (GUsePCProjectileWeaponThirdPersonAimingMode, GDummyBool, the GetAllThings
instance) are not applied: no landed row needs them yet. The CThing.h virtual model question goes to RULINGS (shared header with a very large
includer set).

## Landed later
- 0x0052AD00 CThingMarker::Alloc landed 2026-12-08 (`batches/2026-12-08_landing_t1b14_b1`, agent T1B14).
