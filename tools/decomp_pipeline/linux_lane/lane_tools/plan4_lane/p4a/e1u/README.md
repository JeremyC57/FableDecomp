# P4A_E1U (no build): why pk_all listed no verdict for 117 E1 emitters

Measured at tip 6230625ce2, in wt_p4a6, each emitter compiled with its own catalog flags (probe.py, probe2.py; table E1U_RESULT.tsv).

- Every one of the 117 emitter objects defines the E1 `??_G` (probe.tsv: 117 DEFINES_G). Each object also defines its `??_7` and its `??0` leaf.
- The cause is a tool gap in `$S/e1m/grade.py`. It ran pk_all with no `--leaf`, and pk_all's default leaf choice (verify_and_land.obj_text) picked
  the `??_G` itself for all 117 (column 5 == column 2). pk_all does not list the leaf as a copy, so the verdict read NOT_LISTED.
- Rerun with each row's own `// Leaf:` (the `??0` constructor): **5 NOHOME_EQ, 112 NOHOME_NEQ**. All 117 are still rtti_identified at the tip.
- The 5 EQ, with vtgate2 on the emitter object (VTG_EXTRA = the five `??_G` selves):
  - 0x0098C390 `??_GCShaderConstantRange@@UAEPAXI@Z` (emitter 0x00987D50): GATE2 OK. Thin-row candidate.
  - 0x00BDF740 `??_GCLocalDetailObjectCollectionType@@UAEPAXI@Z` (emitter 0x00BDD6B0): GATE2 OK. Thin-row candidate.
  - 0x00A62F90 `??_GCMovableResourceMemoryPool@@UAEPAXI@Z` (0x00A62E20): slot 2 BAD. The table still spells 0x00A62F70 with the free stand-in
    `?CMovableResourceMemoryPool_CanMoveResource@@YG_NPAUIMovableResource@@J@Z`; the emitter names `?CanMoveResource@CMovableResourceMemoryPool@@MAE_NPAXJ@Z`.
  - 0x00B8B600 `??_GCEnginePrimitiveRenderUtil@@UAEPAXI@Z` (0x00B8B5E0): the retail vftable is ambiguous (0x00CC076C / 0x012A3BD0).
  - 0x00BB1DF0 `??_GCParticleSimulationRenderData@@UAEPAXI@Z` (0x00BB1DB0): the emitted table is one slot short of the RTTI manifest.
- The 2 clean candidates are under the five-move floor alone. Fold them into the next thin-row kit, or into a kit with 0x00A62F70's respell.
  The 112 NEQ need emitter ports (E1 route: parents / verdicts).
