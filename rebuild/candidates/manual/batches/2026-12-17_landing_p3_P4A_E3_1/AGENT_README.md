# PLAN5 kit P4A_E3_1: ten RTTI vftable members leave their stand-in models for the engine-header classes, 10 tracker moves

PLAN5 agent A, round 19 (2026-12-17). E3 (rtti_emit_member): each row's local stand-in class, or free function, becomes the real
member definition on its `engine/<Class>.h` class, with the header's existing retail opt-ins (no header change). The leaf COMDAT is byte- and
relocation-equal to HEAD's stand-in (lane cmpc: BYTES EQ, no new undefined symbols), so LEAFEQ runs old self -> PDB name.

- **Queue subject:** `land: P4A_E3_1, ten RTTI vftable members are defined on their engine-header classes under their PDB names, 10 tracker moves (PLAN5 kit P4A_E3_1)`
- **Body:** `Rows 0x004DF477 / 0x004DF47B (CObstacleNavigatorExternalInterface::GetNavigatorObstacles const / non-const: DummyAgentList), 0x006B7310 / 0x006B7330 / 0x006B7340 (CEnvironment::PeekWindDirection / PeekSunVector / PeekMoonVector: GameTickState fields, the opt-ins of the landed PeekWindSpeed 0x006B7320), 0x00987EE0 (CPixelShader::CountReferences: Data->ReferenceCount), 0x00A19B00 (CNavigatorFlyer::GetCurrentDestination: DestinationPos, FABLE_RETAIL_CNAVIGATORFLYER), 0x00B38810 / 0x00B38820 (CEnginePrimitiveManager::RenderPrimitiveToShadowBuffer / PreloadPrimitive) and 0x00BB18D0 (CEnginePrimitiveManager2DSprites::RenderPrimitive) drop their local stand-in classes and define the member under its PDB name. No table line changes; RESIDUAL_OK covers 0x00CA8090, which reuses the old 0x00B38810 stand-in name as its own Leaf. T3_ADD: 0x009D50F0 (landed rows 0x00BE8E60 / 0x00BFBD80 already define CMovableResource::CanRelocateData pick-any).`

Gated on 1a35b27ec0; the last line of `logs/land_check.log` is `KIT_P4A_E3_1_GATES_PASS` (run g3).

## Tracker moves: 10 (all rtti_identified -> agree_pdb)
0x004DF477, 0x004DF47B, 0x006B7310, 0x006B7330, 0x006B7340, 0x00987EE0, 0x00A19B00, 0x00B38810, 0x00B38820, 0x00BB18D0 (names in DECISIONS.tsv).

## Gate history
- g1: stopped at the step-3b census, on the 0x00CA8090 regex hit (answered in RESIDUAL_OK).
- g2: stopped at the step-6b strong-definition clash on 0x009D50F0, which went to T3.
- g3: PASS.

## LEFT
- CIEngine unit (0x00B23380 ClipSphere / 0x00B23390 ClipBox, both BYTES EQ in the lane) waits for 0x00B232D0 Initialise. That row needs `CInitBaseClass::Initialise` (IAE, 0x0099A350) declared in engine/CInitBaseClass.h, so the three go in one kit.
- 0x00739A50 / 0x008E4540: sources written ($S/p4a/e3t/new2). The lane compile timed out at 150 s while two gates were running; rerun it.
- The rest of E3 (82 records that are not t3): forwarders (0x00900216, 0x009FF580, 0x00A17590, 0x00A39DC0 need the jump target's name), state-block Set (0x00A5EE40 / 0x00A632F0: the opaque State must become fields), the Def Transfer / Copy family and others.
