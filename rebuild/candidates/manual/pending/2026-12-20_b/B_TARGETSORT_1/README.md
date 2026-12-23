# B_TARGETSORT_1: the targeting sorts and augmentation particles use the real comparators and vectors, 50 rows the shared intelligent pointer

Account B link-first kit (B4). Built with `respell_batch.py prep / build` of FullDecomp (hand row edits; `logs/B_TARGETSORT_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at 6e01bf5234. Gated at f25bd056b6. It stands on B_EVENTVEC_QUEST_1 (landed): that kit gave 0x00768210, 0x0076BA70 and 0x0076BAC0 the real vectors, so that their copies of 0x0076BD70 and 0x0076BDD0 equal the homes. Two shared headers get add-only opt-ins, off by default; no compiler flag changes. The kit has two parts with no row in common: **part A**, the sorts and particles (26 rows), and **part B**, the users of CBaseIntelligentPointer (50 rows, planned as B_IPTRCALLS_1).

Homes: 0x007F9E70, 0x007F9F00, 0x007F9660, 0x007F9480, 0x007F9730, 0x0076BD70, 0x0076BDD0, 0x006A31D0, 0x006A3300 (strong at HEAD, pick-any here).

No landed object outside the kit holds a copy under one of these names that differs from its home (outdiff, old and new names).

## 1. What changes

### Part A: sorts and particles

**Problem.** The sort functions of the targeting code expand the comparator, and each row wrote the comparator, the target point and the vectors out itself. One function had several names, and the copies of the comparator's members in the sort rows differed from their homes. The rows now take the classes and the members' bodies from the shared headers.

**Names closed by the whole kit: 22, 5 of them on the original list** (0x0076BD70, 0x0076BDD0, 0x008098B0 and, in part B, 0x0078B230 and 0x00A01B10). The others: 0x006A2E20 0x006A31D0 0x006A3300 0x006A7380 0x00701C90 0x00748D80 0x0076B1E0 0x0076B320 0x007C0690 0x007F4FC0 0x007F9480 0x007F9E70 0x007F9F00 0x00809D60 0x0095E6D0 0x0096F260 and the class table 0x0128B088. Every landed row binds one spelling, and no landed object uses a copy under it that differs from the home.

| Group | Homes |
|---|---|
| CThingCompare_BestForTargeting2 | 0x008098B0 operator()(const CTargetPoint&, const CTargetPoint&), 0x007F9F00 operator()(const CThing*, const CThing*), 0x007F9E70 GetThingCompareMultiplier |
| CVectorCompare_BestForTargeting | 0x007F9480 GetCompareValue (private in both PDBs) |
| std::__destroy_aux | 0x0076BD70 <vector<ParticleAndEndPoints>*>, 0x0076BDD0 <vector<AttackParticleAndEndPoints>*> |
| Callers in 0x007674A0 and 0x007677E0 | 0x0076B1E0, 0x0076B320 |

**Rows of part A (26).** 0x0080AD90 0x0080BAB0 0x0080BD30 0x008098B0 0x007F9E70 0x007F9F00 0x007F9FF0 0x007FA0E0 0x007FA160 0x007FA450 0x007FAA20 0x007FAC80 0x0080AC10 0x00807170 0x00807620 0x00808AA0 0x00807250 0x008082C0 0x0080A140 0x0076BD70 0x0076BDD0 0x007674A0 0x007677E0 0x007F9660 0x007F9480 0x007F9730

**Names of the rows' own functions.** SELF_SYMBOLS.tsv lists the new ones; the old ones are in `logs/HAND.tsv`. The points to look at:

- 0x007F9F00: both PDBs have the member const with two const CThing pointers.
- 0x007F9480: both PDBs have it private.
- 0x0080A140 is __median<CTargetPoint, CThingCompare_BestForTargeting2>. HEAD had it over CThing pointers.
- 0x0080AC10, 0x00807170, 0x00807620, 0x00808AA0, 0x00807250 and 0x008082C0 sort pair<C3DVector, long> with CCompareTargetedPositionsForFirstPersonTargeting, a class in an anonymous namespace. Its mangled name holds a hash of the file, so each row has its own.

**Headers.**

| Header | Opt-in | Users |
|---|---|---|
| engine/CThingCompare_BestForTargeting2.h | FABLE_RETAIL_CTHINGCOMPARE_BESTFORTARGETING2_BODIES: the inline body of GetThingCompareMultiplier | the unit of 0x008098B0, 0x007F9F00, 0x007FA450, 0x007FAA20, 0x007FAC80 |
| the same | FABLE_RETAIL_TARGETING_THING_POINTER_ORDER_BODY: the inline body of operator() over CThing pointers | 0x007F9F00, 0x007FA450, 0x007FAA20, 0x007FAC80 |
| engine/CVectorCompare_BestForTargeting.h | FABLE_RETAIL_CVECTORCOMPARE_BESTFORTARGETING_LENGTH_HELPER: the squared length comes from an inline function, as in the landed 0x007F9660, so the copy of GetCompareValueForPoint has retail's 130 bytes | the rows above, 0x007FA160, 0x007F9660 and the six sort rows of CCompareTargetedPositionsForFirstPersonTargeting |

**Home changes (HOME_CHANGE.tsv).** Five homes are neither template functions nor deleting destructors:

- 0x007F9F00 operator() over CThing pointers: Fable.exe has it inline in 0x007F9FF0, 0x007FA0E0, 0x007FA160, 0x007FA450 and 0x007FAA20, which hold its three callees and never call it (`inline_places.py`: FOUND, all five).
- 0x007F9E70 GetThingCompareMultiplier and 0x007F9660 GetCompareValueForPoint: no inline place, but the PDBs take them from different objects, Ego_r.pdb from tc_targeting_spirit.obj, FableWin.pdb and Ego_d.pdb from tc_targeting_player.obj. A function that stood in two objects was inline in a header.
- 0x007F9480 GetCompareValue: private member of the same class, called by 0x007F9660 only. FableWin.pdb and Ego_d.pdb have it in tc_targeting_player.obj. Ego_r.pdb does not have it; there its caller has 281 bytes against 130 in retail, so the body was expanded in tc_targeting_spirit.obj.

- 0x007F9730, the copy constructor of CThingCompare_BestForTargeting2: compiler-generated in Ego_r.pdb, FableWin.pdb and Ego_d.pdb (method attributes 0x103 in the class's type record). The class of the shared header declares none, so the row takes the one the compiler makes when the comparator goes by value; HEAD had it written out and strong. The sort rows hold it as pick-any copies, which cannot stand beside a strong definition. comdat_cmp of all 29 landed objects that define it, the home among them, against the new home: 29 IDENTICAL.

Every copy of the first four in other rows is IDENTICAL to its home (new-self check).

**0x008098B0 operator() over target points stays strong.** All three PDBs have it in tc_targeting_player.obj. 0x0080AD90 and 0x0080BAB0 match only when the compiler sees its body (declared only, they differ at 429 and 504 bytes), so home and callers are one unit, in retail's order: 0x0080AD90, 0x0080BAB0 and 0x0080BD30 are thin rows of the source of 0x008098B0.

**Emit helpers.** 0x007F9F00 and 0x007F9660 are inline members now. A helper in an anonymous namespace takes the member's address so that the compiler writes it out (scaffolding, marked).

**Thin rows.** 0x007F9E70, 0x0080AD90, 0x0080BAB0 and 0x0080BD30 include the source of 0x008098B0, 0x007F9480 that of 0x007F9660.

**0x007677E0.** A file-local overload of __destroy_aux (marked) replaces the unused copy of 0x0076BD70. Every other copy in the row stays byte for byte as at HEAD.

### Part B: users of CBaseIntelligentPointer

**Problem.** 50 rows wrote the intelligent pointer out themselves, so the members of its base had many names. They use engine/CIntelligentPointer.h as it is now. One name each: 0x00A01B10 the constructor, 0x00A01B50 GetPItem() const, 0x00A01B90 SetPItem(CBaseObject*), 0x00A01C10 the destructor. With this kit 0x00A01B10 has one name everywhere. 0x00A01B50 keeps second names from rows outside the kit. No header changes for this part.

**Two callees with their real names.** 0x008C0900 and 0x008F3100 call CDefinitionManager::GetDef<CThingShotDef> 0x0078B230 and NThingShot::CTCShotDefinitionBase::Init 0x007C0690 by the names of the shared headers. Before, both rows bound invented signatures, and their copies of GetDef and of CDefClassBase::GetSubDef<CWeaponDef> 0x0042B1A6 were short stand-ins (34 and 29 bytes); now both copies equal their homes.

**Row specializations.** A row whose T gets a class table in retail specialises CIntelligentPointer<T> with the shared header's own bodies, so that the table has its true name; `#pragma optimize("s", on)` stands around it where retail compiled the deleting destructor for size.

**Names of the rows' own functions that change.** 0x006A31D0 std::__uninitialized_copy and 0x006A3300 std::__adjust_heap over pair<long, CIntelligentPointer<CThing> >, 0x00748D80 and 0x00809D60 std::remove_copy_if: each takes the name that its landed callers bind. 0x006C17B0, 0x00771660, 0x008D0200, 0x008D46A0, 0x008DA690, 0x008DA890, 0x008DF310, 0x0093E8C0, 0x0094BDF0 and 0x00954220 take the prototype of the class record. The other rows keep their names.

**New texts.** 0x008DA690, 0x008DA890, 0x008D79A0 and 0x008DF310 stand on the shared engine/NCreatureMode_*.h headers now, after the landed 0x008DA410 and 0x008DA7A0.

**Rows of part B (50).** 0x005BE119 0x0065935E 0x0065F152 0x006A31D0 0x006A3300 0x006C17B0 0x006E1080 0x006E4BD0 0x007004B0 0x00748D80 0x00771660 0x00809D60 0x0082C5E0 0x00852C40 0x00852FD0 0x00853580 0x00859D80 0x00866D80 0x008B7350 0x008C0900 0x008D0200 0x008D06C0 0x008D0960 0x008D09D0 0x008D0A40 0x008D0AC0 0x008D0B30 0x008D46A0 0x008D79A0 0x008DA690 0x008DA890 0x008DF310 0x008F3100 0x0090CB80 0x0090FB60 0x00930E20 0x00937D20 0x00937F70 0x0093E8C0 0x0094BDF0 0x0094C900 0x0094E6B0 0x00954220 0x00956B00 0x009575C0 0x0095E350 0x00967180 0x0096E540 0x0096F180 0x0097B780

## 2. Copies, tests, checks

**Copies that differ from a home that the kit does not change (NEQ).** All 16 stand at HEAD, and comdat_cmp says IDENTICAL between HEAD and the kit for each.

| Row | Copy | Home | State |
|---|---|---|---|
| 0x007677E0 | _Rb_global<bool>::_M_increment | 0x004292C0 | unused |
| 0x007677E0 | CDefPointer<CDefClassBase>::Release and its destructor | 0x00485033, 0x0048550C | unused |
| 0x007677E0 | _M_insert_overflow of vector<AttackParticleAndEndPoints> and vector<ParticleAndEndPoints> | 0x0076B760, 0x0076B850 | used |
| 0x007677E0 | _M_insert_overflow of the vectors of these two vectors | 0x0076C590, 0x0076C470 | used |
| 0x005BE119 | CThing::HasTC | 0x004118C0 | unused |
| 0x005BE119, 0x0065935E | CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound | 0x0040F020 | used |
| 0x00771660 | CCountedPointer<COpinionSet>::ReleaseData, COpinionSet's constructor | 0x00771890, 0x004538EB | unused |
| 0x00771660 | vector<float>'s base constructor and its constructor (n, value) | 0x00450E3A, 0x004516E7 | unused |
| 0x008B7350 | ~CDefPointer<const CCreatureDef> | 0x004854AF | unused |
| 0x008B7350 | CDefClassBase::GetSubDef<CCreatureDef> | 0x00485815 | used |

**Models that stay in a row.** Every class model that `local_models.py` finds in the staged row sources. All are at HEAD.

| Models | Rows |
|---|---|
| CTCFacing, CTCInventoryBase, CTCShop | 0x005BE119 |
| CTCBase | 0x005BE119 0x006C17B0 0x00771660 |
| CPlayer, CThingPlayerCreature | 0x005BE119 0x006C17B0 0x0094C900 |
| C2DVector | 0x005BE119 0x0095E350 |
| CThingCreatureBase | 0x005BE119 0x0097B780 |
| CCreaturePointerList, CTCSleepTimer, SPersonNode | 0x0065935E |
| CThingAICreature | 0x0065935E 0x0065F152 0x0094C900 |
| CThing | 0x0065935E 0x00771660 0x007F9FF0 0x007FA0E0 0x00852C40 0x00853580 0x008B7350 0x00937F70 0x0093E8C0 0x0094C900 0x0094E6B0 0x00956B00 0x009575C0 0x00967180 0x0096E540 0x0097B780 |
| CTCVillage | 0x0065935E 0x0093E8C0 |
| HasGuardProperty | 0x0065F152 |
| CBuyableHouseDef, CPlayerGui, CTBaseSingletonNoDefaultAlloc, CTCBuyableHouse, CTCHeroStats, CWorldMap | 0x006C17B0 |
| CWorld | 0x006C17B0 0x007004B0 0x00771660 0x00852FD0 0x00853580 0x008D0200 0x00930E20 0x0094E6B0 0x00956B00 0x0095E350 0x0096F180 0x0097B780 |
| CParticleEmitter, CTCDParticleEmitter | 0x006E1080 |
| CCharString | 0x006E1080 0x007004B0 0x008B7350 0x008D46A0 0x0093E8C0 |
| CActiveDialogueInfo | 0x006E4BD0 |
| COpinionReactionManager, COpinionReactionManagerDef, CRetailList, CRetailList2, CRetailMap, SListNode2, SMapNode | 0x007004B0 |
| SListNode | 0x007004B0 0x00771660 |
| CDefinitionManager | 0x007004B0 0x008B7350 |
| CDeadDangerThing | 0x00748D80 |
| CArrayBase, CList, COpinionManager, COpinionSet, CTCOpinionSource, CThingBaseDef, SAllocProxy | 0x00771660 |
| CVectorCompare_BestForTargeting | 0x007F9FF0 0x007FA0E0 |
| CThingCompare_BestForTargeting2 | 0x007F9FF0 0x007FA0E0 0x007FA160 |
| CCompareTargetedPositionsForFirstPersonTargeting | 0x00807170 0x00807250 0x00807620 0x008082C0 0x00808AA0 0x0080AC10 |
| CTargetPointFilter_IsStealableStockItem | 0x00809D60 |
| pair | 0x0080AC10 0x00859D80 0x00866D80 0x008D0960 0x008D0A40 0x00956B00 |
| CScriptModuleThingLookAtUpperBody | 0x00852C40 |
| CTCPhysicsBase | 0x00852C40 0x00852FD0 |
| CCameraState | 0x00852C40 0x00852FD0 0x00853580 |
| CTCGraphicAppearance | 0x00852C40 0x00853580 0x0093E8C0 |
| CScriptModuleFOVZoom, CScriptModuleFOVZoomStayRelative | 0x00852FD0 |
| CScriptModuleTransitionBetweenPoints | 0x00853580 |
| CCreatureActionBase, CTCCarrying | 0x00859D80 |
| Creature | 0x00859D80 0x00866D80 |
| CCombatActionBase | 0x00859D80 0x00866D80 0x008B7350 |
| CCombatAction_GenericStrikeResponseKnockdownRecoverBase, CThingCreatureDef | 0x00866D80 |
| CTCCreatureModeManager | 0x00866D80 0x00930E20 |
| CCreatureAction_FodderPrimaryAttack, CCreatureDef, CDefClassBase, CDefNonConst, CDefPointer | 0x008B7350 |
| CThingManager_Retail | 0x008D0200 |
| CGameScriptThing, CThing_Retail | 0x008D0200 0x008D06C0 0x008D0960 0x008D09D0 0x008D0A40 0x008D0AC0 0x008D0B30 0x008D46A0 |
| CTCUsable_Retail | 0x008D06C0 |
| CTCFriendFlags_Retail | 0x008D0960 |
| CTCActivationTrigger_Retail | 0x008D09D0 0x008D0A40 |
| CTCScriptControl_Retail | 0x008D0AC0 |
| CTCSneak_Retail | 0x008D0B30 |
| CScriptThing | 0x008D46A0 |
| CAIStateGroup_MinionGossip, CTCGossip | 0x0090CB80 |
| CAIBrain | 0x0090CB80 0x0090FB60 0x00930E20 0x00937D20 0x00937F70 0x0093E8C0 0x0094BDF0 0x0094C900 0x0094E6B0 0x00954220 0x00956B00 0x009575C0 0x0095E350 0x00967180 0x0096E540 0x0096F180 0x0097B780 |
| CAIStateGroupBase | 0x0090CB80 0x0090FB60 0x00930E20 0x00937D20 0x00937F70 0x0093E8C0 0x0094C900 0x0094E6B0 0x00954220 0x00956B00 0x009575C0 0x0095E350 0x00967180 0x0096E540 0x0096F180 0x0097B780 |
| CAIStateGroup_MinionSitAtInn, CTCTavern, CThingF | 0x0090FB60 |
| CAIStateGroup_MinionReactToCriminal, CHomeOwner, CThingBuildingLock | 0x00930E20 |
| CAIStateGroup_MinionReactToUnconsciousPerson | 0x00937D20 |
| CAIStateGroup_MinionReactToEnemy | 0x00937F70 |
| CTCEnemySource | 0x00937F70 0x0094E6B0 0x00956B00 |
| CAIStateGroup_VillageTaskTorch, CVillageTaskTorch | 0x0093E8C0 |
| CTCVillageMember | 0x0093E8C0 0x0094C900 |
| CRightHandedSet | 0x0093E8C0 0x00967180 |
| CAIStateGroup_MinionHawkingFromStall | 0x0094BDF0 |
| CAIStateGroup_GameMaster, CTCFollowed, CTCRegionFollower | 0x0094C900 |
| CAIStateGroup_EarthTroll, CThingPhysical | 0x0094E6B0 |
| CAIStateGroup_MazeRangedCombat | 0x00954220 |
| CAIStateGroup_BriarRose, CTCBoss | 0x00956B00 |
| CAIStateGroup_MinionBehaviourGreetCreature, CTCGreetSource | 0x009575C0 |
| CAIStateGroup_ReactToDeadLeader, CMessageEvent, CMessageEventManager, CThingState | 0x0095E350 |
| CThingCreaturePos | 0x0095E350 0x0096F180 |
| CAIStateGroup_TavernServer, CTCTavernBar | 0x00967180 |
| CAIStateGroup_SummonerSummon, CTCAISummon, CTCTargetSource | 0x0096E540 |
| C2DBoxI, CAIStateGroup_MinionBehaviourSad, CThingFilter_IsDeadSpouse, CThingSearchTools | 0x0096F180 |
| CAIStateGroup_ScorpionKing, CCombatManager, CIntelligentPointerVector, CTCTrap | 0x0097B780 |

**Tests.** All landed tests stay. `logs/kit_tests.log`.

**Class tables.** 29 rows write class tables. The check of gate step 6 (`vtgate2.py`, `vtbetter.py`) passed for each before the build.

**Call targets.** Every call and data reference of the 76 functions was compared with retail before the build: 759 references, no wrong target.

**Proof that the leaves are unchanged.** `logs/leafeq.txt`.

**Moves.** EXPECTED_MOVES.tsv.

## Landing

- Queue subject: land: B_TARGETSORT_1, the targeting sorts use the real comparators, 50 rows the shared intelligent pointer
- Body: 76 rows in two parts. The sort functions of the targeting code take the comparators CThingCompare_BestForTargeting2 and CVectorCompare_BestForTargeting from the shared headers, and the augmentation particles take the real vectors. 50 rows use the shared CIntelligentPointer in place of their own. 22 names have one spelling now, 5 of them on the original list.
