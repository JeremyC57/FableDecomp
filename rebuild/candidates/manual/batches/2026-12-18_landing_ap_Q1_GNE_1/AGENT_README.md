# Kit Q1_GNE_1: six CGroundNavigatorExternalInterface virtuals move onto the shared headers under their PDB names, reading the creature's navigation component through CThing::PeekTC / GetTC

PLAN7 producer Q1 (lane A), unit class:CGroundNavigatorExternalInterface (queue/Q1.tsv line 3, 11 records). The hport first pass ported 0 of
the 9 portable rows (compile: the row-local std::pair / component-map models clash with the shared STL headers; 006cda00 parameter_count) and
refused 2 as held (006cd970, 006ce650). This kit is the hand port. Proven and assembled by `respell_batch.py prep / build --hand --headers`
(`logs/Q1_GNE_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`). Built at b6d0e0cc50: 6 rows proven (leaf equal to HEAD under the renames), 7 renames,
6 self respells, 7 table lines, 0 lines left; predicted moves 6, tracker check matches. Every row is RELOCATION_MATCH v retail (IsDead MATCH).
Gated at b6d0e0cc50: KIT_Q1_GNE_1_GATES_PASS in 116 s (logs/gate_Q1_GNE_1.log).

## Rows (6 self respells; Ego_r.pdb + FableWin.pdb spellings, retail vftable 0x0125EC9C slots)
- 0x006CD7B0 GetPNavigatorObstacles (slot 13): `if (Creature->GetTC(TCI_NAVIGATION, &navigation)) return &navigation->GetAgents(); return 0;`
- 0x006CDC20 GetNavigatorObstacles (slot 11) / 0x006CDBD0 GetNavigatorObstacles const (slot 12): GetTC / PeekTC, then GetAgents()
  (the component pointer stays unset on the absent path, as retail reads the dead key word).
- 0x006CDD00 GetProximityForDirectApproach (slot 15): PeekTC, then GetProximityForDirectApproach().
- 0x006CDC70 GetPThingToNotAvoid (slot 14): PeekTC, GetPThingToNotAvoid() (CIntelligentPointer::Get, GetPItem 0x00A01B50), the other thing's
  PeekTC into a null-initialised pointer, then GetSteeringAgent().
- 0x006CDB20 IsDead (slot 21): `unsigned char alive = Creature != 0 && !Creature->IsDead(); return !alive;` (retail materialises the alive byte;
  the made-up IsAlive helper of HEAD is gone, which answers nf322's KEEP_ALIAS note).
CThing::GetTC / PeekTC are the FABLE_RETAIL_CTHING_GETTC_EXPANDED bodies (LowerBound 0x0040F020 / 0x004365B0 out of line). HAND.tsv maps
006cdc20's row-local ?LowerBound@CTCMap_Retail@@ to the CVectorMap spelling at 0x0040F020; that stand-in table line is deleted (its only binder).

## Header (one guarded add-only opt-in; no layout change)
engine/CTCCreatureNavigation.h, FABLE_RETAIL_CTCCREATURENAVIGATION_ACCESSORS inside the existing FABLE_RETAIL_CTCCREATURENAVIGATION_FRAMEUPDATE
block: the FableWin.pdb public inline accessors GetAgents() / GetAgents() const (+0x40), GetProximityForDirectApproach() const (+0x58);
under FABLE_RETAIL_GROUP_ACTION_NAVIGATION and not FABLE_RETAIL_GROUND_AVOIDANCE_PASS32, GetPThingToNotAvoid() const (the same body as the
PASS32 opt-in, which pulls the C3DVector Normalise chain); under FABLE_RETAIL_CNAVIGATORBASE, GetSteeringAgent() const (PNavigator->SteeringAgent;
FableWin ?GetSteeringAgent@CTCCreatureNavigation@@QBEPBVCSteeringAgent@@XZ, whose inline callee ?GetSteeringAgent@CNavigatorBase@@ is not
declared in engine/CNavigatorBase.h). `--headers`: 120 includers checked, 6 differ (the kit's own rows).

## Behaviour tests
The six tests are self-contained host models (no row symbol linked); unchanged.

## T3 changes (T3_CHANGES.tsv; match by source + address, the line numbers are hints at b6d0e0cc50)
Strike nf319 (0x006CDB20, 0x006CDD00), nf320 (0x006CDBD0, 0x006CDC20, 0x006CDC70), nf322 (all five), nF325 (all five).

**Reservation check.** `reserved.py`: the 6 rows and 0x0040F020 / 0x004365B0 / 0x00A01B50 free.

## Not in this kit
0x006CDA00 GetNavigationLevelAt, 0x006CDA50 PeekNavigatorOrientation, 0x006CDAE0 PeekNavigatorMaxSpeed: their creature / physics-body
virtual callees (creature slot 79, physics body slot 70) have no name in any PDB set or header; left for a class unit that names them.
0x006CD970 FindPosZAt and 0x006CE650 Clone: T3 held.

## Moves (6, EXPECTED_MOVES.tsv)
006cd7b0, 006cdb20, 006cdbd0, 006cdc20, 006cdc70, 006cdd00 rtti_identified -> agree_pdb.

## Landing
- Queue subject: `land: Q1_GNE_1, six CGroundNavigatorExternalInterface virtuals move onto the shared headers under their PDB names, 6 rows, 6 tracker moves (PLAN7 kit Q1_GNE_1)`
- Body: `Hand header port of class:CGroundNavigatorExternalInterface after the hport first pass (0 of 9). GetPNavigatorObstacles, both GetNavigatorObstacles, GetProximityForDirectApproach, GetPThingToNotAvoid and IsDead take their Ego_r.pdb / FableWin.pdb spellings as the VIRTUAL_MODEL slots and read the creature's navigation component through CThing::PeekTC / GetTC and the FableWin inline accessors of CTCCreatureNavigation (one guarded opt-in), in place of the row-local creature, component-map and navigation models. Each row is leaf equal to HEAD under the renames and matches retail; T3 nf319, nf320, nf322 and nF325 lines for these rows close.`
