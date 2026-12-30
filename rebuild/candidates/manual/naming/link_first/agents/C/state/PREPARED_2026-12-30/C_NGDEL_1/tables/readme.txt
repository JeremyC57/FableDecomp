[title]
deleting destructors by their real names, written by the unit of the constructor, 70 rows
[intro]
Account C link-first kit, from the combined order (names and wrong copies), lane 2. No function changes: every row's own bytes are Fable.exe's before and after.

**On top: what needs reading**

- **0x00A9C980 is the destructor of C3DMeshFileHelperPointChunk, not of C3DMeshFileDummyObjectChunk**, as the manifest and the order had it. The file of C3DMeshFileLoader's constructor 0x00A9BBE0 writes the implicit destructors of its chunk classes in the order Bone, Material, MaterialExt, Map, HelperPoint, DummyObject. Fable.exe has them in this order at 0x00A9C910, 0x00A9C930, 0x00A9C950, 0x00A9C960, 0x00A9C980 and 0x00A9C9A0, and all six are equal. The one caller of 0x00A9C980, the deleting destructor of DummyObject 0x00AAB1A0, calls it as the destructor of HelperPoint in the compiled file too. FableWin.pdb and Ego_d.pdb have the name. **The name of DummyObject belongs to 0x00A9C9A0**, which had a stand-in name; it has no caller. FableWin.pdb has that name. Both functions become pick-any copies (HOME_CHANGE.tsv): the class records of Ego_r.pdb and FableWin.pdb call them compiler-generated.
- **0x007D09C0 and 0x007D49E0, the constructors of the two coin games, declared their base class with `__declspec(novtable)`.** That was an invention, and it hid 0x007D2200: without it the file of 0x007D09C0 writes the deleting destructor of CTCTavernGameCoinBase, equal to 0x007D2200. Both rows use the shared headers. A new switch, off by default, FABLE_RETAIL_CTCTAVERNGAMECOINBASE_CTOR_BODY in engine/CTCTavernGameCoinBase.h gives the body of the base class' inline constructor (0x007D21B0), which both rows expand.
- **0x00A9C9A0 and 0x00A9D3F0 are not in the order.** 0x00A9C9A0 came in for its name. Its file 0x00A9BBE0 also writes the destructor of C3DMeshFileConvexVolumeChunk as a pick-any copy, and the landed row 0x00A9D3F0 had that function written out by hand, with local classes and `__declspec(novtable)`, as a strong one. Both class records call it compiler-generated (name in FableWin.pdb), so it is a thin row of the same file now, a pick-any copy too (HOME_CHANGE.tsv).
- **A pair that is there at HEAD already:** the object of 0x00A9BBE0, and with it 0x00A9C9A0 and 0x00A9D3F0, holds a strong C3DMeshFileLoader::AddChunkType next to its home 0x00A9AD00 and the row 0x00A9B930.
- **0x004E7683 (CTCLightningNode) is the one row whose file is the destructor's (0x004E769F), not the constructor's.** The landed text of 0x004E769F gets the class table only through a function that is not in the game, CreateLightningNode, with `new CTCLightningNode(owner)` and a constructor that takes a pointer; the real one takes a reference. The file of the real constructor 0x004E6D17 also writes the deleting destructor equal to Fable.exe (28 bytes), but the destructor that this one calls comes out of it with 35 bytes, and Fable.exe has 64 at 0x004E769F: its local classes leave out the destructors of the definition pointer and of the vector. This kit changes neither file.
- **0x007D21B0 has no row.** The file of 0x007D09C0 also writes the constructor of CTCTavernGameCoinBase, 57 bytes, equal to Fable.exe at 0x007D21B0 (no caller; it stores the table 0x0126F224).
- **0x0072DD10 is not in the order; it is here for its name.** It is CTCInventoryMagic::OnItemSelected (FableWin.pdb and Ego_d.pdb), and the row had the stand-in name `_Clear@8`. The object of 0x0072DD30 now holds the class table 0x012668EC, whose slot 33 names the real function. In Fable.exe that slot is the only place with its address, and nothing calls it directly. The row uses the shared class engine/CTCInventoryMagic.h; its test links the row's object, and all 3 errors put into the row's text are caught.
- **0x00749A50 (CTCNoise) stays as it is at HEAD.** The file of its constructor 0x00749810 also writes ??_GCTCNoiseDef: 30 bytes, built for speed, with a call of ~CTCNoiseDef. Its home 0x0044F71B has 34 bytes, built for size, with that destructor expanded, and the class table in the object uses the copy. The prepared text went round this with an empty constructor and a class of its own, which are not in the game.
- **0x00550010 and 0x00550020, outside the kit, call the home 0x00550030 as `??_ECText`, same at HEAD.** The home holds the scalar deleting destructor of NUISystem::CText. C_ONE_17 gives it the name `??_GCText`.
- **0x00AA9E10 left the kit:** nothing changes in it.
- **0x0072C6E0, the constructor of CTCSpecialAbilities, is not in the order; it is here for its copies.** The file of 0x0072DA40 includes it, and at HEAD its object has vector<bool>::resize with 85 bytes and erase with 58. Fable.exe has 53 at 0x00467686 and 52 at 0x004676BB, both built for size. The switch FABLE_RETAIL_STLP_BOOL_VECTOR_SIZE_OWNERS_PASS26, which the landed row of 0x004676BB uses already, gives both copies their bytes and leaves the constructor equal.
- **0x0072C6E0 stands on engine/CTCSpecialAbilities.h now,** with a `std::list` for the followers. The header lacked five virtual functions of the class table (OnSerialise, FrameUpdate, OnKill, GetInterfaceType, GetClassTypeName); a new switch declares them, FABLE_RETAIL_CTCSPECIALABILITIES_VSLOTS_REST, off by default. The constructor keeps Fable.exe's 161 bytes and the class table its 28 slots.
[more]
**Not a plain rename.** A deleting destructor is written by the compiler, never by hand. The rows held a free function or a method with an invented name in its place, so no class table could call it by its name. The kit has 70 rows.

**Renamed homes.** 66 homes change their name. All new names are in the PDBs.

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
| 0x004E7683 | `?CTCLightningNode_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCTCLightningNode@@UAEPAXI@Z` |
| 0x004E7E63 | `?CTCHitLocations_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCTCHitLocations@@UAEPAXI@Z` |
| 0x00550030 | `?ScalarDeletingDestructor@CText@@QAEPAXI@Z` | `??_GCText@NUISystem@@UAEPAXI@Z` |
| 0x0072DA40 | `?CTCSpecialAbilities_scalar_deleting_destructor@@YIPAXPAVCTCSpecialAbilities@@HI@Z` | `??_GCTCSpecialAbilities@@UAEPAXI@Z` |
| 0x0072DD10 | `_Clear@8` | `?OnItemSelected@CTCInventoryMagic@@UAEXJAA_N@Z` |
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

**Edited headers and new switches** (off by default, no change for a row that does not set them):

| Header | Switch | What it does | Rows that set it |
|---|---|---|---|
| engine/CTCSpecialAbilities.h | FABLE_RETAIL_CTCSPECIALABILITIES_VSLOTS_REST | declares OnSerialise, FrameUpdate, GetInterfaceType, GetClassTypeName and the private OnKill, so that the class table has all 28 slots | 0x0072C6E0 |
| engine/CTCTavernGameCoinBase.h | FABLE_RETAIL_CTCTAVERNGAMECOINBASE_CTOR_BODY | the body of the inline constructor of CTCTavernGameCoinBase (0x007D21B0); the declaration needs FABLE_RETAIL_SHOVE_FRAME_PASS23 | 0x007D09C0 0x007D49E0 |

**Tests.** All 70 rows have a new test that links the object of the row; none of them links without it. At HEAD the tests were models or only printed the word that the script looks for. A test follows the calls down to the functions outside the object: each call, its address and its order, the flags 0, 2 and 1, the freed pointer and the returned pointer. Each test was run again with one instruction of the object changed at a time: 721 of 721 changed objects failed by the gate's rule. Not counted are 3 changes in 0x0072C6E0 in the branch that shortens the ability vector, which is empty there. The tests of 12 rows printed the name of another class (CLandscapeBackgroundPatch or CEngineSubPrimitiveText); they name their own class now (CATALOG_EDITS.tsv, PassPattern).

**Comments.** The head comment of a thin row is four lines: the name, the Leaf line, the address and the file that writes the function. The length of 0x0072C6E0 is right now (161 bytes, not 159). In 0x007D09C0 and 0x007D49E0 the size of a prize score is right now: 0x30 bytes, with Score at +0x28, not 8 bytes.
[open]
- 0x00A9C910, 0x00A9C930, 0x00A9C950 and 0x00A9C960 are the implicit destructors of Bone, Material, MaterialExt and Map by the same proof; their rows still have stand-in names. They can become thin rows of 0x00A9BBE0.
- 0x007D1AA0, the destructor of CTCTavernGameCoinBase, can become a thin row of 0x007D09C0, whose file writes it with the same 65 bytes.
- 0x004E769F and 0x004E6D17 each hold a local CTCLightningNode; one shared class would let 0x004E7683 follow the constructor and make CreateLightningNode needless.
- 0x00749A50, see on top.
[subject]
63 scalar deleting destructors and three implicit destructors come from the unit that writes the class table (70 rows)
[body]
Work of the combined order (names and wrong copies). 63 rows held a hand-written stand-in for the compiler's scalar deleting destructor. Each is a thin row now: it includes the file of a landed row that writes the class table, and with it VC7.1 writes the function under its real name ??_G. For 62 of the 63 that is the file of a constructor (for 0x007D2200 the constructor of a derived class); for 0x004E7683 it is the file of the destructor. 0x00A9C980 is the implicit destructor of C3DMeshFileHelperPointChunk, written in the same way by the file of 0x00AA9E10; 0x00A9C9A0 and 0x00A9D3F0 are those of C3DMeshFileDummyObjectChunk and C3DMeshFileConvexVolumeChunk, out of the file of 0x00A9BBE0. The constructors 0x007D09C0 and 0x007D49E0 stand on the shared headers, and their base class has no __declspec(novtable) any more; its inline constructor is written once, in engine/CTCTavernGameCoinBase.h. The constructor 0x0072C6E0 gets one switch that cures two wrong copies in its object. No function changes its bytes. 0x0072DD10, CTCInventoryMagic::OnItemSelected, gets its real name, which a class table of the kit needs. All 70 rows have a new test that runs the row's own code.
[checks]
