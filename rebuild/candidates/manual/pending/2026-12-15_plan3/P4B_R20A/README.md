# Kit P4B_R20A (respell_batch.py): D5b `CCountedPointer<>` pilot, 24 unreferenced `~CCountedPointer<T>` copies of the two primitive-renderer TUs take their FableWin.pdb T

Agent B, PLAN5 round 20 (brief work order item 1, the D5b pilot). Unit D5b_template_placeholder_arg (assign/b, group `CCountedPointer<>`,
kind identify_template_argument). Scope / pin tools: `$S/p4b/r20/scope20.py` (writes scope20.tsv, pin20.tsv), generator `r20/gen20.py`,
kit inputs `r20/a/mk20a.py`, build `r20/a/build20a.sh`.

## Rows and evidence
24 rows, each `template CCountedPointer<CUnprovenPointee_<addr>>::~CCountedPointer();` becomes the same explicit instantiation over its
real pointee T (forward-declared global class; the 53-byte body is T-independent, so no T header is included):
- 0x00B37430 .. 0x00B382E0 (20 copies, Debug\Engine_Primitive_Renderer.obj): CEnginePrimitiveManagerStaticMeshes, ...AnimatedMeshes,
  ...RepeatedStaticMeshes, ...RepeatedZSprites, ...Sprites, ...FlareSprites, ...WeaponTrails, ...SpriteTrails, ...Lines, ...Text,
  CEnginePrimitiveChangerManager, CEngineClothRenderer, CEnginePrimitiveManagerParticleLineGroup, ...ParticleMeshGroup,
  ...ParticleSpriteGroup, ...ParticleSpriteTrailGroup, ...ParticleGroup, ...Decal, ...ParticleDecalGroup, ...WeatherMask.
- 0x00B4B3D0 / 0x00B4B480 / 0x00B4B530 / 0x00B4B5E0 (Debug\Engine_Primitive_Renderer_2D.obj): CEnginePrimitiveManager2DAnimatedMeshes,
  CEnginePrimitiveManager2DSprites, CEnginePrimitive2DViewportManager, CEnginePrimitiveManager2DParticleGroup.

Evidence (round-15 ruling 2 kind; one PDB, owner rule 2026-11-30, no descriptive line):
- No retail caller: a retail E8/E9 scan finds callers for only 5 of the 660 D5b `CCountedPointer<>` addresses (all from 0x00A8B990), none here;
  no absolute reference. The caller route of the brief is empty for this family; the copies are unreferenced COMDATs.
- TU: each copy lies between agree_pdb anchors whose PDB spelling FableWin.pdb lists in one module only, both in the same module.
- Pin: between the nearest proven anchor before the copy and the nearest after it (each the agree_pdb `CCountedPointer<T'>::Reset` row,
  or 0x00B36CE0 `CEnginePrimitiveRendererSharedData` ctor for the first), the retail gap holds exactly this one copy, and exactly one
  `~CCountedPointer<T>` of the module whose T has no placed retail copy lies between the two anchors' FableWin ordinals. In every gap the
  following anchor is `Reset` of that same T (FableWin lists dtor then Reset for each T; retail keeps that pair order).
- Count: Engine_Primitive_Renderer lists 23 such Ts and retail holds 23 placeholder copies (count-equal); 20 are pinned (the other 3,
  0x00B37B10 / 0x00B37B50 / 0x00B37C00, share one anchor gap: LEFT). Engine_Primitive_Renderer_2D lists 6 Ts against 10 placeholder copies;
  the 4 copies taken are each pinned to their own Reset gap like the first TU; the other 6 are LEFT.
- Each row source names its module, anchors and ordinals (Identity lines). DECISIONS.tsv (basis empty, PDB name); decisions_check: all pass.
- Catalog / oracle: CATALOG_EDITS `Module` `_global` -> `CCountedPointer<T>`; ORACLE_EDITS `name` -> `CCountedPointer<T>::~CCountedPointer`
  (as P4B_R13A). Without them the tracker reads catalog_standin (the build's own tracker check, which runs before these edits; FINDINGS.tsv
  emptied); the kit dry run with them applied gives exactly EXPECTED_MOVES.

## Tracker moves: EXPECTED_MOVES.tsv
24 standin -> agree_pdb (dry run `$S/p4b/dry20.sh`, DRYREC = the 24 rows; gain_spelling 0, no other address moves).

## LEFT (no T3 line)
- 0x00B37B10, 0x00B37B50, 0x00B37C00: count-equal TU, but the three share one anchor gap (order would be a placement guess).
- 0x00B4B070, 0x00B4B0B0, 0x00B4B0F0, 0x00B4B130, 0x00B4B170, 0x00B4B320: renderer_2d copies in one gap, module lists fewer Ts than retail holds.
- The rest of D5b: see the hand-off message (scope table).

## Gate
Gated at d7291dd596 (`$S/gate_slot.sh bash gate20.sh P4B_R20A OUT`): `KIT_P4B_R20A_GATES_PASS` (401 s; log `logs/gate.log`).
- Step 4: 24 / 24 MATCH or RELOCATION_MATCH with PASS (strict headers + strict leaf). Step 5: pk_all NEQ 0.
- Step 6b: 24 new selves; 49 landed objects define one of them, all 49 identical pick-any copies; 0 T3 debt; 0 outside copies.
- Step 7b: owner link LNK2005 / LNK1169 0. Step 8: moves 24 = EXPECTED_MOVES 24; 0 spelling gains outside it. No T3 lines added or fixed.

## Landing
- **Queue subject:** `land: D5b CCountedPointer<> pilot: 24 unreferenced ~CCountedPointer<T> copies of the primitive-renderer TUs take their FableWin.pdb pointee, 24 tracker moves (PLAN5 kit P4B_R20A)`
- **Body:** `Each copy is the only one in its gap between two proven anchors of its TU (the agree_pdb CCountedPointer<T>::Reset rows), and FableWin.pdb's module stream lists exactly one ~CCountedPointer<T> between those anchors' ordinals, the dtor of the following Reset's own T. The explicit instantiation is unchanged apart from the pointee (object-equal under the rename map).`
