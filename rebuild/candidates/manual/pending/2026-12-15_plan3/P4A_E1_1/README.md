# PLAN5 kit P4A_E1_1: five RTTI deleting destructors become Option S thin rows of their vftable units, 5 tracker moves

PLAN5 agent A, round 19 (2026-12-17). E1 route (K02 / N1_E1A, PLAN3 E1 tools), with the E1 screen re-run at the tip (`FINDINGS.md`).

- **Queue subject:** `land: P4A_E1_1, five RTTI deleting destructors become thin rows of the units that store their vftables, 5 tracker moves (PLAN5 kit P4A_E1_1)`
- **Body:** `0x008B8820 / 0x008FE62D / 0x009E2B20 / 0x009FFB80 / 0x00B9C6F0 drop their row-local stand-in models of the scalar deleting destructor and include, with no code of their own, the landed unit that stores the class's vftable (0x008B8590 / 0x00901A49 / 0x009E2830 / 0x00B2D9F0 / 0x00BA0FC0). Each such unit emits ??_G<C>@@UAEPAXI@Z as a pick-any COMDAT whose bytes and relocations equal retail's at the RTTI slot-0 address (screen BYTES_EQ; LEAFEQ old self -> ??_G; vtgate2 slot 0 OK). Three parents carry their own existing vtgate2 verdict (VT_ACCEPT plus logs/vt_*.expected). Table: the ??_G lines are added and three stand-in callee lines that only the old rows bound are deleted. T3_ADD: 0x007E3820 / 0x007E3930, 0x004B85D0 and 0x0045228F (coordinator rulings 2026-12-17); 0x00B8B600 / 0x00BB1DF0 (clean screens that vtgate2 blocks); 0x0054E4F0 (its global CCountedPointer copies grade NEQ).`

Gated on 1a35b27ec0 (`logs/GATED_AT.txt`); the last line of `logs/land_check.log` is `KIT_P4A_E1_1_GATES_PASS` (run g4).

## Tracker moves: 5
| address | from | to | name |
|---|---|---|---|
| 0x008B8820 | rtti_identified | agree_pdb | `??_GCCreatureAction_UnsheatheWeapons@@UAEPAXI@Z` |
| 0x008FE62D | rtti_identified | agree_pdb | `??_GCAIStateGroup_ServeFood@@UAEPAXI@Z` |
| 0x009E2B20 | rtti_identified | agree_pdb | `??_GCVertexBufferBase@@UAEPAXI@Z` |
| 0x009FFB80 | rtti_identified | agree_pdb | `??_GCManagedTextureOwner@@UAEPAXI@Z` |
| 0x00B9C6F0 | rtti_identified | agree_pdb | `??_GCEngineInternalPrimitiveOcclusionBase@@UAEPAXI@Z` |

Four of the five assign targets read `??_E<C>` (the PDB vftable-slot alias). The retail bodies are scalar, so the kind is `??_G` (GOTCHAS NF424), and decisions_check passes.

## Gate history
- g1: stopped at the step-3b census. The method name of 0x0054E4F0's old self appears in comments of three landed files (answered in RESIDUAL_OK).
- g2: stopped at step 4. 0x0054E4F0's HEAD shared-header warnings needed an HDR_AS_HEAD line.
- g3: stopped at step 5, pk NEQ 2. Those are 0x0054E4F0's global `CCountedPointer<NUISystem::CAction>` ReleaseData / ShareData copies, so the row went to T3.
- g4: PASS (5 rows).

## LEFT
- E1: 283 screened rows need emitter ports (FINDINGS.md); 161 records have no landed emitter; 49 t3.
- 0x008B85D0 (C7, unit group:CCreatureAction_UnsheatheWeapons): a constructor respell, PAV -> AAV `CThingCreatureBase`. It is not in this kit.
