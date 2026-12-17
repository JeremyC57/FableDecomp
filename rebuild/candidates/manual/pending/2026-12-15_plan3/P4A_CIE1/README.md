# PLAN5 kit P4A_CIE1: the CIEngine unit and three riders, base Initialise declared on engine/CInitBaseClass.h

PLAN5 agent A, round 20 (2026-12-17). The CIEngine unit (E3 rtti_emit_member): CIEngine::Initialise 0x00B232D0, ClipSphere 0x00B23380 and
ClipBox 0x00B23390 leave their stand-in models and define the members on engine/CIEngine.h (FABLE_RETAIL_CIENGINE). Initialise calls the
protected, non-virtual base `CInitBaseClass::Initialise()` (0x0099A350, Ego_r.pdb + FableWin.pdb ?Initialise@CInitBaseClass@@IAE_NXZ), now
declared in engine/CInitBaseClass.h behind a new guarded add-only opt-in FABLE_RETAIL_CINITBASECLASS_INITIALISE (off by default; header
claim granted for this kit). Non-virtual, so no slot and no F1-H1 vftable test. 0x0099A350 itself (lane C record, OWNER_UNITS
class:CInitBaseClass, B3_binder_alias) drops its local CInitBaseClass model for the header: its stand-in binder spelling
(?InitGraphics_0099a350@CFrontendGameComponent_00495610@@QAE_NXZ, witness 0x00B232D0) leaves the table.
Riders: 0x00739A50 / 0x008E4540 (E3, the members on their engine-header classes) and 0x008B85D0 (C7, the ctor respelled to the full PDB
spelling, creature by reference and EUnsheatheWeaponType, with its only binder 0x006EBDD0 respelled in place).

- **Queue subject:** `land: P4A_CIE1, the CIEngine unit and three riders take their PDB names, CInitBaseClass::Initialise declared behind an opt-in, 7 tracker moves (PLAN5 kit P4A_CIE1)`
- **Body:** `Rows 0x00B232D0 / 0x00B23380 / 0x00B23390 (CIEngine::Initialise / ClipSphere / ClipBox) define the members on engine/CIEngine.h; engine/CInitBaseClass.h gains the off-by-default opt-in FABLE_RETAIL_CINITBASECLASS_INITIALISE declaring the protected ?Initialise@CInitBaseClass@@IAE_NXZ (0x0099A350; Ego_r + FableWin), which 0x0099A350 now uses in place of its local model. 0x00739A50 / 0x008E4540 (CCreatureAction_BlockBroken::IsToFaceTargetAtStart, CCreatureAction_IceTrollIcicleAssaultLoop::IsStrikeAction) leave their fastcall stand-ins. 0x008B85D0 takes ??0CCreatureAction_UnsheatheWeapons@@QAE@AAVCThingCreatureBase@@W4EUnsheatheWeaponType@@@Z (Ego_r + FableWin) and its only binder 0x006EBDD0 follows. Every leaf byte- and relocation-equal under the map (LEAFEQ); 4b shows the header's other includers unchanged.`

Gated on 5bf322957d; the last line of `logs/land_check.log` is `KIT_P4A_CIE1_GATES_PASS` (run g4). Step 4b: 2272 includers via 30 headers,
2 differ (kit rows only). Step 8: moves 7 expected 7; no address gains a spelling outside EXPECTED_MOVES.

## Gate history
- g1: step-3b census on the ctor spellings (text hits: other ctors, and the self-contained host test of 0x006EBDD0): RESIDUAL_OK.
- g2/g3: step-4 regrade 6/8: 0x008B85D0 / 0x006EBDD0 keep HEAD's local models (HDR_AS_HEAD.txt) and had no `// Leaf:` line (strict leaf).
- g4: PASS.

## Tracker moves (EXPECTED_MOVES.tsv)
0x00B232D0, 0x00B23380, 0x00B23390, 0x00739A50, 0x008E4540 rtti_identified -> agree_pdb; 0x008B85D0 split_unknown -> agree_pdb;
0x0099A350 split_fixable -> agree_pdb (lane C record riding, coordinator ruling round 20; no DECISIONS line: its self is unchanged).

## Repo files outside FILES.tsv
None (tables through TABLE_CHANGES / SELF_SYMBOLS).

## LEFT
- 0x006EBDD0's own self (?CreatureUnsheathWeapon@CCombatManager@@QAEXPAVCThingCreatureBase@@J@Z) is wrong too: Ego_r.pdb + FableWin.pdb
  ?CreatureUnsheathWeapon@CCombatManager@@QAEXAAVCThingCreatureBase@@W4EUnsheatheWeaponType@@@Z (B6b record, CCombatManager unit); its
  binders 0x00890BA0 / 0x0092B3E0 need respelling with it.
