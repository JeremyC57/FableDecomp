"""heads.py: the table of the headers for the README, from the switches in the diffs"""
D='''CBlendedParticleEffectSet.h|CBLENDEDPARTICLEEFFECTSET_TRANSFERBINARYOUT|declares `TransferBinaryOut`
CChestDef.h|CCHESTDEF_ALLOC|declares the constructor and `Alloc`
CCombatManager.h|CCOMBATMANAGER_REGISTERCOMBATANT|declares `UpdateAttackingCombatantsList`; `GetWorld`, one line, expanded in Fable.exe
CDisplayEngine.h|CDISPLAYENGINE_CHANGETEXTURECOLOURDEPTH|declares `ChangeTextureColourDepth`
CEngineLocalDetailLayerDef.h|CENGINELOCALDETAILLAYERDEF_COPY_CTOR_DECL|declares the copy constructor
CEnginePrimitiveHandle.h|CENGINEPRIMITIVEHANDLE_WASRENDERED|`WasRendered`, one line, expanded in Fable.exe
CFrontendGameComponent.h|CFRONTENDGAMECOMPONENT_CHANGESELECTION|declares `ChangeSelection`
CInputEvent.h|CINPUTEVENT_ALL_EVENTTYPES|all enumerators of EInputEventType (same hunk as C_NTEXT_2)
CNewFrontendGameComponent.h|CNEWFRONTENDGAMECOMPONENT_ISCONTROLLERDISCONNECTED|declares `IsControllerDisconnected`
CPersistTraits.h|CPERSISTTRAITS_CBLENDEDPARTICLEEFFECTSET_BINARYOUT, .._CHEROMARRIAGEINFO_BINARYOUT, .._CCHARSTRING_BINARYOUT|the traits of three types with `TransferBinaryOut`; two are expanded in Fable.exe
CQuestManager.h|CQUESTMANAGER_ISBETWEENIGNORINGVIGNETTES|declares `IsBetweenQuestStartAndFinishScreensIgnoringVignettes`
CSoundThemeDef.h|CSOUNDTHEMEDEF_COPY|declares `Copy` and `operator=`
CSubtitleRenderer.h|CSUBTITLERENDERER_SETTEXTINFO_IMPLICIT_DTOR|takes the declared destructor of CSetTextInfo away: the PDBs mark it as compiler-generated
CTCCarryable.h|CTCCARRYABLE_CARRIEDPOSITIONINTERPOLATORS|declares the second `GetCarriedPositionInfo`
CTCHeroStats.h|CTCHEROSTATS_RESETDEATHDEFAULTS|declares the two resets
CTCInGameMenu.h|CTCINGAMEMENU_RECEIVINGINPUT|declares five members and the friend CInputProcessInGameMenu
CTCInventoryQuests.h|CTCINVENTORYQUESTS_GETQUESTPOSITIONANDREMOVEIT|declares `GetQuestPositionAndRemoveIt`
CTCParticleAttachmentTracker.h|CTCPARTICLEATTACHMENTTRACKER_UPDATEATTACHEDPARTICLES|declares `UpdateAttachedParticles`
CTCPhysicsBase.h|CTCPHYSICSBASE_GETINTERPOLATORS|declares `GetPositionInterpolator` and `GetOrientationInterpolator`
CTCTavernGameCardBlackjack.h|CTCTAVERNGAMECARDBLACKJACK_ALLOC|declares `Alloc`
CThingManager.h|CTHINGMANAGER_ADDTOLISTS|declares `AddToPhysicalList` and `AddToGameObjectList`
CThingMapManager.h|CTHINGMAPMANAGER_REMOVEMAPWHONODEFROMCELL|declares `RemoveMapwhoNodeFromCell`
CThingMapManager.h|CTHINGMAPMANAGER_CTOR_DTOR (with .._PLACE_PASS27)|declares constructor and destructor
CUserProfileManager.h|CUSERPROFILEMANAGER_DEVICERESETCALLBACK|the class with its two bases, `OnPreDeviceReset` and `OnPostDeviceReset`
CUserProfileManager.h|CUSERPROFILEMANAGER_DELETETEMPSAVESFORPROFILE, .._LOAD|declare one and three members
CWorld.h|CWORLD_GETFRAMEASSTRING|declares `GetFrameAsString`
CWorld.h|CWORLD_GETFRAMESTARTED3DRENDERING|`GetFrameStarted3DRendering`, one line, expanded in Fable.exe
NGraphicAppearance_CTCGraphicAppearance.h|CTCGRAPHICAPPEARANCE_DRAW|declares the two `Draw`
NGraphicAppearance_CTCGraphicAppearance.h|CTCGRAPHICAPPEARANCE_UPDATERENDEREDLASTFRAMEFLAG|declares the const member; the two members that it writes are mutable
NPlayerGui_CDrawNPCName.h|NPLAYERGUI_CDRAWNPCNAME_HIDESCREENSHOTMESSAGE|`HideScreenshotMessage`, one line, expanded in Fable.exe
NUISystem_CKeyRedefiner.h|CKEYREDEFINER_RESETBUTTONCOUNTS|declares `ResetButtonCounts` and the two counters
NUISystem_CManager.h|CMANAGER_SHOWERRORMESSAGE|declares both `ShowErrorMessage` and the enum in front of the class
NUISystem_CManager.h|CMANAGER_ERRORMESSAGE_ENUMERATORS|the two enumerators of ERRORMESSAGE_TYPE'''
def table(): return '\n'.join('| %s | %s | %s |'%tuple(l.split('|')) for l in D.split('\n'))
if __name__=='__main__':
    import glob,re
    s=set(re.findall(r'^\+#.*?FABLE_RETAIL_(\w+)',''.join(open(f).read() for f in glob.glob('../../../swarm/hdr/C_NTEXT_1/*.diff')),re.M)); t=D.replace('.._CHEROM','CPERSISTTRAITS_CHEROM').replace('.._CCHARS','CPERSISTTRAITS_CCHARS').replace('.._LOAD','CUSERPROFILEMANAGER_LOAD'); print([x for x in s if x not in t])
