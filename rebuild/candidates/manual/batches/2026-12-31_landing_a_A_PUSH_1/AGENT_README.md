# A_PUSH_1: 0x00725B70 calls the right functor again, and its two functors have one class text each

Account A link-first kit, 5 rows. Queue subject: the player's physics update calls the right push function again, and its two push functions have one class text each.

- **What was wrong.** `CTCPhysicsControlled::UpdateAdditionalImpulse` 0x00725B70 calls the loop 0x00726610 in Fable.exe (at 0x00725C13), and that loop calls 0x00726340. Our text built the functor `CApplyAdditionalImpulseIfInCombatAndTooClose` instead. That class belongs to `CTCPhysicsNavigator` (24 bytes, 0x00726BE0, 0x00727220 and 0x00727500), and a landed table line tied the call to 0x00727500: a linked game would have called the wrong function. Account C found it (31 Dec, 04:40).
- **The right class** is `CApplyAdditionalPlayerImpulseIfTooClose` (20 bytes: Position, Radius, Owner). FableWin.pdb and Ego_r.pdb have its operator() in tc_physics_controlled.obj.
- **0x00726340 takes the name of both PDBs:** `??RCApplyAdditionalPlayerImpulseIfTooClose@@QBEXPAVCThing@@@Z` (const, a `CThing*`). At HEAD it was not const and took a `CThingCreatureBase*`. Its text follows FableWin.exe 0x0252A490 and uses the shared headers; eleven local classes go.
- **0x00725B70 loses its stand-in body of `GetAllThingsInRoughArea`** (which had other bytes than its home 0x00725F10) and its local `CTCPhysicsControlled`. The shared template gives the copy of the home, 590 bytes, equal to Fable.exe. The copy of the wrong loop name goes too.
- **0x00726160, 0x00726610 and 0x00726660** use the shared headers of the two functors in place of local classes; their functions do not change.
- **Headers.** engine/CApplyAdditionalPlayerImpulseIfTooClose.h and engine/CApplyAdditionalPlayerImpulseToPlayerIfInsideUnpushableCreature.h were committed alone before the kit, without a reader. The kit adds two declarations behind switches that are off by default: `OnHeroPush` (engine/CThingAICreature.h) and `IsPhysicsPushableByHero` (engine/NCreatureMode.h).
- **Tables.** The line of 0x00726340 takes the new name, and the wrong line (the combat loop at 0x00727500, witness 0x00725B70) goes: no landed object reads that spelling any more. 0x00727500 has one name again (`for_each`).
- **Tests.** All five are new and run on the object of the row, not on a copy. 0x00725B70: pause modes, up to six things in two map cells, the owner and a non-creature left out, the order of both loops. 0x00726340: 12,288 states (distance, height, collision, pushable, solid, walking). 0x00726160: 7,168 states. 0x00726610 and 0x00726660: every part of a list of five.
- **No device.** No asm, no `volatile`, no new inline control. No new made-up name.

Left as it is: 0x00726610 keeps the name `for_each` of STLport (descriptive line of C_ONE_14); 0x00726660 keeps `_For_each`, which both PDBs have.
