# runs/cab6 (agent DEF9, 2026-12-06): five CCombatActionBase virtuals onto their PDB spellings (NAME_FIXES_QUEUE PRIORITY def11)

land_scripted run dir, 5 rows, worktree wt_DEF9 0078ee824e. Ports (R522-7): each HEAD row was a free-function / `struct T` stand-in; each new row
defines the member through the shared engine/CCombatActionBase.h with EXISTING opt-ins (the landed 0x0062E9B0 owner's define set, whose ??_7
vtchecked 81 slots / 0 mismatch). No header edited.

| row | old self | new self | retail | slot (vftable 0x01259BD4) |
|---|---|---|---|---|
| 00856190 | CCombatActionBase_IsActionReadyForInterruptionByMovement (free) | ?IsActionReadyForInterruptionByMovement@CCombatActionBase@@UBE_NABVC3DVector@@@Z | xor al,al ; ret 4 | 28 |
| 008562d0 | IsBlockCounter (struct T) | ?IsBlockCounter@CCombatActionBase@@MBE_NXZ | tail call of virtual slot 21 IsMeleeFlourish (`jmp [eax+54h]`) | 20 |
| 008562e0 | CCombatActionBase_IsVitalStrike (free) | ?IsVitalStrike@CCombatActionBase@@MBE_NXZ | xor al,al ; ret | 18 |
| 008562f0 | CCombatActionBase_IsUsingAnimationMovement (free) | ?IsUsingAnimationMovement@CCombatActionBase@@MBE_NXZ | mov al,1 ; ret | 57 |
| 00856300 | CCombatActionBase_IsMovementUsingPhysics (free) | ?IsMovementUsingPhysics@CCombatActionBase@@MBE_NXZ | mov al,1 ; ret | 59 |

- **Names:** every spelling is in Ego_r.pdb and FableWin.pdb (signature, access and constness verified; protected = `M`).
- **T3:** 0x00856190 / 0x008562E0 / 0x008562F0 / 0x00856300 are named by T3_PORT_QUEUE nf324 (`port`, the earlier attempt's clang
  precheck failure). This run IS that port, on the shared header: it closes those four lines (the coordinator releases them at landing).
- **Grades (evidence/):** HEAD strict LEAF_MISMATCH / HEADER_POLICY -> new MATCH PASS non-strict and strict. Tests link the REAL row object
  (NF264): a derived probe makes the qualified call on raw storage (0x008562D0's test supplies a fake vftable with slot 21).
- **Checks:** pk_all 0 NEQ HEAD / new; relsym 0 problems; vtgate 0 vftables (no ??_7 emitted).
- **Tables:** none. 0x008562F0 keeps the pre-existing stand-in line `?virtual_tgt@GS@@QAEDXZ` (witness 0x006F5700, whose base call
  `jmp 0x008562F0` reads CCombatActionBase::IsUsingAnimationMovement); it lands when 0x006F5700 is ported (HEADER_REQUESTS line 2), hence the
  split_fixable move in EXPECTED_MOVES.tsv.
- **Not in this run:** 0x00857D10 GetWeaponTrailUsedInStrikeAction (`MBEPAVCTCWeaponTrail@@AAJ@Z`, 164 bytes, a local strike-event model):
  needs the strike-event members on the shared header (see $A/NOTES.md).
