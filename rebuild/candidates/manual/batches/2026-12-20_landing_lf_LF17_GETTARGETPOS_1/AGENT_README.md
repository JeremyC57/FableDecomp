# LF17_GETTARGETPOS_1: CThingPlayerCreature::GetTargetPosition takes its PDB spelling at 0x006A9520, so ?GetTargetPosition@CThingAICreature stops being defined at two addresses (group-1 collision cleared; order by both PDBs' proc runs)

LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF17_GETTARGETPOS_1.tsv`, `logs/edits.patch`). Built at b5f19df312. Gated at b5f19df312: `KIT_LF17_GETTARGETPOS_1_GATES_PASS` (`logs/land_check.log`).

**Rows (1).** 0x006A9520 `?GetTargetPosition@CThingPlayerCreature@@QBE?AVC3DVector@@XZ` (was `?GetTargetPosition@CThingAICreature@@QBE?AVC3DVector@@XZ`).

**Headers.** engine/CThingPlayerCreature.h gains the guarded, default-off, declaration-only opt-in FABLE_RETAIL_CTHINGPLAYERCREATURE_GETTARGETPOSITION (public non-virtual `C3DVector GetTargetPosition() const;` in the retail branch; no layout change; the size assert keeps its pinned line number). Only the kit row defines it (gate 4b: 408 includers, 1 differs, kit rows only).

**Form (approved by main, LF17 scope note).** A two-address collision where retail's proc runs show the twin belongs to a sibling class: both bodies are byte-identical (the hero and the AI creature compute the target point the same way), so neighbour order in both PDBs decides. Retail does not fold identical code (EXTRA_RULES 2026-11-01).
**Ego_r proc order.** thing_player_creature.obj: 4 CopyGameState (5 bytes), 5 ApplyImpulseVelocity, 6 WorldUpdateBulletTime, 7 EditWorldUpdate, **8 GetTargetPosition (40)**, 9 DrawUpdate, 10 DrawIsDisplayingInformation, 11 FeelsGravity. thing_ai_creature.obj: 1 WorldUpdateBulletTime, 2 OnNonKillingLevelUnload, 3 UpdateMoodSprite, 4 SetMoodSprite, **5 GetTargetPosition (40)**, 6 DrawIsDisplayingInformation, 7 OnCollisionWithObject.
**Retail neighbours (tracker status).** 0x006A94B0 CThingPlayerCreature::CopyGameState agree_pdb; **0x006A9520**; 0x006A9550 CThingPlayerCreature::DrawUpdate agree_pdb; 0x006A9560 DrawIsDisplayingInformation agree_pdb; 0x006A9570 FeelsGravity agree_pdb. Twin: 0x0082FD90 CThingAICreature::WorldUpdateBulletTime agree_pdb; **0x0082FE60**; 0x0082FE90 CThingAICreature::DrawIsDisplayingInformation agree_pdb.
**Binders: 0.** No E8/E9 or absolute reference to 0x006A9520 in Fable.exe; no reloc_bindings line and no current-sha census entry binds either spelling at this address (curbind). The method is public non-virtual and inlined at its call sites.
**Row.** Moved off the row-local CThing / CThingPhysical / CThingAICreature model onto engine/CThingPlayerCreature.h + engine/CTCPhysicsBase.h (the public inline GetRadius() reads +0x34, the field the old model called m_height). Grades RELOCATION_MATCH; its unreached pick-any copies (C3DVector ctors, GetRadius) have no retail home. The self-contained behaviour test is unchanged.
**Ownership.** 0x006A9520 is in no in-flight list, CX1_owned.txt, hp_samples/active.txt or B's band. 0x0082FE60 is untouched.
**Home changes:** none. **Header changes:** the one declaration-only opt-in above.

**Link items cleared (1).** group 1 collision cleared: ?GetTargetPosition@CThingAICreature@@QBE?AVC3DVector@@XZ was defined at 0x006A9520 and 0x0082FE60; 0x006A9520 now defines ?GetTargetPosition@CThingPlayerCreature@@QBE?AVC3DVector@@XZ.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (0).** .

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CThingPlayerCreature::GetTargetPosition takes its PDB spelling at 0x006A9520, so ?GetTargetPosition@CThingAICreature stops being defined at two addresses (group-1 collision cleared; order by both PDBs' proc runs), 1 rows, 0 tracker moves (LF3 kit LF17_GETTARGETPOS_1)`
- Body: `The hero's aim-point accessor at 0x006A9520 was landed under the AI creature's name because both compute the point the same way; both debug databases list the hero's own GetTargetPosition in the hero creature's unit, where retail places this body. Built at b5f19df312: 0 tracker moves expected (EXPECTED_MOVES.tsv).`
