# E2_HOME_4: 79 landed functions become pick-any homes

Account A kit (editor ED2). Rows of the research list RS4 (`name_risk/research/RS4`), groups HOME, HOME_SAME and HOME_EQUAL. 79 rows; no header, flag or test changes, and no name.
Built with `respell_batch.py prep / build --model` at 03c89711fd; every check below ran on that commit.

## 1. What changes, and why

**Problem.** Each of these functions is landed as a strong definition, while other landed objects hold pick-any copies of it. The link then reports a double definition. In retail every object that used the function had a pick-any copy.

**Edit.** The definition becomes `inline`, and a small helper in an anonymous namespace refers to it, so that the object still emits it. This is the confirmed rule 3 form (a), "inline + address-of scaffolding helper", as in E2_HOME_1. The helper is never called.

**Home changes: 0x00710B80, 0x00711D50, 0x0078E300, 0x00792830, 0x00793940, 0x007BEB10, 0x007D10F0, 0x008126B0, 0x0082C370, 0x00850330, 0x008AB2B0, 0x008F0080, 0x008FD255, 0x008FD3F8, 0x008FD459, 0x008FD50D, 0x008FD532, 0x008FD5CE, 0x008FD6E8, 0x008FD70D, 0x008FD732, 0x008FD757, 0x008FD7A2, 0x008FD7C7, 0x008FD880, 0x008FD98C, 0x008FD9DA, 0x008FDC7C, 0x008FDDE3, 0x008FDE1B, 0x008FDE40, 0x008FE0CD, 0x008FE191, 0x008FE227, 0x008FE272, 0x008FE29B, 0x008FE4C3, 0x008FE593, 0x008FE5B8, 0x008FE697, 0x008FE6BC, 0x008FE6E1, 0x008FE706, 0x008FE72B, 0x008FE750, 0x008FE818, 0x008FE83D, 0x008FE8A6, 0x008FE940, 0x008FEC6B, 0x008FEDDB, 0x008FEF8B, 0x008FF247, 0x008FF2BB, 0x008FF2EC, 0x008FF35A, 0x008FF720, 0x008FF94E, 0x008FF98E, 0x008FF9C0, 0x00900008, 0x0090004B, 0x0090035D, 0x009003A0, 0x00900720, 0x00900B41, 0x00900B81, 0x00901178, 0x009011B8, 0x009013FA, 0x009019AA, 0x009019EA, 0x00902122, 0x009021C8, 0x0090233C, 0x009025EE, 0x00902B74, 0x00902C55, 0x009439D0**

Why each may be pick-any (the table names it per row):
- 77: compiler-generated in Ego_r.pdb and FableWin.pdb (type record flag)
- 1: template functions, pick-any by the compiler's own rule
- 1: taken from different objects by two builds

78 of the 79 are stated in HOME_CHANGE.tsv; the others are templates.

**Copies.** Step 6b compares every pick-any copy of these names in the other landed objects with the home: 137 are equal, 0 differ. 0 homes have differing copies; 79 have equal ones only; 0 have no copy at all.

| Home | Function | Why | Equal copies | Differing copies (used) |
|---|---|---|---|---|
| 0x00710B80 | `??0CAnimSet@@QAE@ABV0@@Z` | compiler-generated | 1 | 0 (0) |
| 0x00711D50 | `??0CDelayedAnimation@CAnimateThing@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x0078E300 | `??0PerCreatureInfo@CTCDivineWrath@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x00792830 | `??1CWillButtonHelperTimer@@QAE@XZ` | compiler-generated | 5 | 0 (0) |
| 0x00793940 | `??0PerCreatureInfo@CTCUnholyPower@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x007BEB10 | `?GetType@CEventShotStruck@NEntityEvents@@UBE?AW4EEventType@2@XZ` | two builds took it from different objects: Ego_r: tc_creature_mode_manager.obj,tc_light.obj,tc_shot_definition_base.obj; FableWin: tc_shot_definition_base.obj | 1 | 0 (0) |
| 0x007D10F0 | `??0CShoveHaPennyRegionDef@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x008126B0 | `??0CGroupMemberData@@QAE@ABV0@@Z` | compiler-generated | 4 | 0 (0) |
| 0x0082C370 | `??0CMarkerInfo@CMiniMapDisplay@@QAE@ABV01@@Z` | compiler-generated | 4 | 0 (0) |
| 0x00850330 | `??1CPhysicsCollisionPointsObject@NCameraModes@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x008AB2B0 | `?Reset@?$CCountedPointer@VCScriptGameResourceObjectMovieBase@@@@QAEXPAVCScriptGameResourceObjectMovi` | template | 1 | 0 (0) |
| 0x008F0080 | `??4Coin@@QAEAAV0@ABV0@@Z` | compiler-generated | 1 | 0 (0) |
| 0x008FD255 | `??0CAIStateGroupBase@@QAE@XZ` | compiler-generated | 4 | 0 (0) |
| 0x008FD3F8 | `??0CAIStateGroup_BanditGossip@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x008FD459 | `??0CAIStateGroup_MinionKidCalledToMother@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x008FD50D | `??0CAIStateGroup_MinionReactToAlert@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x008FD532 | `??0CAIStateGroup_MinionHasInformation@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x008FD5CE | `??0CAIStateGroup_MinionListenToStory@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x008FD6E8 | `??0CAIStateGroup_Guard@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x008FD70D | `??0CAIStateGroup_Wander@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x008FD732 | `??0CAIStateGroup_ChickenWander@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x008FD757 | `??0CAIStateGroup_WanderAroundInitialPos@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x008FD7A2 | `??0CAIStateGroup_ChickenPanic@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x008FD7C7 | `??0CAIStateGroup_ChickenBeg@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x008FD880 | `??0CAIStateGroup_BirdGroundWander@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x008FD98C | `??0CAIStateGroup_KidWanderNearKids@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x008FD9DA | `??0CAIStateGroup_KidHurtSelfRunToMother@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x008FDC7C | `??0CAIStateGroup_LookAtInterestingThings@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x008FDDE3 | `??0CAIStateGroup_SeekPerceivedThing@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x008FDE1B | `??0CAIStateGroup_StandStill@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x008FDE40 | `??0CAIStateGroup_BalverineWander@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x008FE0CD | `??0CAIStateGroup_MinionReactToApology@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x008FE191 | `??0CAIStateGroup_HoverAllAroundTest@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x008FE227 | `??0CAIStateGroup_MinionMotherConsoleChild@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x008FE272 | `??0CAIStateGroup_CreatureRangedCombatUseWillShield@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x008FE29B | `??0CAIStateGroup_TestTestTest@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x008FE4C3 | `??0CAIStateGroup_MinionWalkToMarker@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x008FE593 | `??0CAIStateGroup_Freeze@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x008FE5B8 | `??0CAIStateGroup_Drunk@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x008FE697 | `??0CAIStateGroup_KrakenAttack@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x008FE6BC | `??0CAIStateGroup_KrakenTentacleIdle@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x008FE6E1 | `??0CAIStateGroup_KrakenTentacleRise@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x008FE706 | `??0CAIStateGroup_KrakenTentacleAttack@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x008FE72B | `??0CAIStateGroup_WifeGiveYouGift@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x008FE750 | `??0CAIStateGroup_OpenAndCloseShop@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x008FE818 | `??0CAIStateGroup_MinionGuardGreetPlayer@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x008FE83D | `??0CAIStateGroup_MinionGuardBribed@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x008FE8A6 | `??0CAIStateGroup_SkillPractice@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x008FE940 | `??0CAIStateGroupInfo@@QAE@ABV0@@Z` | compiler-generated | 2 | 0 (0) |
| 0x008FEC6B | `??0CAIStateGroup_MinionReactToPlayerInteraction@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x008FEDDB | `??0CAIStateGroup_MinionCuriosity@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x008FEF8B | `??0CAIStateGroup_PerformAction@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x008FF247 | `??0CAIStateGroup_MinionSitOnSeatBase@@QAE@XZ` | compiler-generated | 11 | 0 (0) |
| 0x008FF2BB | `??0CAIStateGroup_MinionSitAtInn@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x008FF2EC | `??0CAIStateGroup_MinionSitAtSchool@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x008FF35A | `??0CAIStateGroup_MinionSitAtHome@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x008FF720 | `??0CAIStateGroup_EnemyCreatureBase@@QAE@XZ` | compiler-generated | 6 | 0 (0) |
| 0x008FF94E | `??0CAIStateGroup_MeleeCombatNearbyBase@@QAE@XZ` | compiler-generated | 3 | 0 (0) |
| 0x008FF98E | `??0CAIStateGroup_MeleeCombatNearby2@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x008FF9C0 | `??0CAIStateGroup_MeleeCombatNearbyAttackWhenVeryClose@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x00900008 | `??0CAIStateGroup_LightHomeCandle@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x0090004B | `??0CAIStateGroup_LightWorkCandle@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x0090035D | `??0CAIStateGroup_TrollBase@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x009003A0 | `??0CAIStateGroup_EarthTroll@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x00900720 | `??0CAIStateGroup_MazeBase@@QAE@XZ` | compiler-generated | 19 | 0 (0) |
| 0x00900B41 | `??0CAIStateGroup_MinionReactToCrime@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x00900B81 | `??0CAIStateGroup_MinionReactToCrimeFromSleep@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x00901178 | `??0CAIStateGroup_DeedReactionRoot@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x009011B8 | `??0CAIStateGroup_DeedReactionRootFromSleep@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x009013FA | `??0CAIStateGroup_VersusEnemyBase@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x009019AA | `??0CAIStateGroup_EatAtTable@@QAE@XZ` | compiler-generated | 2 | 0 (0) |
| 0x009019EA | `??0CAIStateGroup_EatAtTavern@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x00902122 | `??0CAIStateGroup_MinionSitOnSeat@@QAE@XZ` | compiler-generated | 3 | 0 (0) |
| 0x009021C8 | `??0CAIStateGroup_MinionSitOutside@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x0090233C | `??0CAIStateGroup_MeleeCombatNearby@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x009025EE | `??0CAIStateGroup_RockTroll@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x00902B74 | `??0CAIStateGroup_VersusRockTroll@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x00902C55 | `??0CAIStateGroup_EatAtHome@@QAE@XZ` | compiler-generated | 1 | 0 (0) |
| 0x009439D0 | `??1CAIFilter_ShouldStillBeWorkingInWarehouse@@QAE@XZ` | compiler-generated | 1 | 0 (0) |

## 2. Checks

- Strict leaf: 116 of 116 (the 79 rows and 37 that include one of them). Own functions: bytes and references as in HEAD's objects; only the selection changes.
- Behaviour tests: 79 rows, 0 not PASS. No test was changed.
- Pre-check: KIT_E2_HOME_4_PRECHECK_PASS, 0 tracker moves.
- Call targets: 187 references, 0 bad, 0 stand-in. Pick-any copies (gate step 5): PASS. Orphaned names: 0.
- Class tables: 71 objects compared with HEAD's, 0 refused. Wrong entries that stood there at HEAD are still there; they are not part of this kit.

## 3. Not done, and left open

- The full gate and a whole link were not run by me.
- No homes with used differing copies are in this kit. 0x00434870, 0x00485400 and 0x00579C35 follow in a small kit with the rows that hold such copies, cured.

## Landing
- Queue subject: `land: 79 functions become pick-any homes (E2_HOME_4)`
- Body: `Name-risk work, research list RS4. In retail these functions were written by the compiler, were templates, or stood inline in a header, but their landed rows defined them strongly beside the copies in other objects. Own functions keep their bytes. All copies in other landed objects are equal.`
