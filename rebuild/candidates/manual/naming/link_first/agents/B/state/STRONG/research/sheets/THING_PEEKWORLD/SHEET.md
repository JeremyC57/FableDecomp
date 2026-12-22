# THING_PEEKWORLD: CThing::PeekWorld: six callers with other names; and CThingPlayerCreature::GetCurrentRelativeMovementAngleXY

## Names
- 004c7ab0 ?PeekWorld@CThing@@IBEABVCWorld@@XZ (right at HEAD). Right at HEAD: PeekWorld. Ego_r.pdb and FableWin.pdb have GetWorld (non-const) directly before PeekWorld (const), and retail's 004c7aa0 is landed as GetWorld with the same bytes. Some comments still call 004c7ab0 GetWorld or GetDisplayEngine.

## Rows to edit (8; symbols and opt-ins: rows.tsv)
- 00662410 (draft, NOT compiled: /opt/fable_lane/sr/sheets/THING_PEEKWORLD/src/00662410.cpp): PeekWorld in the const accessor.
- 00662430 (draft, NOT compiled: /opt/fable_lane/sr/sheets/THING_PEEKWORLD/src/00662430.cpp): PeekWorld in the const accessor.
- 006929e0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/THING_PEEKWORLD/src/006929e0.cpp): the world of the creature, then GetFrame, as one expression.
- 00662820 (draft, NOT compiled: /opt/fable_lane/sr/sheets/THING_PEEKWORLD/src/00662820.cpp): the free stand-in becomes PeekWorld(); +0x3C is the world's mesh bank.
- 006a9640 (draft, NOT compiled: /opt/fable_lane/sr/sheets/THING_PEEKWORLD/src/006a9640.cpp): PeekWorld on engine/CThing.h; the method is const in both PDBs and in six binders: new self.
- 0066fc90 (draft, NOT compiled: /opt/fable_lane/sr/sheets/THING_PEEKWORLD/src/0066fc90.cpp): binds 006a9640 as a CThing member: the declaration moves to the local CThingPlayerCreature.
- 00857b70 (draft, NOT compiled: /opt/fable_lane/sr/sheets/THING_PEEKWORLD/src/00857b70.cpp): binds 006a9640 on struct Creature: a bodiless class declaration and a cast at the call.
- 00693030 (draft, NOT compiled: /opt/fable_lane/sr/sheets/THING_PEEKWORLD/src/00693030.cpp): PeekWorld through the friend opt-in; the header stands above the class renames.

## Settled: do not decide again
- Not a two-name case: 004c7aa0 is GetWorld, 004c7ab0 is PeekWorld.
- 0066fc90 and 00857b70 belong to the second name of this sheet (006a9640), not to PeekWorld.

## Read or inferred
- Read: the eight rows, the home, engine/CThing.h, engine/CWorld.h.
- Inferred: that PMainMeshBank_Data is public in the default layout of engine/CWorld.h (the sibling member PThingCombatManager_ptr is used so by 00662410).

STATUS: READY TO TRY (compile the eight; 00662410 and 00662430 are one word each)
