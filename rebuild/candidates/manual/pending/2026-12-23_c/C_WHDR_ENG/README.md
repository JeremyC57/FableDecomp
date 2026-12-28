# C_WHDR_ENG: 5 new and 103 edited shared headers with switches that are off by default (header only)

Account C, combined order (names and wrong copies), lane 2. No row, no test, no name changes.

**On top: what needs reading**

- **No row changes in this kit.** The rows that set the switches follow in later kits.
- **Everything new stands behind a switch**, or in a new file that no landed file includes. 1247 lines are added and 10 taken away; the 10 are condition lines, or a line that a new condition now stands before.
- **Not in this kit:** engine/CPersonalScript_EmptyScript.h, engine/CPersonalScript_alextestScript.h and engine/NGraphicAppearance_CTCGraphicAppearance_HelperPoint.h. Their changes are read without a switch, so they come with the rows that read them.

## 1. What is added, and why

Many rows carry a wrong copy of a function that has its home in another row, or a class of their own although a shared header exists. Research measured per row which declaration or body the
compiler has to see there. Each of these forms is now a switch of the shared header, so that a row can name it instead of keeping a class of its own.

| Header | State | Lines added | taken away | New switches (off by default) |
|---|---|---|---|---|
| fable_string.h | edited | 6 | 0 | FABLE_RETAIL_CWIDESTRINGDATA_EQ_DIRECT |
| fable_threaded_file.h | edited | 8 | 0 | FABLE_RETAIL_CTHREADEDFILE_SETOBJECTPRIORITY |
| engine/C3DMeshFileMaterialChunk.h | edited | 10 | 0 | FABLE_RETAIL_C3DMESHFILEMATERIALCHUNK_HASEXTENDEDPROPERTIES_DECL |
| engine/CAIBrain.h | edited | 5 | 0 | FABLE_RETAIL_CAIBRAIN_FINDNEXTSTATEGROUPTOUSE_DECL |
| engine/CAIStateGroupBase.h | edited | 5 | 0 | FABLE_RETAIL_CAISTATEGROUPBASE_DESTROYITEM_DECL |
| engine/CAIStateGroup_WorkAtSchool.h | edited | 30 | 0 | FABLE_RETAIL_CAISTATEGROUP_WORKATSCHOOL_CROUCHANDTALK_DECL, FABLE_RETAIL_CAISTATEGROUP_WORKATSCHOOL_PLAYLOOP_DECL, FABLE_RETAIL_CAISTATEGROUP_WORKATSCHOOL_STANDANDTEACH_DECL |
| engine/CBankFile.h | edited | 17 | 0 | FABLE_RETAIL_CBANKFILE_FINDINDEXBYPATHNAME, FABLE_RETAIL_CBANKFILE_READDATA_DECL |
| engine/CBankFileEntryUpdateData.h | edited | 15 | 0 | FABLE_RETAIL_CBANKFILEENTRYUPDATEDATA_CLEARINFO |
| engine/CBlendedEnvironmentTheme.h | edited | 5 | 0 | FABLE_RETAIL_CBLENDEDENVIRONMENTTHEME_COPY_CTOR_DECL |
| engine/CCodeSectionManager.h | edited | 4 | 0 | FABLE_RETAIL_CCODESECTIONMANAGER_CSECTIONDESC_PUBLIC |
| engine/CContainmentVolume.h | edited | 15 | 0 | FABLE_RETAIL_CCONTAINMENTVOLUME_SAVEBINARY_DECL |
| engine/CDecal.h | edited | 14 | 0 | FABLE_RETAIL_CDECAL_GETPARENTHANDLE_FORCEINLINE, FABLE_RETAIL_CDECAL_SETPRIMITIVEINFO_FORCEINLINE |
| engine/CDefClassBase.h | edited | 20 | 1 | FABLE_RETAIL_CDEFCLASSBASE_ASSIGN_FORCEINLINE |
| engine/CDefPointer.h | edited | 20 | 0 | FABLE_RETAIL_CDEFPOINTER_CAPPEARANCEMODIFIERDEF_SETDYNAMICCAST_SIZE_BODY |
| engine/CDefinitionManager.h | edited | 21 | 3 | FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CUIMISCTHINGSDEF_SIZE_BODY_EXPANDED, FABLE_RETAIL_CDEFINITIONMANAGER_SCRAMBLEDEFS_DECL |
| engine/CDisplayViewManager.h | edited | 8 | 0 | FABLE_RETAIL_CDISPLAYVIEWMANAGER_SETVIEW |
| engine/CEnginePrimitiveTypeInfo.h | edited | 10 | 0 | FABLE_RETAIL_CENGINEPRIMITIVETYPEINFO_REGISTERPRIMITIVEMANAGER_DECL |
| engine/CEngineSceneMap.h | edited | 11 | 0 | FABLE_RETAIL_CENGINESCENEGRID_DTOR_DECL, FABLE_RETAIL_CENGINESCENEMAP_IMPLICIT_DTOR |
| engine/CEngineScreenEffectColourFilter.h | edited | 15 | 0 | FABLE_RETAIL_CENGINESCREENEFFECTCOLOURFILTER_UPDATEUVS_DECL |
| engine/CEngineScreenEffectGlowRenderer.h | edited | 30 | 0 | FABLE_RETAIL_CENGINESCREENEFFECTGLOWRENDERER_SETVALUESFROMENVIRONMENTTHEME_DECL, FABLE_RETAIL_CENGINESCREENEFFECTGLOWRENDERER_SHOWGLOWTEXTURE_DECL |
| engine/CEngineTextureDecal_STLHelpers.h | edited | 4 | 0 | FABLE_RETAIL_STLP_BLEND_VECTOR_COPY_CALLED |
| engine/CEngineWaterBackgroundSubPatch.h | edited | 5 | 0 | FABLE_RETAIL_CENGINEWATERBACKGROUNDSUBPATCH_TESSELATEPATCH_DECL |
| engine/CEntityScriptBindingBase.h | edited | 4 | 0 | FABLE_RETAIL_CENTITYSCRIPTBINDINGBASE_CSCRIPTBASE_FRIEND |
| engine/CGameMap.h | edited | 24 | 0 | FABLE_RETAIL_CGAMEMAP_CTOR, FABLE_RETAIL_CGAMEMAP_INLINE_DTOR |
| engine/CHitLocationDef.h | edited | 4 | 0 | FABLE_RETAIL_CHITLOCATIONDEF_IMPLICIT_DTOR |
| engine/CIDrawEnvironment.h | edited | 4 | 0 | FABLE_RETAIL_CIDRAWENVIRONMENTPARAMS_THEMECHANNEL_COPY_DECL_ONLY |
| engine/CInputProcessGameBase.h | edited | 4 | 0 | FABLE_RETAIL_INPUTPROCESS_GETMOUSEMOVEMENT_DECL |
| engine/CIntelligentPointer.h | edited | 52 | 1 | FABLE_RETAIL_CINTELLIGENTPOINTER_CTHINGBUILDING_SPEED_DELETE, FABLE_RETAIL_CINTELLIGENTPOINTER_CTHINGPLAYERCREATURE_SPEED_DELETE, FABLE_RETAIL_CINTELLIGENTPOINTER_CTHING_CONST_SPEED_DELETE, FABLE_RETAIL_CINTELLIGENTPOINTER_CTHING_DTOR_FORCEINLINE, FABLE_RETAIL_CINTELLIGENTPOINTER_CTHING_SPEED_DELETE, FABLE_RETAIL_CINTELLIGENTPOINTER_CVILLAGETASKTORCH_SIZE_DELETE, FABLE_RETAIL_CINTELLIGENTPOINTER_POINTEE_OPAQUE |
| engine/CIntelligentPointer_SizeOwner.inl | new | 33 | 0 | - |
| engine/CIsHouseLargerThan.h | new | 9 | 0 | - |
| engine/CItem.h | edited | 10 | 0 | FABLE_RETAIL_CITEM_ISQUESTPERSISTENT_DECL |
| engine/CLipSyncDataBankEntry.h | edited | 5 | 0 | FABLE_RETAIL_CLIPSYNCDATABANKENTRY_CTOR |
| engine/CParticle.h | edited | 9 | 0 | FABLE_RETAIL_CPARTICLE_PRIMITIVEINFO_FORCEINLINE |
| engine/CPersistContext_TransferC3DVectorSize.h | new | 50 | 0 | FABLE_RETAIL_CPERSISTCONTEXT_TRANSFER_BODY |
| engine/CPhysicalPrimitiveInit.h | edited | 7 | 0 | FABLE_RETAIL_CPHYSICALPRIMITIVEINIT_INLINE_CTOR_DTOR |
| engine/CPixelFormat.h | edited | 20 | 0 | FABLE_RETAIL_CPIXELFORMAT_ISCOMPRESSED_DECL, FABLE_RETAIL_CPIXELFORMAT_ISSIGNED_DECL |
| engine/CPlayer.h | edited | 9 | 0 | FABLE_RETAIL_CPLAYER_INITPLAYERGUI_DECL, FABLE_RETAIL_CPLAYER_SETPLAYERCHARACTER |
| engine/CPlayerManager.h | edited | 20 | 0 | FABLE_RETAIL_CPLAYERMANAGER_GETMULTIPLAYERCOLOUR_DECL, FABLE_RETAIL_CPLAYERMANAGER_GETSPIRITSCORETEXT_DECL |
| engine/CQ_BanditCampBossBattleScript.h | edited | 4 | 2 | FABLE_RETAIL_BANDIT_CAMP_ASSASSIN_MAIN_DECL_ONLY |
| engine/CQ_HeroSoulsBriarScript.h | edited | 3 | 0 | FABLE_RETAIL_CQ_HEROSOULSBRIARSCRIPT_CBRIARROSE_CTOR |
| engine/CQ_NewOakValeIntroScript.h | edited | 6 | 0 | FABLE_RETAIL_CQ_NEWOAKVALEINTROSCRIPT_CNOVI_AFFAIRWIFE_CTOR, FABLE_RETAIL_CQ_NEWOAKVALEINTROSCRIPT_CNOVI_TEDDYGIRL_CTOR |
| engine/CQ_OpeningGraveyardSecretPassageScript.h | edited | 6 | 0 | FABLE_RETAIL_CQ_OPENINGGRAVEYARDSECRETPASSAGESCRIPT_CSECRETPASSAGEMAN_CTOR, FABLE_RETAIL_CQ_OPENINGGRAVEYARDSECRETPASSAGESCRIPT_CSECRETPASSAGEWOMAN_CTOR |
| engine/CQ_TraderConflictEvilScript.h | edited | 4 | 0 | FABLE_RETAIL_CQ_TRADERCONFLICTEVILSCRIPT_CTOR |
| engine/CQuestManager.h | edited | 29 | 0 | FABLE_RETAIL_CQUESTMANAGER_ACTIVATEQUESTINFO_RANGE_CALLS, FABLE_RETAIL_CQUESTMANAGER_ADDAVAILABLEQUESTCARDTYPE |
| engine/CRegionDef.h | edited | 13 | 0 | FABLE_RETAIL_CREGIONDEF_SOUNDMAP |
| engine/CRenderManagerCore.h | edited | 15 | 0 | FABLE_RETAIL_CRENDERMANAGERCORE_INIT_DECL |
| engine/CShoveHaPennyRegionDef.h | edited | 18 | 0 | FABLE_RETAIL_CSHOVEHAPENNYREGIONDEF_ASSIGN_MEMBERS |
| engine/CSkeletalMorphResourceManager.h | edited | 4 | 0 | FABLE_RETAIL_CSKELETALMORPHRESOURCEMANAGER_IMPLICIT_DTOR |
| engine/CSkeletalMorphs.h | edited | 7 | 0 | FABLE_RETAIL_CISSKELETALMORPHLOWERPRIORITYTHAN |
| engine/CSmallVector.h | edited | 5 | 0 | FABLE_RETAIL_CSMALLVECTOR_RESIZE_NOINLINE_PUSH_BACK |
| engine/CTCAISummon.h | edited | 5 | 0 | FABLE_RETAIL_CTCAISUMMON_GETNUMBERMYSUMMONLIMIT |
| engine/CTCActivationTrigger.h | edited | 3 | 0 | FABLE_RETAIL_CTCACTIVATIONTRIGGER_SETRECEPTOR |
| engine/CTCBed.h | edited | 3 | 0 | FABLE_RETAIL_CTCBED_ONCREATE |
| engine/CTCCameraPointScriptedSpline.h | edited | 20 | 0 | FABLE_RETAIL_CTCCAMERAPOINTSCRIPTEDSPLINE_EDITUPDATEINSERT, FABLE_RETAIL_CTCCAMERAPOINTSCRIPTEDSPLINE_KEYCAMERA_CTORS |
| engine/CTCCombat.h | edited | 5 | 0 | FABLE_RETAIL_CTCCOMBAT_SETBLOCKPERCENTAGECHANCE |
| engine/CTCContainerRewardHero.h | edited | 5 | 0 | FABLE_RETAIL_CTCCONTAINERREWARDHERO_REWARDHEROWITHITEMS |
| engine/CTCCreatureGenerator.h | edited | 10 | 0 | FABLE_RETAIL_CTCCREATUREGENERATOR_AREALLCREATURESALIVE, FABLE_RETAIL_CTCCREATUREGENERATOR_STATREGISTERCLASS |
| engine/CTCCreatureModeManager.h | edited | 6 | 0 | FABLE_RETAIL_CMODEBASE_GETNOFRAMESBEFOREPLAYINGIDLEANIMS |
| engine/CTCCreatureOpinionOfHero.h | edited | 3 | 1 | FABLE_RETAIL_COPINIONSET_CTOR_EXPANDED |
| engine/CTCDPhysicalObstruction.h | edited | 10 | 0 | FABLE_RETAIL_CTCDPHYSICALOBSTRUCTION_IGNORE_VECTOR |
| engine/CTCDoor.h | edited | 19 | 0 | FABLE_RETAIL_CTCDOOR_FLAT_ISCLOSED, FABLE_RETAIL_CTCDOOR_ISLOCKABLEBYOWNER_DECL, FABLE_RETAIL_CTCDOOR_POSTVANDALISMCRIMEIFDESTROYED_DECL |
| engine/CTCDrainLife.h | edited | 5 | 0 | FABLE_RETAIL_CTCDRAINLIFE_CANCELMOVE_DECL |
| engine/CTCEntityEvents.h | edited | 5 | 0 | FABLE_RETAIL_CTCENTITYEVENTS_HASEVENTOFTYPECREATEDAFTERFRAME |
| engine/CTCFlashOnHit.h | edited | 12 | 0 | FABLE_RETAIL_CTCFLASHONHIT_SIZE_OWNER |
| engine/CTCGuard.h | edited | 11 | 0 | FABLE_RETAIL_CTCGUARD_DRIVER_CTOR, FABLE_RETAIL_CTCGUARD_PURE_OVERRIDE_DECLS |
| engine/CTCHeroExperience.h | edited | 10 | 0 | FABLE_RETAIL_CTCHEROEXPERIENCE_APPLYPENALTYFORDEATH_DECL |
| engine/CTCHeroMorph.h | edited | 8 | 0 | FABLE_RETAIL_CPARTICLEMORPHS_ADD, FABLE_RETAIL_CPARTICLEMORPHS_TRANSFERBINARYIN |
| engine/CTCHeroReceiveItems.h | edited | 5 | 0 | FABLE_RETAIL_CTCHERORECEIVEITEMS_GIVEITEMS |
| engine/CTCInventoryAbilities.h | edited | 12 | 0 | FABLE_RETAIL_CTCINVENTORYABILITIES_ADDABILITYTOCORRECTLIST, FABLE_RETAIL_CTCINVENTORYABILITIES_RESETASSIGNEDPC |
| engine/CTCInventoryExperience.h | edited | 10 | 0 | FABLE_RETAIL_SEXPSPENDUNDO_CTOR_DECL |
| engine/CTCLightningNode.h | edited | 17 | 1 | FABLE_RETAIL_CTCLIGHTNINGNODE_VTABLE |
| engine/CTCLook.h | edited | 6 | 0 | FABLE_RETAIL_CTCLOOK_TURNING_ANGLES_DECL |
| engine/CTCSoundPlayer.h | edited | 8 | 0 | FABLE_RETAIL_CTCSOUNDPLAYER_ENABLECRITERIASOUNDS |
| engine/CTCSpotLight.h | edited | 5 | 0 | FABLE_RETAIL_CTCSPOTLIGHT_FLAT_SETANGLE |
| engine/CTCTargeted.h | edited | 4 | 0 | FABLE_RETAIL_CTCTARGETED_FLAT_RETURNTODEFAULTTARGETINGFLAGS |
| engine/CTCTargetingPlayer.h | edited | 6 | 1 | FABLE_RETAIL_CTCTARGETINGPLAYER_SETASPICKUPNEWLOCKTARGET |
| engine/CTCTavernGame.h | edited | 5 | 0 | FABLE_RETAIL_CTCTAVERNGAME_DESTROYGAMEPIECE |
| engine/CTCTextureDecal.h | edited | 4 | 0 | FABLE_RETAIL_CTCTEXTUREDECAL_PEEKENGINEDECALS |
| engine/CTCUserActionPointBase.h | edited | 4 | 0 | FABLE_RETAIL_CTCUSERACTIONPOINTBASE_POINTSINUSE |
| engine/CTCWeapon.h | edited | 35 | 0 | FABLE_RETAIL_CTCWEAPON_GETANIMATIONSPEEDVALUE_DECL, FABLE_RETAIL_CTCWEAPON_GETWEAPONCLASS_DECL, FABLE_RETAIL_CTCWEAPON_ISCAPABLEOFSTEALTHATTACKBY_DECL, FABLE_RETAIL_CTCWEAPON_ISPROJECTILEWEAPONCLASS |
| engine/CThingFilter_IsInFOV.h | edited | 7 | 0 | FABLE_RETAIL_CTHINGFILTER_ISINFOV_TWO_RETURNS |
| engine/CThingFilter_IsNotList.h | edited | 5 | 0 | FABLE_RETAIL_THINGFILTER_ISNOTLIST_INLINE_POINTER_LIST_CTOR |
| engine/CThingFilter_OverlappingSphere.h | edited | 7 | 0 | FABLE_RETAIL_CTHINGFILTER_OVERLAPPINGSPHERE_GFSQR |
| engine/CThingNoiseFilters.h | edited | 4 | 0 | FABLE_RETAIL_CTHINGFILTER_NOISECANBEHEARDFROMPOSITION_DECL |
| engine/CV_FishermanScript.h | edited | 20 | 0 | FABLE_RETAIL_CV_FISHERMANSCRIPT_CFISHERMANWASP_ALLOC_INCLASS, FABLE_RETAIL_CV_FISHERMANSCRIPT_CFISHERMAN_ALLOC_INCLASS |
| engine/CV_MazeResearchScript.h | edited | 5 | 0 | FABLE_RETAIL_CV_MAZERESEARCHSCRIPT_CTOR |
| engine/CV_MurderTwistFinalScript.h | edited | 12 | 0 | FABLE_RETAIL_CMURDERTWISTASSASSINGUARD_OVERRIDES, FABLE_RETAIL_CV_MURDERTWISTFINALSCRIPT_CMURDERTWISTASSASSINGUARD_CTOR, FABLE_RETAIL_CV_MURDERTWISTFINALSCRIPT_CMURDERTWISTASSASSIN_CTOR |
| engine/CV_OracleScript.h | edited | 3 | 0 | FABLE_RETAIL_CV_ORACLESCRIPT_CVO_ORACLEMARKER_CTOR |
| engine/CV_TravellingHeroesScript.h | edited | 24 | 0 | FABLE_RETAIL_CTH_THUNDERBOY_OVERRIDES, FABLE_RETAIL_CTH_THUNDERGIRL_OVERRIDES, FABLE_RETAIL_CTH_TRIGGER_BOWERSTONE_OVERRIDES, FABLE_RETAIL_CTH_WHISPER_OVERRIDES |
| engine/CVertexGroupBlock.h | edited | 5 | 0 | FABLE_RETAIL_CVERTEXGROUPBLOCK_HASGROUP_NAMED_ITERATOR |
| engine/CVertexGroupBlockOptimiser.h | edited | 10 | 0 | FABLE_RETAIL_CVERTEXGROUPBLOCKOPTIMISER_COUNTREMAININGGROUPS |
| engine/CVertexShaderInput.h | edited | 4 | 0 | FABLE_RETAIL_CVERTEXSHADERINPUT_PEEKSTREAM |
| engine/CWorld.h | edited | 10 | 0 | FABLE_RETAIL_CWORLD_GETCHECKSUM_DECL |
| engine/CWorldMap.h | edited | 5 | 0 | FABLE_RETAIL_CWORLDMAP_FINDLASTUNBLOCKEDTHEME |
| engine/NAnimationEvents_CManager.h | edited | 7 | 0 | FABLE_RETAIL_NANIMATIONEVENTS_CMANAGER_ANIMHASEVENT_PARTS |
| engine/NCreatureMode_CModeIntangible.h | edited | 4 | 0 | FABLE_RETAIL_CMODEINTANGIBLE_VIRTUAL_DTOR |
| engine/NPlayerGui_CStatBar.h | edited | 11 | 0 | FABLE_RETAIL_NPLAYERGUI_CSTATBAR_CHANGETEXT_CTOR_DECL |
| engine/NTCScriptedControl_CActionTalkBase.h | edited | 9 | 0 | FABLE_RETAIL_CACTIONTALKBASE_GLOBALUSECAMERATAGS |
| engine/NThingShot_CTCShotDefinitionBase.h | edited | 10 | 0 | FABLE_RETAIL_CTCSHOTDEFINITIONBASE_ISTODIE, FABLE_RETAIL_CTCSHOTDEFINITIONBASE_KNOCKDOWN_DECLS |
| engine/NUISystem_CActionParamSLONG.h | edited | 10 | 0 | FABLE_RETAIL_CACTIONPARAMSLONG_SIZE_OWNER |
| engine/NUISystem_CActionParamULONG.h | edited | 10 | 0 | FABLE_RETAIL_CACTIONPARAMULONG_SIZE_OWNER |
| engine/NUISystem_CComponent.h | edited | 10 | 0 | FABLE_RETAIL_CACTIONPARAM_SIZE_OWNER |
| engine/NUISystem_CUIMiscThingsDef.h | edited | 5 | 0 | FABLE_RETAIL_CUIMISCTHINGSDEF_ASSIGN_DECL |
| engine/NUISystem_CUIState.h | edited | 23 | 0 | FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COMPLETE_DECLARATIONS_PASS22, FABLE_RETAIL_CRGBCOLOUR_ORIGINAL_COPY_FORCEINLINE_PASS26, FABLE_RETAIL_CUISTATE_COPY_SIZE_BODY |
| engine/THitLocationIntersectionElement.h | new | 18 | 0 | - |
| libpk/CASyncDecoder.h | new | 82 | 0 | FABLE_RETAIL_SDECODERMESSAGE_CTOR_DECL, FABLE_RETAIL_SDECODERMESSAGE_DTOR_DECL, FABLE_RETAIL_SOPENARGS_CTOR_DECL |
| libpk/CAudioFormat.h | edited | 5 | 0 | FABLE_RETAIL_CAUDIOFORMAT_CHECKPLAYABLE_DECL |
| libpk/CAudioResources.h | edited | 5 | 0 | FABLE_RETAIL_CAUDIORESOURCES_GETSAMPLERATE_DECL |

146 new switches in all. Controls of the inliner carry an `// Inline-budget:` line with the measurement.

## 2. Evidence

- 98 of the 108 files are byte for byte the prepared texts that the coordinator has read. In the other 10 the only difference is 140 asserts: new lines above them had moved them, and
  the plain macro names its typedef after the line. `lane_merge/pin_asserts.py` respells them `FABLE_STATIC_ASSERT_AT(<line at HEAD>, ...)`, so the names stay (rebuild_abi.h, GOTCHAS landing fz).
- The first gate (stage 3feef59e7c) stopped in step 4b for these names: the preprocessed text of 520 rows differed. With the pinned texts it is 520 -> 0, measured with the same preprocessing as step 4b.
- Step 4b of the gate compares the preprocessed text of every row that reaches one of these headers, with and without the kit.

## 3. Not checked

- The switches are not exercised here: no row sets them yet. Each kit that uses one compiles its rows against Fable.exe and runs their tests.

## 4. Follows

Kits of the order that wait for these headers: C_NSOUND_1, C_ONEFILE_2, C_NSOUND_2, C_NSOUND_3, C_NENGINE_1, C_NSOUND_4, C_NENGINE_2, C_NIPT2_2, C_NENGINE_3, C_WSCRIPT_5, C_NR402_3, C_NTEXT_7, C_NCURE_17, C_NCURE_18, C_NCURE_19, C_NCURE_20, C_NGDEL_2, C_NHEAD_4, C_NHEAD_5, C_NMIX_11, C_NHARD_3, C_NMIX_24, C_NHARD_13, C_NHARD_14, C_NHARD_15, C_NHARD_19, C_NHARD_16, C_NIPT2_4, C_NR402_1, C_NR403_2.

## 5. Checks

- **Selection change (step 7d).** No home changes.
- Full gate, all steps, on this stage: GATES_PASS on 52852421eb (`logs/land_check.log`).

## Landing

- Queue subject: tools: 108 shared engine headers get switches for the rows that still hold wrong copies, off by default, no row changes
- Body: The prepared cures of wrong copies need other declarations or bodies in sight than the shared headers give. Each form is a switch now, off by default, so no landed row reads another text. The rows follow in the next kits.
