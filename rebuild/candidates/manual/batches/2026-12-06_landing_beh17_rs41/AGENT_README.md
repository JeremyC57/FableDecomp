# runs/rs41 (agent BEH17): CThing slot 41 OnCollision, the 7-row closure as one unit (6 rows here; 0x004CC000 landed in rsBC / rsBD)
Every self flips to its Ego_r + FableWin PDB spelling (the virtual override of CThing vftable slot 41). Identity (second source): retail
RTTI vftables, slot 41 of CThing 0x01239ABC = 0x004C8DA0, CThingGameObject 0x01244F7C = 0x00839080, CThingObject 0x01264DCC = 0x007037D0,
CThingCreatureBase 0x0125AC0C = 0x00667310, CThingPlayerCreature 0x012457FC = 0x006AD580, CThingAICreature 0x0127293C = 0x00832840
(tools/slot41.py). Closure at HEAD: the 5 reloc_bindings lines of the old QAE spellings are all witnessed inside this unit (TABLE_CHANGES
replaces each; plus the callee 0x007C81F0 of 0x00667310 moves from the made-up pointer spelling to its PDB spelling). The unit cannot be
split: each row's base call binds the next row's self.

| row | old self | new self |
|---|---|---|
| 004c8da0 | ?OnCollision@CThing@@QAEXJJJPAV1@@Z | ?OnCollision@CThing@@UAEXW4ECollideType@@ABVC3DVector@@1PAV1@@Z |
| 00839080 | ...CThingGameObject@@QAE...ABV... | ?OnCollision@CThingGameObject@@UAEXW4ECollideType@@ABVC3DVector@@1PAVCThing@@@Z |
| 007037d0 | ...CThingObject@@QAE...ABV... | ?OnCollision@CThingObject@@MAEXW4ECollideType@@ABVC3DVector@@1PAVCThing@@@Z (protected) |
| 00667310 | ...CThingCreatureBase@@QAE...PAV... | ?OnCollision@CThingCreatureBase@@UAEXW4ECollideType@@ABVC3DVector@@1PAVCThing@@@Z |
| 006ad580 | ...CThingPlayerCreature@@QAE...ABV... | ?OnCollision@CThingPlayerCreature@@UAEXW4ECollideType@@ABVC3DVector@@1PAVCThing@@@Z |
| 00832840 | ...CThingAICreature@@QAE...PAV... | ?OnCollision@CThingAICreature@@UAEXW4ECollideType@@ABVC3DVector@@1PAVCThing@@@Z |

## Ports (R522-7: every local CThing-family model had no vptr or a made-up one -> a port onto the shared headers)
- Headers (HEADERS/, add-only, each a new #ifdef block, no removed line; macros defined nowhere in the tree):
  engine/CThingGameObject.h `FABLE_RETAIL_CTHINGGAMEOBJECT_ONCOLLISION`, engine/CThingObject.h `FABLE_RETAIL_CTHINGOBJECT_ONCOLLISION`
  (protected), engine/CThingCreatureBase.h `FABLE_RETAIL_CTHINGCREATUREBASE_ONCOLLISION`, engine/CThingAICreature.h
  `FABLE_RETAIL_CTHINGAICREATURE_ONCOLLISION`, engine/CThingPlayerCreature.h `FABLE_RETAIL_CTHINGPLAYERCREATURE_ONCOLLISION` (each the
  override declaration; need FABLE_RETAIL_CTHING_ORIGINAL_VTABLE), engine/CThingManager.h `FABLE_RETAIL_CTHINGMANAGER_ADDTOUPDATELIST`
  (?AddToUpdateList@CThingManager@@QAEXAAVCThing@@@Z, both PDBs, landed 0x0051EC50), and engine/CTCBattleCharge.h = run rsBD's file
  (identical; 0x004C8DA0 uses its SetThingCollisionPtr opt-in, so land rsBD first or with this run).
- Component classes moved onto shared headers where the header declares what the row calls: CTCBattleCharge, NThingShot::CTCShotDefinitionBase
  (slot 28 via _ONHITBYMELEE), CTCCarryable (_ISCARRIED), CTCPhysicsBase (IsMoving), CTCCreatureModeManager, CCombatAction_GenericStrikeResponseKnockdown
  (_IMPLICIT_DTOR), CTCHitOnCollision, CWorld. Kept local (as HEAD; strict headers warn, graded non-strict as HEAD):
  CTCAssassinRush (header has no SetThingCollisionPtr: HEADER_REQUESTS), CTCDParticleEmitter (only the heavy _FULL form declares Create),
  CTCPerceiveThing (its header defines SetAsDirectlyAwareOfPerceivedThing inline; retail calls 0x007449B0), and CTCDExperienceOrb /
  CTCHeroExperience / CTCCoopSpirit / CPlayer in 0x006AD580 (kept local as at HEAD; moving them was not attempted).
- Made-up names removed: 0x007037D0's slot-54 `IsBreakable` is CThingPhysical::IsFragile (the header's slot 54; CThingObject slot 54 =
  0x00703000); its "BreakOnAnyCollision / PBreakBlocker / DoesNotBreakObjects" stand-ins are CTCCarryable ForceFragility / IsCarried()
  (PCarryingTC) and CTCPhysicsBase Moving (Ego_r); component 0x2A in 0x00839080 is TCI_ROTATE; 0x006AD580's inline helper members
  CollectExperienceOrb / GetCoopSpirit are written in place. 0x006AD580 keeps HEAD's in-TU noinline GetTCDriver<CTCDExperienceOrb>
  specialisation (the COMDAT copy of landed 0x006AE5C0, pk EQ): with the declaration alone VC7.1 homes the orb local in another dead
  argument slot ([esp+20h] not [esp+14h]), a 2-byte DIFF.
## Gates
- vland (logs/vland_new.log): 6 / 6 RELOCATION_MATCH PASS, strict leaf (non-strict headers: the local component stand-ins above, as HEAD).
- pk_all (PK_new.tsv): 0 new NEQ. 007037D0's one NEQ ??$GetSubDef@VCCarryableDef@@... is HEAD's (same NEQ in the HEAD object;
  the agentNF25b _GETSUBDEF_NOINLINE copy). vtgate2 GATE2 OK x6 (logs/vtgate2.txt).
- hdrcheck2 ($A/logs/hdrcheck2_rs41.txt): every changed header default=same and every pre-existing macro =same; the new macros DIFF or
  same (inert outside the retail branch). Includer proof: each diff lies wholly inside a new #ifdef whose macro no file defines.
- trksim = EXPECTED_MOVES (7 moves to agree_pdb incl. the unlanded 0x007C81F0); multi-target 22 -> 22.
- Witness lines checked (HEAD v new objects, tools/relocdiff.py): every relocation symbol that changed is one TABLE_CHANGES replace line
  (5 slot-41 spellings + CTCHitOnCollision); every other leaf relocation symbol is unchanged (GetPlayerManager IAE, SetCurrentAction,
  GetCurrentMode, the knockdown ctor / dtors, Kill, GetPos, AddToUpdateList ...). Every reloc_bindings line these rows witness is still
  referenced by the new object or replaced by TABLE_CHANGES (12 lines: 6 REF, 6 REPLACED).
- 0x00839080 and 0x00667310 graded with no header WARN; the HEAD tests are unchanged (self-contained) and PASS.
