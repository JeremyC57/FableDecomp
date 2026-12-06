# runs/modeunits2 (agent BEH2, 2026-12-06): 3 NCreatureMode ctor respells from BEH's 8 hold-out units

land_scripted run dir, 3 rows, each its own unit. Each landed mode ctor is re-authored as `NCreatureMode::CModeX::CModeX(CThing&)`, the PDB spelling
`??0CModeX@NCreatureMode@@QAE@AAVCThing@@@Z` (Ego_r.pdb + FableWin.pdb; user-declared in both type records, R1_CTOR_FLAGS.tsv), on the shared headers, in
the form of the landed modeunits rows (0x00741040 FillJug, 0x00741730 ChargeForcePush). Their Alloc rows are in `batches/b15` (3 RELOCATION_MATCH strict,
RELOCSYM = operator new + the new ctor spelling); UNITS.tsv names the Alloc row of each ctor.

| row | old self | new self | base (call) | notes |
|---|---|---|---|---|
| 0x007413C0 CModeDrained | `??0CModeDrained@NCreatureMode@@QAE@PAVCThing@@@Z` | `..@@QAE@AAVCThing@@@Z` | engine/CModeStandBase.h (0x00861E00) | + engine/CIntelligentPointer.h, engine/CThing.h (PDrainer(0) converts CThing* through CBaseObject) |
| 0x0073FC10 CModeCarryingPlateStand | `??0CModeCarryingPlateStand@@QAE@PAVCThing@@@Z` | namespaced, `CThing&` | row-declared CModeCarryingStandBase (FableWin ctor, inline; no header) on engine/CModeStandBase.h | VC7.1 drops the base's dead vptr store (bytes = retail, no ??_7CModeCarryingStandBase store) |
| 0x0073FF70 CModeSitFloor | `??0CModeSitFloor@@QAE@PAVCThing@@@Z` | namespaced, `CThing&` | row-declared CModeSitBase (as landed 0x00742750) with its out-of-line ctor 0x008D7CA0 and virtual dtor 0x008D71D0 | the dtor declaration removes a gained NEQ ??1CModeSitBase copy |

- TABLE_CHANGES.tsv: 1 replace (CarryingPlateStand vftable, namespaced). HAND_TABLE_CHANGES.tsv: 1 rewitness (`??_7CModeSitFloor@@6B@` to 0x008AC3C0,
  which still emits it). Drained: none (its vftable line is already namespaced). No table line names any of the three ctors (no landed caller).
- relabel.tsv: 0x0073FC10 module CModeCarryingPlateStand -> NCreatureMode::CModeCarryingPlateStand. DESCRIPTIVE_REMOVE.tsv: 0x0073FC10, 0x0073FF70.
- Edited tests in tests/ (`Th&` / `CThing&` instead of `*`).
- Old-spelling census (evidence/census_syms.tsv): 116 landed rows that name any of the 8 hold-out classes, compiled at HEAD; no object outside the run
  references or defines the three old ctor spellings.
- land_check pre: PASS (evidence/land_check_pre.txt).

## Held (HELD_UNITS.tsv; RULINGS_NEEDED.tsv)
- 0x00743BE0 IceTrollGroundSmashIcicleAssault and 0x008D7E60 JackOfBladesFlash: the landed destructor rows 0x00743FE0 / 0x008E3720 already DEFINE the PDB ctor
  spelling `??0CModeX@NCreatureMode@@QAE@AAVCThing@@@Z` as their vftable-emission harness (body not graded). A respelled ctor row would be a second definer
  (definer link: new duplicate). Needs a ruling on the harness (e.g. move those rows' harness elsewhere) before the units can land. JackOfBladesFlash also has
  the binder 0x008C0C00 (binds the global `??0CModeJackOfBladesFlash@@QAE@PAVCThing@@@Z` -> 0x008D7E60) and its SetTarget / CCountedPointer spellings.
- 0x00741DB0 Intangible and 0x007437C0 DragonFlying call 0x0073EAC0 (CTCCreatureModeManager::CModeBase, T3 nf298, the CModeBase port); 0x00744040 HoverNormal
  calls 0x008EAC40, whose landed self is `??0CModeHoverBase@NCreatureMode@@QAE@PAVCThing@@@Z` (PDB: `..@@QAE@AAVCThing@@@Z`). Base owners first.
