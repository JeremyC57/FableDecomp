# C_NGDEL_1: deleting destructors by their real names, written by the unit of the constructor, 70 rows

Account C link-first kit, from the combined order (names and wrong copies), lane 2. No function changes: every row's own bytes are Fable.exe's before and after.

**On top: what needs reading**

- **0x00A9C980 is the destructor of C3DMeshFileHelperPointChunk, not of C3DMeshFileDummyObjectChunk**, as the manifest and the order had it. The file of C3DMeshFileLoader's constructor 0x00A9BBE0 writes the implicit destructors of its chunk classes in the order Bone, Material, MaterialExt, Map, HelperPoint, DummyObject. Fable.exe has them in this order at 0x00A9C910, 0x00A9C930, 0x00A9C950, 0x00A9C960, 0x00A9C980 and 0x00A9C9A0, and all six are equal. The one caller of 0x00A9C980, the deleting destructor of DummyObject 0x00AAB1A0, calls it as the destructor of HelperPoint in the compiled file too. (The one NONAME line under Checks is this call: the tables of HEAD know 0x00A9C980 by a stand-in name only.) FableWin.pdb and Ego_d.pdb have the name. **The name of DummyObject belongs to 0x00A9C9A0**, which had a stand-in name; it has no caller. FableWin.pdb has that name. Both functions become pick-any copies (HOME_CHANGE.tsv): the class records of Ego_r.pdb and FableWin.pdb call them compiler-generated.
- **0x007D09C0 and 0x007D49E0, the constructors of the two coin games, declared their base class with `__declspec(novtable)`.** That was an invention, and it hid 0x007D2200: without it the file of 0x007D09C0 writes the deleting destructor of CTCTavernGameCoinBase, equal to 0x007D2200. Both rows use the shared headers. A new switch, off by default, FABLE_RETAIL_CTCTAVERNGAMECOINBASE_CTOR_BODY in engine/CTCTavernGameCoinBase.h gives the body of the base class' inline constructor (0x007D21B0), which both rows expand.
- **0x00A9C9A0 and 0x00A9D3F0 are not in the order.** 0x00A9C9A0 came in for its name. Its file 0x00A9BBE0 also writes the destructor of C3DMeshFileConvexVolumeChunk as a pick-any copy, and the landed row 0x00A9D3F0 had that function written out by hand, with local classes and `__declspec(novtable)`, as a strong one. Both class records call it compiler-generated (name in FableWin.pdb), so it is a thin row of the same file now, a pick-any copy too (HOME_CHANGE.tsv).
- **0x00A9AD00, C3DMeshFileLoader::AddChunkType, joins the kit as a thin row of 0x00A9BBE0.** At HEAD that file and the row 0x00A9AD00 each have an ordinary definition of it; 0x00A9C9A0 and 0x00A9D3F0 would have added it to two more objects outside its unit. The body in the file of 0x00A9BBE0 gives the 119 bytes of Fable.exe with all targets, so the row includes that file and its own local classes are gone. The row 0x00A9B930 outside the kit still has a definition of its own, as at HEAD.
- **0x004DB4D7, the constructor of CTCLightningOrb, joins for one unused copy.** 0x004DCEC1 is a thin row of it. The file held an unused copy of ~CCountedPointer<NBBBMaths::CLinearSpline> with 53 bytes; its home 0x004D76B8 has 44. The constructor does not call that destructor, so the file sets the landed switch FABLE_RETAIL_CCOUNTEDPOINTER_DTOR_DECL_ONLY: the copy is gone, and every other function of the object, the class tables too, is the same as before.
- **0x004E7683 (CTCLightningNode) is not in this kit:** it has landed with C_NCURE_18, as a thin row of the constructor 0x004E6D17.
- **0x007D21B0 has no row.** The file of 0x007D09C0 also writes the constructor of CTCTavernGameCoinBase, 57 bytes, equal to Fable.exe at 0x007D21B0 (no caller; it stores the table 0x0126F224).
- **0x0072DD10 (CTCInventoryMagic::OnItemSelected) is not in this kit:** it has landed with its real name. The object of 0x0072DD30 holds the class table 0x012668EC, whose slot 33 names it.
- **0x00550010 and 0x00550020, outside the kit, call the home 0x00550030 as `??_ECText`, same at HEAD.** The home holds the scalar deleting destructor of NUISystem::CText. C_ONE_17 gives it the name `??_GCText`. (This is the one group to look at that callkit.py counts under Checks.)
- **0x00749A50 (CTCNoise) stays as it is at HEAD.** The file of its constructor 0x00749810 also writes ??_GCTCNoiseDef: 30 bytes, built for speed, with a call of ~CTCNoiseDef. Its home 0x0044F71B has 34 bytes, built for size, with that destructor expanded, and the class table in the object uses the copy. The prepared text went round this with an empty constructor and a class of its own, which are not in the game.
- **0x00AA9E10 left the kit:** nothing changes in it.
- **0x0072C6E0, the constructor of CTCSpecialAbilities, is not in the order; it is here for its copies.** The file of 0x0072DA40 includes it, and at HEAD its object has vector<bool>::resize with 85 bytes and erase with 58. Fable.exe has 53 at 0x00467686 and 52 at 0x004676BB, both built for size. The switch FABLE_RETAIL_STLP_BOOL_VECTOR_SIZE_OWNERS_PASS26, which the landed row of 0x004676BB uses already, gives both copies their bytes and leaves the constructor equal.
- **0x0072C6E0 stands on engine/CTCSpecialAbilities.h now,** with a `std::list` for the followers. The header lacked five virtual functions of the class table (OnSerialise, FrameUpdate, OnKill, GetInterfaceType, GetClassTypeName); a new switch declares them, FABLE_RETAIL_CTCSPECIALABILITIES_VSLOTS_REST, off by default. The constructor keeps Fable.exe's 161 bytes and the class table its 28 slots.

## 1. What changes

70 rows. 64 functions take another name; the others keep theirs and only call by better names. Shared headers: 2 edited, 0 new; see below.

**Own names.** The names are shortened (no `class`, no allocator); the exact spellings are in logs/C_NGDEL_1.tsv.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x00455899 | `void * CSkyDef_scalar_deleting_destructor(CSkyDef *, int, unsigned int)` | `void * CSkyDef::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00455CAB | `void * CEngineLocalDetailGeneratorDef_scalar_deleting_destructor(CEngineLocalDetailGene...` | `void * CEngineLocalDetailGeneratorDef::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x004567BF | `void * CCameraManagerDef::scalar_deleting_destructor(unsigned int)` | `void * CCameraManagerDef::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0045728B | `void * CSpecialAbilitiesMultiArrowDef_scalar_deleting_destructor(CSpecialAbilitiesMulti...` | `void * CSpecialAbilitiesMultiArrowDef::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x004576BF | `void * CSpecialAbilitiesForcePushDef_scalar_deleting_destructor(CSpecialAbilitiesForceP...` | `void * CSpecialAbilitiesForcePushDef::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x004583DE | `void * CSpecialAbilitiesCreatureTintDef_ScalarDeletingDestructor(void *, int, unsigned ...` | `void * CSpecialAbilitiesCreatureTintDef::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x004C5D80 | `void * CTCGraphicAppearance_scalar_deleting_destructor(CTCGraphicAppearance *, int, uns...` | `void * NGraphicAppearance::CTCGraphicAppearance::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x004D7AAD | `void * CTCRotate_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * CTCRotate::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x004D7B06 | `void * CTCUndeadSoul_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CTCUndeadSoul::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x004D7B3F | `void * CTCMeshAutomaticEntityCreator_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CTCMeshAutomaticEntityCreator::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x004D7D62 | `void * CTCWeatherVane_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CTCWeatherVane::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x004D7DBC | `void * CTCExclusiveUse_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * CTCExclusiveUse::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x004D7E20 | `void * CTCCreatedEntity_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * CTCCreatedEntity::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x004D7F5F | `void * CTCCupboard_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CTCCupboard::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x004D8036 | `void * CTCGeneratedCreature_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * CTCGeneratedCreature::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x004D8466 | `void * CTCBlacksmiths_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CTCBlacksmiths::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x004D852B | `void * CTCGift_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CTCGift::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x004D8655 | `void * CTCActivationTrigger_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CTCActivationTrigger::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x004D86D4 | `void * CTCCreatureHive_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CTCCreatureHive::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x004D88D6 | `void * CTCSinglePersonOccupiable_CompositeScalarDeletingDestructor(void *, int, unsigne...` | `void * CTCSinglePersonOccupiable::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x004D895F | `void * CTCCombatLeader_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CTCCombatLeader::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x004D8B82 | `void * CTCTavernTankard_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * CTCTavernTankard::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x004D8BC5 | `void * CTCTavernJug_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CTCTavernJug::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x004D8C6B | `void * CTCGossip_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * CTCGossip::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x004D8CF4 | `void * CTCOnHeroPush_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CTCOnHeroPush::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x004D8EA9 | `void * CTCGeneratesExperienceOnKilling_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CTCGeneratesExperienceOnKilling::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x004D9021 | `void * CTCGamePlayer_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * CTCGamePlayer::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x004D90AA | `void * CTCTavernGameMaster_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CTCTavernGameMaster::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x004D9305 | `void * CTCAmbientBird_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CTCAmbientBird::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x004D9384 | `void * CTCSleep_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CTCSleep::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x004D9449 | `void * CTCWobble_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CTCWobble::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x004D952B | `void * CTCDestroyThingOnActionFinish_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CTCDestroyThingOnActionFinish::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x004D9564 | `void * CTCDestroyThingOnSpecialAbilityFinish_ScalarDeletingDestructor(void *, int, unsi...` | `void * CTCDestroyThingOnSpecialAbilityFinish::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x004D9740 | `void * CTCFireRangedWeaponOnLeavingStateGroup_ScalarDeletingDestructor(void *, int, uns...` | `void * CTCFireRangedWeaponOnLeavingStateGroup::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x004D992B | `void * CTCAbsorbHits_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CTCAbsorbHits::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x004DBF3A | `void * CTCTargeted_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CTCTargeted::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x004DC7AC | `void * CTCExpression_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CTCExpression::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x004DC8FA | `void * CTCInterestingToVillagers_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CTCInterestingToVillagers::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x004DCBB2 | `void * CTCDecapitation_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CTCDecapitation::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x004DCCB6 | `void * CTCResurrectionItem_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CTCResurrectionItem::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x004DCDE1 | `void * CTCDRumble_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CTCDRumble::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x004DCEC1 | `void * CTCLightningOrb_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CTCLightningOrb::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x004DCF32 | `void * CTCHasName_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CTCHasName::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x004DE431 | `void * CTCStockItem_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CTCStockItem::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x004E09A1 | `void * CTCCreatureItemLevitationNymph_CompositeScalarDeletingDestructor(void *, int, un...` | `void * CTCCreatureItemLevitationNymph::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x004E28D5 | `void * CTCGatherPointBase_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CTCGatherPointBase::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x004E2BAB | `void * CTCPreCalculatedNavigationRoute_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CTCPreCalculatedNavigationRoute::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x004E755C | `void * CTCBoastingPodium_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CTCBoastingPodium::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x004E7E63 | `void * CTCHitLocations_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CTCHitLocations::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00550030 | `void * CText::ScalarDeletingDestructor(unsigned int)` | `void * NUISystem::CText::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0072DA40 | `void * CTCSpecialAbilities_scalar_deleting_destructor(CTCSpecialAbilities *, int, unsig...` | `void * CTCSpecialAbilities::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x0072DD30 | `void * CTCInventoryMagic::ScalarDeletingDestructor(unsigned int)` | `void * CTCInventoryMagic::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00739D20 | `void * CTCCombat::ScalarDeletingDestructor(unsigned int)` | `void * CTCCombat::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x007420C0 | `void * CModeStrafe_scalar_deleting_destructor(NCreatureMode::CModeStrafe *, int, unsign...` | `void * NCreatureMode::CModeStrafe::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00743880 | `void * CModeDragonFlying_scalar_deleting_destructor(CModeDragonFlying *, int, unsigned ...` | `void * NCreatureMode::CModeDragonFlying::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00750A60 | `void * CTCDiscovery_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * CTCDiscovery::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00756CC0 | `void * CTCHeroRememberCrimes_CompositeScalarDeletingDestructor(void *, int, unsigned int)` | `void * CTCHeroRememberCrimes::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x007711E0 | `void * CTCThingUIDDummyForSerialisation_scalar_deleting_destructor(CTCThingUIDDummyForS...` | `void * CTCThingUIDDummyForSerialisation::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x007D2200 | `void * CTCTavernGameCoinBase_scalar_deleting_destructor(CTCTavernGameCoinBase *, int, u...` | `void * CTCTavernGameCoinBase::`scalar deleting dtor'(unsigned int)` | FableWin.pdb, Ego_d.pdb |
| 0x007D2240 | `void * CTCTavernGameShoveHaPenny_scalar_deleting_destructor(CTCTavernGameShoveHaPenny *...` | `void * CTCTavernGameShoveHaPenny::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x007D4D90 | `void * CTCTavernGameCoinGolf::ScalarDeletingDestructor(unsigned int)` | `void * CTCTavernGameCoinGolf::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |
| 0x00A9C980 | `@FableDestVal_00a9c980@4` | `C3DMeshFileHelperPointChunk::~C3DMeshFileHelperPointChunk(void)` | FableWin.pdb, Ego_d.pdb |
| 0x00A9C9A0 | `@FableDestVal_00a9c9a0@4` | `C3DMeshFileDummyObjectChunk::~C3DMeshFileDummyObjectChunk(void)` | FableWin.pdb, Ego_d.pdb |
| 0x00AAB1A0 | `void * C3DMeshFileDummyObjectChunk::ScalarDeletingDestructor(unsigned int)` | `void * C3DMeshFileDummyObjectChunk::`scalar deleting dtor'(unsigned int)` | Ego_r.pdb, FableWin.pdb, Ego_d.pdb |

**Called names.** Calls and data of the kit's rows that take the name of the address they have in Fable.exe (calls to the rows above not repeated):

| Target | Name | Rows |
|---|---|---|
| 0x004567DB | `CCameraManagerDef::~CCameraManagerDef(void)` | 0x004567BF |
| 0x004572A7 | `CSpecialAbilitiesMultiArrowDef::~CSpecialAbilitiesMultiArrowDef(void)` | 0x0045728B |
| 0x004576DB | `CSpecialAbilitiesForcePushDef::~CSpecialAbilitiesForcePushDef(void)` | 0x004576BF |
| 0x004583FA | `CSpecialAbilitiesCreatureTintDef::~CSpecialAbilitiesCreatureTintDef(void)` | 0x004583DE |
| 0x004C5DA0 | `NGraphicAppearance::CTCGraphicAppearance::~CTCGraphicAppearance(void)` | 0x004C5D80 |
| 0x0054F6E0 | `NUISystem::CText::~CText(void)` | 0x00550030 |
| 0x0072DA60 | `CTCSpecialAbilities::~CTCSpecialAbilities(void)` | 0x0072DA40 |
| 0x0072DBE0 | `CTCInventoryMagic::~CTCInventoryMagic(void)` | 0x0072DD30 |
| 0x00735340 | `CTCCombat::~CTCCombat(void)` | 0x00739D20 |
| 0x00743000 | `NCreatureMode::CModeDragonFlying::~CModeDragonFlying(void)` | 0x00743880 |
| 0x007D1AA0 | `CTCTavernGameCoinBase::~CTCTavernGameCoinBase(void)` | 0x007D2200, 0x007D2240, 0x007D4D90 |

**Flags.** CompilerFlags of the catalog (CATALOG_EDITS.tsv): 0x00A9C980 C3DMeshFileDummyObjectChunk -> C3DMeshFileHelperPointChunk, 0x00455899 CEngineSubPrimitiveText_00455899_TEST PASS -> CSkyDef_00455899_TEST PASS, 0x00455CAB CEngineSubPrimitiveText_00455cab_TEST PASS -> CEngineLocalDetailGeneratorDef_00455cab_TEST PASS, 0x004567BF CLandscapeBackgroundPatch_004567bf_TEST PASS -> CCameraManagerDef_004567bf_TEST PASS, 0x0045728B CLandscapeBackgroundPatch_0045728b_TEST PASS -> CSpecialAbilitiesMultiArrowDef_0045728b_TEST PASS, 0x004576BF CLandscapeBackgroundPatch_004576bf_TEST PASS -> CSpecialAbilitiesForcePushDef_004576bf_TEST PASS, 0x004C5D80 CLandscapeBackgroundPatch_004c5d80_TEST PASS -> CTCGraphicAppearance_004c5d80_TEST PASS, 0x0072DA40 CLandscapeBackgroundPatch_0072da40_TEST PASS -> CTCSpecialAbilities_0072da40_TEST PASS, 0x007420C0 CLandscapeBackgroundPatch_007420c0_TEST PASS -> CModeStrafe_007420c0_TEST PASS, 0x00743880 CLandscapeBackgroundPatch_00743880_TEST PASS -> CModeDragonFlying_00743880_TEST PASS, 0x007711E0 CLandscapeBackgroundPatch_007711e0_TEST PASS -> CTCThingUIDDummyForSerialisation_007711e0_TEST PASS, 0x007D2200 CLandscapeBackgroundPatch_007d2200_TEST PASS -> CTCTavernGameCoinBase_007d2200_TEST PASS, 0x007D2240 CLandscapeBackgroundPatch_007d2240_TEST PASS -> CTCTavernGameShoveHaPenny_007d2240_TEST PASS, 0x00A9C9A0 _global -> C3DMeshFileDummyObjectChunk, 0x00A9C9A0 - -> /O2 /Oy /W3 /Gr, 0x00A9D3F0 - -> /O2 /Oy /W3 /Gr, 0x00A9AD00 - -> /O2 /Oy /W3 /Gr.

**Not a plain rename.** A deleting destructor is written by the compiler, never by hand. The rows held a free function or a method with an invented name in its place, so no class table could call it by its name. The kit has 70 rows.

**Renamed homes.** 64 homes change their name. All new names are in the PDBs.

| Row | Name before | Name now |
|---|---|---|
| 0x00455899 | `?CSkyDef_scalar_deleting_destructor@@YIPAXPAVCSkyDef@@HI@Z` | `??_GCSkyDef@@UAEPAXI@Z` |
| 0x00455CAB | `?CEngineLocalDetailGeneratorDef_scalar_deleting_destructor@@YIPAXPAVCEngineLocalDetailGeneratorDef@@HI@Z` | `??_GCEngineLocalDetailGeneratorDef@@UAEPAXI@Z` |
| 0x004567BF | `?scalar_deleting_destructor@CCameraManagerDef@@QAEPAXI@Z` | `??_GCCameraManagerDef@@UAEPAXI@Z` |
| 0x0045728B | `?CSpecialAbilitiesMultiArrowDef_scalar_deleting_destructor@@YIPAXPAVCSpecialAbilitiesMultiArrowDef@@PAXI@Z` | `??_GCSpecialAbilitiesMultiArrowDef@@UAEPAXI@Z` |
| 0x004576BF | `?CSpecialAbilitiesForcePushDef_scalar_deleting_destructor@@YIPAXPAVCSpecialAbilitiesForcePushDef@@HI@Z` | `??_GCSpecialAbilitiesForcePushDef@@UAEPAXI@Z` |
| 0x004583DE | `?CSpecialAbilitiesCreatureTintDef_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCSpecialAbilitiesCreatureTintDef@@UAEPAXI@Z` |
| 0x004C5D80 | `?CTCGraphicAppearance_scalar_deleting_destructor@@YIPAXPAUCTCGraphicAppearance@@HI@Z` | `??_GCTCGraphicAppearance@NGraphicAppearance@@UAEPAXI@Z` |
| 0x004D7AAD | `?CTCRotate_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCTCRotate@@UAEPAXI@Z` |
| 0x004D7B06 | `?CTCUndeadSoul_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCTCUndeadSoul@@UAEPAXI@Z` |
| 0x004D7B3F | `?CTCMeshAutomaticEntityCreator_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCTCMeshAutomaticEntityCreator@@UAEPAXI@Z` |
| 0x004D7D62 | `?CTCWeatherVane_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCTCWeatherVane@@UAEPAXI@Z` |
| 0x004D7DBC | `?CTCExclusiveUse_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCTCExclusiveUse@@UAEPAXI@Z` |
| 0x004D7E20 | `?CTCCreatedEntity_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCTCCreatedEntity@@UAEPAXI@Z` |
| 0x004D7F5F | `?CTCCupboard_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCTCCupboard@@UAEPAXI@Z` |
| 0x004D8036 | `?CTCGeneratedCreature_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCTCGeneratedCreature@@UAEPAXI@Z` |
| 0x004D8466 | `?CTCBlacksmiths_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCTCBlacksmiths@@UAEPAXI@Z` |
| 0x004D852B | `?CTCGift_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCTCGift@@UAEPAXI@Z` |
| 0x004D8655 | `?CTCActivationTrigger_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCTCActivationTrigger@@UAEPAXI@Z` |
| 0x004D86D4 | `?CTCCreatureHive_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCTCCreatureHive@@UAEPAXI@Z` |
| 0x004D88D6 | `?CTCSinglePersonOccupiable_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCTCSinglePersonOccupiable@@UAEPAXI@Z` |
| 0x004D895F | `?CTCCombatLeader_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCTCCombatLeader@@UAEPAXI@Z` |
| 0x004D8B82 | `?CTCTavernTankard_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCTCTavernTankard@@UAEPAXI@Z` |
| 0x004D8BC5 | `?CTCTavernJug_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCTCTavernJug@@UAEPAXI@Z` |
| 0x004D8C6B | `?CTCGossip_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCTCGossip@@UAEPAXI@Z` |
| 0x004D8CF4 | `?CTCOnHeroPush_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCTCOnHeroPush@@UAEPAXI@Z` |
| 0x004D8EA9 | `?CTCGeneratesExperienceOnKilling_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCTCGeneratesExperienceOnKilling@@UAEPAXI@Z` |
| 0x004D9021 | `?CTCGamePlayer_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCTCGamePlayer@@UAEPAXI@Z` |
| 0x004D90AA | `?CTCTavernGameMaster_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCTCTavernGameMaster@@UAEPAXI@Z` |
| 0x004D9305 | `?CTCAmbientBird_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCTCAmbientBird@@UAEPAXI@Z` |
| 0x004D9384 | `?CTCSleep_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCTCSleep@@UAEPAXI@Z` |
| 0x004D9449 | `?CTCWobble_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCTCWobble@@UAEPAXI@Z` |
| 0x004D952B | `?CTCDestroyThingOnActionFinish_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCTCDestroyThingOnActionFinish@@UAEPAXI@Z` |
| 0x004D9564 | `?CTCDestroyThingOnSpecialAbilityFinish_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCTCDestroyThingOnSpecialAbilityFinish@@UAEPAXI@Z` |
| 0x004D9740 | `?CTCFireRangedWeaponOnLeavingStateGroup_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCTCFireRangedWeaponOnLeavingStateGroup@@UAEPAXI@Z` |
| 0x004D992B | `?CTCAbsorbHits_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCTCAbsorbHits@@UAEPAXI@Z` |
| 0x004DBF3A | `?CTCTargeted_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCTCTargeted@@UAEPAXI@Z` |
| 0x004DC7AC | `?CTCExpression_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCTCExpression@@UAEPAXI@Z` |
| 0x004DC8FA | `?CTCInterestingToVillagers_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCTCInterestingToVillagers@@UAEPAXI@Z` |
| 0x004DCBB2 | `?CTCDecapitation_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCTCDecapitation@@UAEPAXI@Z` |
| 0x004DCCB6 | `?CTCResurrectionItem_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCTCResurrectionItem@@UAEPAXI@Z` |
| 0x004DCDE1 | `?CTCDRumble_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCTCDRumble@@UAEPAXI@Z` |
| 0x004DCEC1 | `?CTCLightningOrb_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCTCLightningOrb@@UAEPAXI@Z` |
| 0x004DCF32 | `?CTCHasName_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCTCHasName@@UAEPAXI@Z` |
| 0x004DE431 | `?CTCStockItem_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCTCStockItem@@UAEPAXI@Z` |
| 0x004E09A1 | `?CTCCreatureItemLevitationNymph_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCTCCreatureItemLevitationNymph@@UAEPAXI@Z` |
| 0x004E28D5 | `?CTCGatherPointBase_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCTCGatherPointBase@@UAEPAXI@Z` |
| 0x004E2BAB | `?CTCPreCalculatedNavigationRoute_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCTCPreCalculatedNavigationRoute@@UAEPAXI@Z` |
| 0x004E755C | `?CTCBoastingPodium_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCTCBoastingPodium@@UAEPAXI@Z` |
| 0x004E7E63 | `?CTCHitLocations_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCTCHitLocations@@UAEPAXI@Z` |
| 0x00550030 | `?ScalarDeletingDestructor@CText@@QAEPAXI@Z` | `??_GCText@NUISystem@@UAEPAXI@Z` |
| 0x0072DA40 | `?CTCSpecialAbilities_scalar_deleting_destructor@@YIPAXPAVCTCSpecialAbilities@@HI@Z` | `??_GCTCSpecialAbilities@@UAEPAXI@Z` |
| 0x0072DD30 | `?ScalarDeletingDestructor@CTCInventoryMagic@@QAEPAXI@Z` | `??_GCTCInventoryMagic@@UAEPAXI@Z` |
| 0x00739D20 | `?ScalarDeletingDestructor@CTCCombat@@QAEPAXI@Z` | `??_GCTCCombat@@UAEPAXI@Z` |
| 0x007420C0 | `?CModeStrafe_scalar_deleting_destructor@@YIPAXPAVCModeStrafe@NCreatureMode@@HI@Z` | `??_GCModeStrafe@NCreatureMode@@UAEPAXI@Z` |
| 0x00743880 | `?CModeDragonFlying_scalar_deleting_destructor@@YIPAXPAUCModeDragonFlying@@HI@Z` | `??_GCModeDragonFlying@NCreatureMode@@UAEPAXI@Z` |
| 0x00750A60 | `?CTCDiscovery_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCTCDiscovery@@UAEPAXI@Z` |
| 0x00756CC0 | `?CTCHeroRememberCrimes_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCTCHeroRememberCrimes@@UAEPAXI@Z` |
| 0x007711E0 | `?CTCThingUIDDummyForSerialisation_scalar_deleting_destructor@@YIPAXPAVCTCThingUIDDummyForSerialisation@@HI@Z` | `??_GCTCThingUIDDummyForSerialisation@@UAEPAXI@Z` |
| 0x007D2200 | `?CTCTavernGameCoinBase_scalar_deleting_destructor@@YIPAXPAUCTCTavernGameCoinBase@@HI@Z` | `??_GCTCTavernGameCoinBase@@UAEPAXI@Z` |
| 0x007D2240 | `?CTCTavernGameShoveHaPenny_scalar_deleting_destructor@@YIPAXPAUCTCTavernGameShoveHaPenny@@HI@Z` | `??_GCTCTavernGameShoveHaPenny@@UAEPAXI@Z` |
| 0x007D4D90 | `?ScalarDeletingDestructor@CTCTavernGameCoinGolf@@QAEPAXI@Z` | `??_GCTCTavernGameCoinGolf@@UAEPAXI@Z` |
| 0x00A9C980 | `@FableDestVal_00a9c980@4` | `??1C3DMeshFileHelperPointChunk@@UAE@XZ` |
| 0x00A9C9A0 | `@FableDestVal_00a9c9a0@4` | `??1C3DMeshFileDummyObjectChunk@@UAE@XZ` |
| 0x00AAB1A0 | `?ScalarDeletingDestructor@C3DMeshFileDummyObjectChunk@@QAEPAXI@Z` | `??_GC3DMeshFileDummyObjectChunk@@UAEPAXI@Z` |

**Local classes replaced by shared headers.** These rows wrote their own copies of classes that have a shared header, or that more than one row needs.

| Row | Local classes at HEAD that are gone | Local classes that stay |
|---|---|---|
| 0x00455CAB | CEngineLocalDetailGeneratorDef | none |
| 0x004567BF | CCameraManagerDef | none |
| 0x0045728B | CSpecialAbilitiesMultiArrowDef | none |
| 0x004576BF | CSpecialAbilitiesForcePushDef | none |
| 0x004C5D80 | CTCGraphicAppearance | none |
| 0x004D7AAD | CCharString CTCBase | none |
| 0x004D7B06 | CTCBase | none |
| 0x004D7B3F | CTCBase | none |
| 0x004D7D62 | CTCBase | none |
| 0x004D7DBC | CTCBase | none |
| 0x004D7E20 | CTCBase | none |
| 0x004D7F5F | CTCBase | none |
| 0x004D8036 | CTCBase | none |
| 0x004D8466 | CTCBase | none |
| 0x004D852B | CTCBase | none |
| 0x004D8655 | CTCBase | none |
| 0x004D86D4 | CTCBase | none |
| 0x004D88D6 | CTCBase | none |
| 0x004D895F | CTCBase | none |
| 0x004D8B82 | CTCBase | none |
| 0x004D8BC5 | CTCBase | none |
| 0x004D8C6B | CTCBase | none |
| 0x004D8CF4 | CTCBase | none |
| 0x004D8EA9 | CTCBase | none |
| 0x004D9021 | CTCBase | none |
| 0x004D90AA | CTCBase | none |
| 0x004D9305 | CTCBase | none |
| 0x004D9384 | CTCBase | none |
| 0x004D9449 | CTCBase | none |
| 0x004D952B | CTCBase | none |
| 0x004D9564 | CTCBase | none |
| 0x004D9740 | CTCBase | none |
| 0x004D992B | CTCBase | none |
| 0x004DBF3A | CTCTargeted | none |
| 0x004DC7AC | CTCExpression | none |
| 0x004DC8FA | CTCInterestingToVillagers | none |
| 0x004DCBB2 | CTCDecapitation | none |
| 0x004DCCB6 | CTCResurrectionItem | none |
| 0x004DCDE1 | CTCDRumble | none |
| 0x004DCEC1 | CTCLightningOrb | none |
| 0x004DCF32 | CTCHasName | none |
| 0x004DE431 | CTCStockItem | none |
| 0x004E09A1 | CTCCreatureItemLevitationBase | none |
| 0x004E28D5 | CTCGatherPointBase | none |
| 0x004E2BAB | CTCPreCalculatedNavigationRoute | none |
| 0x004E755C | CTCBoastingPodium | none |
| 0x004E7E63 | CTCHitLocations | none |
| 0x00550030 | CText | none |
| 0x0072C6E0 | CTCSpecialAbilities CUndeadFollower CUndeadFollowerList _Node | none |
| 0x0072DA40 | CTCSpecialAbilities | none |
| 0x0072DD30 | CTCInventoryMagic | none |
| 0x00739D20 | CTCCombat | none |
| 0x007420C0 | CModeStrafe | none |
| 0x00743880 | CModeDragonFlying | none |
| 0x00750A60 | CTCBase | none |
| 0x007711E0 | CTCBase CTCThingUIDDummyForSerialisation | none |
| 0x007D09C0 | CDefVirtual CPrizeScoreDef CRefCounted CRetailVector CTCTavernGame CTCTavernGameCoinBase CTCTavernGameShoveHaPenny CTavernGameDef Coin SRetailAllocProxy | none |
| 0x007D2200 | CTCTavernGameCoinBase | none |
| 0x007D2240 | CTCTavernGameShoveHaPenny | none |
| 0x007D49E0 | CDefVirtual CPrizeScoreDef CRefCounted CRetailVector CTCTavernGame CTCTavernGameCoinBase CTCTavernGameCoinGolf CTavernGameDef Coin SRetailAllocProxy | none |
| 0x007D4D90 | CTCTavernGameCoinGolf | none |
| 0x00A9AD00 | C3DMeshFileLoader CChunkedFileChunk CChunkedFileSuperChunk | none |
| 0x00A9C980 | CChunkedFileSuperChunk FableDestHost_00a9c980 | none |
| 0x00A9C9A0 | CChunkedFileSuperChunk FableDestHost_00a9c9a0 | none |
| 0x00A9D3F0 | C3DMeshFileConvexVolumeChunk CCharString CChunkedFileSuperChunk CPlaneArray | none |
| 0x00AAB1A0 | C3DMeshFileDummyObjectChunk | none |

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CTCSpecialAbilities.h | FABLE_RETAIL_CTCSPECIALABILITIES_VSLOTS_REST | declares OnSerialise, FrameUpdate, GetInterfaceType, GetClassTypeName and the private OnKill, so that the class table has all 28 slots | 0x0072C6E0 |
| engine/CTCTavernGameCoinBase.h | FABLE_RETAIL_CTCTAVERNGAMECOINBASE_CTOR_BODY | the body of the inline constructor of CTCTavernGameCoinBase (0x007D21B0); the declaration needs FABLE_RETAIL_SHOVE_FRAME_PASS23 | 0x007D09C0 0x007D49E0 |

**Tests.** All 70 rows have a new test that links the object of the row; none of them links without it. At HEAD the tests were models or only printed the word that the script looks for. A test follows the calls down to the functions outside the object: each call, its address and its order, the flags 0, 2 and 1, the freed pointer and the returned pointer. Each test was run again with one instruction of the object changed at a time: 718 of 718 changed objects failed by the gate's rule. Not counted are 3 changes in 0x0072C6E0 in the branch that shortens the ability vector, which is empty there. The tests of 12 rows printed the name of another class (CLandscapeBackgroundPatch or CEngineSubPrimitiveText); they name their own class now (CATALOG_EDITS.tsv, PassPattern).

**Comments.** The head comment of a thin row is four lines: the name, the Leaf line, the address and the file that writes the function. The length of 0x0072C6E0 is right now (161 bytes, not 159). In 0x007D09C0 and 0x007D49E0 the size of a prize score is right now: 0x30 bytes, with Score at +0x28, not 8 bytes.

## 2. Evidence

- The own function of every row was compiled at HEAD and with the kit and compared with Fable.exe: same bytes, same relocation places. Every changed call was read from Fable.exe (target address of the call), not from the text.
- Class tables (`vtgate2.py`), HEAD against kit: no row gets worse.
- Slot names against the homes: all 2510 slots of the 78 class tables in the objects of the kit were read; the function at each address of Fable.exe has the same name in the table and in its own row (0 others, 0 slots without a row).
- No used copy in the kit's objects differs from its home.

## 3. Open work

- Rows outside the kit that still call one of these functions by another name (target: rows): 0x00550030: 0x00550010, 0x00550020.
- 0x00A9C910, 0x00A9C930, 0x00A9C950 and 0x00A9C960 are the implicit destructors of Bone, Material, MaterialExt and Map by the same proof; their rows still have stand-in names. They can become thin rows of 0x00A9BBE0.
- 0x007D1AA0, the destructor of CTCTavernGameCoinBase, can become a thin row of 0x007D09C0, whose file writes it with the same 65 bytes.
- 0x00749A50, see on top.

## 4. Checks

- Each row was compiled at HEAD and with the kit; the row's own function is byte-equal to Fable.exe in all 70.
- Behaviour tests (`logs/kit_tests.log`): 70 rows, 0 not passed.
- Class tables (gate step 6, run ahead on the built objects): 70 rows pass, 0 stop.
- Call targets (step 4c): C_NGDEL_1: 165 references, 0 BAD, 0 BAD VALUE, 0 stand-in, 0 names without home or binding, 0 rows not read, 0 reviewed, 0 funclet rows left out
- Row data (step 4d): C_NGDEL_1: 70 rows read, 0 things compared, 0 rows differ, 0 not read, 0 without an object, 0 library rows left out
- Copies (step 6b, run ahead): 70 row objects, 0 clashes; 66 new self names, 15 identical pick-any copies elsewhere, 0 outside copies that differ.
- Stage files compiled again on the present head and every copy read against Fable.exe: COPIES DIFFERENT, NEW 0; NONAME lines 1.
- Call sites of the renamed homes in Fable.exe (`callkit.py`): C_NGDEL_1 renamed homes 65 call sites 4 groups to look at 1
- Local classes (`local_models.py`): 70 sources, 0 new models, OK.
- Access letters against the PDBs (`access.py`): 1246 names, 0 wrong.
- The builder's check (`LAND_BUILDER=1 land_check.sh`: steps 0 to 6b, the tracker and the size guard) passed on FullDecomp-C 9e2cb8024d (`logs/land_check.log`, last line). Steps 7b, 7c and 7d and the selection report were read ahead on its objects, without a stop.
- **Selection change (step 7d).** 65 homes, 0x00455899, 0x00455CAB, 0x004567BF, 0x0045728B, 0x004576BF, 0x004583DE, 0x004C5D80, 0x004D7AAD, 0x004D7B06, 0x004D7B3F, 0x004D7D62, 0x004D7DBC, 0x004D7E20, 0x004D7F5F, 0x004D8036, 0x004D8466, 0x004D852B, 0x004D8655, 0x004D86D4, 0x004D88D6, 0x004D895F, 0x004D8B82, 0x004D8BC5, 0x004D8C6B, 0x004D8CF4, 0x004D8EA9, 0x004D9021, 0x004D90AA, 0x004D9305, 0x004D9384, 0x004D9449, 0x004D952B, 0x004D9564, 0x004D9740, 0x004D992B, 0x004DBF3A, 0x004DC7AC, 0x004DC8FA, 0x004DCBB2, 0x004DCCB6, 0x004DCDE1, 0x004DCEC1, 0x004DCF32, 0x004DE431, 0x004E09A1, 0x004E28D5, 0x004E2BAB, 0x004E755C, 0x004E7E63, 0x00550030, 0x0072DA40, 0x0072DD30, 0x00739D20, 0x007420C0, 0x00743880, 0x00750A60, 0x00756CC0, 0x007711E0, 0x007D2200, 0x007D2240, 0x007D4D90, 0x00A9C980, 0x00A9C9A0, 0x00A9D3F0, 0x00AAB1A0, go from strong to pick-any: 62 deleting destructors, 3 with the reason in HOME_CHANGE.tsv (0x00A9C980, 0x00A9C9A0, 0x00A9D3F0).
- The builder's check (LAND_BUILDER=1: steps 0 to 6b, the tracker, the size guard) passed on this stage on 9e2cb8024d (`logs/land_check.log`); the full gate runs once, at the landing.

## Landing

- Queue subject: land: 62 scalar deleting destructors and three implicit destructors come from the unit that writes the class table (70 rows)
- Body: Work of the combined order (names and wrong copies). 62 rows held a hand-written stand-in for the compiler's scalar deleting destructor. Each is a thin row now: it includes the file of a landed row that writes the class table, and with it VC7.1 writes the function under its real name ??_G. That is the file of a constructor (for 0x007D2200 the constructor of a derived class). 0x00A9C980 is the implicit destructor of C3DMeshFileHelperPointChunk, written in the same way by the file of 0x00AA9E10; 0x00A9C9A0 and 0x00A9D3F0 are those of C3DMeshFileDummyObjectChunk and C3DMeshFileConvexVolumeChunk, out of the file of 0x00A9BBE0. The constructors 0x007D09C0 and 0x007D49E0 stand on the shared headers, and their base class has no __declspec(novtable) any more; its inline constructor is written once, in engine/CTCTavernGameCoinBase.h. The constructor 0x0072C6E0 gets one switch that cures two wrong copies in its object. No function changes its bytes. All 70 rows have a new test that runs the row's own code. 0x00A9AD00 is a thin row of 0x00A9BBE0, whose file defines it already, and 0x004DB4D7 loses one unused copy.
