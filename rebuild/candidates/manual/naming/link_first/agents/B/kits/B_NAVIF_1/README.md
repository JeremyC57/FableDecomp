# B_NAVIF_1: five vtable slots of CGroundNavigatorExternalInterface get their real names

Account B link-first kit (B6), strong copies, wave 2. Built at 267e82ee60. Gated at 3e03a12833. One header edit, a declaration-only opt-in that is off by default.

**Problem.** Five virtual functions of the ground navigator interface are landed under stand-in names, so the vtable of the class cannot bind them in the link.

**Fix.** Each row now defines the member on the shared class (engine/CGroundNavigatorExternalInterface.h, the virtual model). The row-local creature, physics and vector classes are gone.

| Row | Slot | Function | Callee bound by its name |
|---|---|---|---|
| 0x006CD970 | 4 | FindPosZAt(const C3DVector&, bool) const | CThingCreatureBase::GetHeightZBelowAt 0x00666D40, unchanged |
| 0x006CDA00 | 16 | GetNavigationLevelAt(const C3DVector&) const | CThingCreatureBase::GetNavigationLevelAt 0x00661D20 (was Run) |
| 0x006CDA50 | 7 | PeekNavigatorOrientation() const | C2DVector::Normalise 0x00A14540, unchanged; CTCPhysicsBase::GetFacingVector by slot |
| 0x006CDAE0 | 10 | PeekNavigatorMaxSpeed(const C3DVector&) const | CThingCreatureBase::GetMaxWalkingSpeed by slot |
| 0x006CE650 | 24 | Clone() const | the copy constructor 0x006CE670 (was Construct) |

**Names.** All five are in Ego_r.pdb and FableWin.pdb, and the RTTI vtable 0x0125EC9C places them. PeekNavigatorMaxSpeed takes a position or direction vector, not a long: slot 79 of the creature is GetMaxWalkingSpeed(const C3DVector&).

**Header opt-in (new, declaration only).** CGroundNavigatorExternalInterface.h FABLE_RETAIL_CGROUNDNAVIGATOREXTERNALINTERFACE_COPY_CTOR, used by 0x006CE650.

**Proof.** Every edited row grades MATCH or RELOCATION_MATCH, and its graded function equals HEAD's under the respelt names (LEAFEQ.tsv).

**Tests.** The behaviour test of 0x006CD970 called the old free function. It calls the member now; its checks are unchanged.

**Left.** 0x006CD890 (the constructor), 0x006CE710 (the deleting destructor) and 0x006CD7B0 (GetPNavigatorObstacles) are not edited. They follow in B_NAVIF_2 (allowed by A on 2026-12-22).

**Moves.** EXPECTED_MOVES.tsv (7).

## Landing
- Queue subject: `land: five vtable slots of CGroundNavigatorExternalInterface get their real names on the shared class, 7 tracker moves`
- Body: `Link-first (account B, B6, strong copies wave 2, kit B_NAVIF_1): FindPosZAt, GetNavigationLevelAt, PeekNavigatorOrientation, PeekNavigatorMaxSpeed and Clone become members of the shared virtual model; row-local models go. Leaves unchanged; one new declaration-only header opt-in, off by default. Built at 267e82ee60.`
