# Landing def66_stb7 (2026-12-09): seven ScriptedThingBase virtuals and two deleting destructors take their PDB spellings (beh71 rest)

Agent DEF66 (brief `pending/2026-12-06_alloc_factories/BRIEF_DEF66.md`, queue `PRIORITY beh71`), coordinator account A. Agent README: AGENT_README.md.

- Self respells onto `engine/CScriptGameResourceObjectScriptedThingBase.h` / `...MovieBase.h` (bytes unchanged, strict PASS). Each of the seven is
  in both Ego_r and FableWin PDB name sets, and the exe vftable 0x0127094C holds the row address at its slot (evidence/NAME_PROOF.tsv):
  - 0x007E72E0 FireProjectileWeaponAtTarget, 0x007E7370 WaitWhilePerformingTasks (had no self line), 0x007E7380 Speak, 0x007E73A0 AskHeroQuestion,
    0x007E73B0 Converse, 0x007E7470 WaitForEntityToFinishPerformingTasks, 0x007E7480 Wait: all `...@CScriptGameResourceObjectScriptedThingBase@@UAE...`
    (were non-virtual spellings on a local model `S`).
  - 0x007E7520 -> `??_GCScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z`; 0x006E7BD0 -> `??_GCScriptGameResourceObjectMovieBase@@UAEPAXI@Z`
    (were QAE stand-ins). F-DEF65-9 checked: `??_E` is a COFF weak external defaulting to `??_G` (evidence/ALIAS_E_G.txt).
- Table: 0 deletes, 10 adds (RN65-2's lines: 9 slot lines of the ScriptedThingBase vftable incl. `??_E` and Validate at 0x007E72C0, and the
  MovieBase `??_E` line). T3 queue: the nf324 line for 0x007E7370 is resolved and removed. No header, test or catalog change.
- **RN66-1 (coordinator, 2026-12-09, standing):** landed rows that use the `..._OUTOFLINE_DTOR` opt-ins (193 for ScriptedThingBase, 145 for
  MovieBase, agent count) carry a short pick-any `??_G` copy (30 / 46 bytes, calling the dtor COMDAT) where retail's body is 87 bytes. With
  `??_G` now bound at 0x007E7520 / 0x006E7BD0 those copies read NEQ at a table address instead of NOADDR. This is T3 symeq debt (one self, the
  copies are debt; R-NFB19-2), reach-only and not leaf-referenced. Coordinator check after the lander: 0x00EEA020 and 0x00EEA7C0 regraded on the
  new table stay RELOCATION_MATCH (non-strict and strict) and pk lists the two copies as `n n` (not leaf-referenced). A later port that GAINS
  one of these two copies gets the NF532-4 identity waiver against this record without a new ruling. Tool follow-up queued: a land_check
  exemption for the two symbols (as RN564-2).
- Gates: pre PASS; lander 9 landed, 0 held; multi-target 21 -> 21; tracker exactly the 9 expected moves (the seven rtti_identified ->
  agree_pdb; 007e7520 and 006e7bd0 rtti_conflict -> agree_pdb; agree_pdb 34,317); pk --leaf OK (0 NEQ); re-witness 9 of 9, control 10 of 10
  (through a slot); post PASS.
