# Kit P4B_R20B (respell_batch.py): D5b `CCountedPointer<>`, 22 unreferenced `~CCountedPointer<T>` copies take their FableWin.pdb T (4 single-T count-equal, 4 pinned, 14 placement guesses)

Agent B, PLAN5 round 20 (coordinator ruling on the D5b pilot: (a) singles + (b) pinned + (c) count-equal k-in-k gaps as placement guesses,
then stop the CCountedPointer dtors). Unit D5b_template_placeholder_arg (assign/b, group `CCountedPointer<>`). Scope `$S/p4b/r20/scope20.py`
(scope20.tsv / pin20.tsv / gaps20.tsv), plan `r20/mkplanb.py`, generator `r20/gen20b.py`, kit inputs `r20/b/mk20b.py`, build `r20/b/build20b.sh`.
Every row was in `naming_status --out` OPEN.tsv at the tip before building.

## Rows
Each `template CCountedPointer<CUnprovenPointee_<addr>>::~CCountedPointer();` becomes the explicit instantiation over its real pointee
(forward declaration; namespace form for the N* namespaces; `CTCAppearanceMorphBase::CMeshMorphSet` not taken, see LEFT). The 53-byte
body is T-independent. No retail caller (E8/E9 scan: 5 of 660 D5b CCountedPointer addresses are called, none of these); no absolute reference.
- **(a) single T, count-equal (one PDB, P4B_R13A kind), 4 -> agree_pdb:** the TU (agree_pdb anchors of one FableWin module on both sides)
  holds exactly one placeholder copy and the module lists exactly one unplaced ~CCountedPointer<T>:
  0x00403CB0 CAProgressDisplay (main), 0x006FAD10 NAnimationEvents::CManager (animation_event_manager), 0x009F0990 CCodeSectionManager (lib_code_section_manager),
  0x00AE4C90 CParticleSimulationRenderData (lib_particle_simulation; its anchor gap pins it too).
- **(b) pinned (round-15 ruling 2), 4 -> agree_pdb:** the copy is the only one in the gap between its TU's two nearest proven anchors, and
  exactly one unplaced candidate ordinal lies between those anchors' FableWin ordinals: 0x00718900 NTCScriptedControl::CScriptConversation
  (count-equal 2/2), 0x00447D50 `const CInputTypeBase` (module 1 T / retail 2 copies), 0x006EEC90 CCombatSequenceBase (1 / 3),
  0x00A29BC0 C3DAnimation2 (lib_mesh_data_bank 23 / 26; the following anchor 0x00A29C50 is its own Reset).
- **(c) placement guesses -> agree_descriptive (rebuild/oracles/placement_guesses.tsv, 14 lines, basis module-order):** gaps between two
  proven anchors holding k copies with exactly k unplaced candidates between the anchors' ordinals (count-equal gap of k in FableWin module
  order; that order disagrees with retail in 3 of 19 modules on the 96 placed copies, and none of these gaps is in those 3 modules,
  main_game_component / thing_creature_base / engine_landscape_map). Copy i of k takes candidate i:
  lib_system_manager 0x009A6EA0 / 0x009A6F50 / 0x009A6F90 = CDebugManager / CInputManager / CDisplayManager;
  lib_mesh_data_bank 0x00A29870 / 0x00A298B0 / 0x00A298F0 / 0x00A29980 = C3DQuadricBasedMeshOptimiser / C3DMeshStripifier /
  CPushBufferBuildInfo / C3DMesh2; lib_nav_quad_tree 0x00A7C9A0 / 0x00A7CB90 = CNavRegionConnection / CNavConnectorNode;
  engine_surface_composition_manager 0x00B2E390 / 0x00B2E870 = CGraphicBankStateBlock / CCompositeSurfaceCache;
  engine_primitive_renderer 0x00B37B10 / 0x00B37B50 / 0x00B37C00 = CEnginePrimitiveManagerGameMeshes /
  CEnginePrimitiveOcclusionGroupManager / CEnginePrimitiveGroupManager (the three P4B_R20A left).
- Each row source names its module, anchors, ordinals and kind (Identity lines). DECISIONS.tsv: 22 lines, basis empty (PDB name; the
  guesses' evidence starts `placement:module-order;` as P4B_R17A), decisions_check --pending --rows: all pass. RESERVED / SHARED_ROWS /
  pending kits: none of the 22 listed.
- Catalog / oracle: CATALOG_EDITS `Module` -> `CCountedPointer<T>`, ORACLE_EDITS `name` -> `CCountedPointer<T>::~CCountedPointer`.
  The build's own tracker check predates them (FINDINGS.tsv emptied); EXPECTED_MOVES is the kit dry run.
- Staged outside the row sources: `rebuild/oracles/placement_guesses.tsv` (replace) = HEAD's file plus the 14 lines. Other pending kits that
  replace it (P4B_R13A / R14A / R16A / R17A / R18A) are landed; their lines are in HEAD's copy.

## Tracker moves: EXPECTED_MOVES.tsv
22: 8 standin -> agree_pdb, 14 standin -> agree_descriptive (dry run, DRYREC = the 22 rows; gain_spelling 0).

## LEFT (no T3 line)
- 0x00641E70 CTCLight::CLightInfo: engine/CTCLight.h compile exceeds 150 s (ruling: nested T rides only if the header compiles quickly).
- 0x00834DA0 CThingAICreature::CRelationshipsInit: the nested class is not declared in the header's default branch (C2039 with
  FABLE_RETAIL_CTHINGAICREATURE_LEVELSCRIPT); needs a header opt-in.
- 0x0071EE70 (CTCAppearanceMorphBase::CMeshMorphSet) and 0x004D76B8 (NEntityEvents::CEventBase): RESERVED for Codex (decisions_check LANE).
- 0x007E7130 (single-T CScriptGameResourceObjectScriptedThingBase): first gate run stopped at 6b: landed 0x00CBFB7D defines and calls
  a DIFFERENT pick-any ~CCountedPointer<CScriptGameResourceObjectScriptedThingBase> (the header's specialization: the retail dtor of that T
  is the 66-byte Validate form, so this 53-byte copy is likely another T). Taken out (`logs/gate_run1_fail6b.log`).
- 0x009D19A0 / 0x009D1F50: both pin to CBankStateBlock (conflict).
- 0x006126A0 (pin to a std::vector T), the other count-not-equal and TU-undecided copies: see FINDINGS.md (the stop of this family).

## Gate
Gated at 00eca3837c (`$S/gate_slot.sh bash gate20.sh P4B_R20B OUT`): `KIT_P4B_R20B_GATES_PASS` (412 s; log `logs/gate.log`).
- Step 4: 22 / 22 MATCH or RELOCATION_MATCH with PASS (strict). Step 5: pk_all NEQ 0.
- Step 6b: 22 new selves; 115 landed objects define one, 112 identical pick-any copies, 0 T3 debt; 3 pre-existing outside copies listed
  (`logs/OUTSIDE_COPIES.txt`: 0x00717950 for CScriptConversation, 0x00A24A80 / 0x00A256F0 for C3DMesh2, DIFFERENT from the home, HEAD's,
  unreferenced). Step 7b: LNK2005 / LNK1169 0. Step 8: moves 22 = EXPECTED_MOVES 22; 0 spelling gains. No T3 lines.

## Landing
- **Queue subject:** `land: D5b CCountedPointer<>: 23 more unreferenced ~CCountedPointer<T> copies take their FableWin.pdb pointee (8 single-T or pinned, 14 count-equal-gap placement guesses), 22 tracker moves (PLAN5 kit P4B_R20B)`
- **Body:** `Single-T TUs are count-equal (one placeholder copy, one unplaced T in the module); pinned copies are the only copy between two proven anchors with one candidate ordinal between them; the 14 placement guesses fill count-equal gaps in FableWin module order and are recorded in placement_guesses.tsv. The explicit instantiation changes only its pointee (object-equal under the rename map). This closes the D5b CCountedPointer dtor route: the remaining copies have no T two sources tie to them and stay documented stand-ins.`
