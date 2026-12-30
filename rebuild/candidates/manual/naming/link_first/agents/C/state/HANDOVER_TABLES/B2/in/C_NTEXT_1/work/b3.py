exec(open('b2.py').read().split("W('0046bd11'")[0])
PC='CCHARSTRING CDEFSTRINGTABLE DEF_CLASS_BASE '
W('004522c6','CSmashableDef::Transfer(CPersistContext& context) -- the three members in the order of the class',L('004522c6'),46,PC+'CSMASHABLEDEF_VIRTUAL_MODEL CSMASHABLEDEF_MEMBER_TYPES','fable_string.h engine/CDefIndex.h engine/CPersistContext.h engine/CSmashableDef.h','void CSmashableDef::Transfer(CPersistContext& context)\n{\n    context.Transfer(Smashable);\n    context.Transfer(ReplacementObject);\n    context.Transfer(SmashParticleEmitter);\n}','Slot 18 of the class table 0x01231F7C.',opt=SZ)
W('004de36b','COpinionOfHeroDef::Transfer(CPersistContext& context) -- the five members in the order of the class',L('004de36b'),0,PC+'COPINIONOFHERODEF_DEF_OVERRIDES','fable_string.h engine/CPersistContext.h engine/COpinionOfHeroDef.h','void COpinionOfHeroDef::Transfer(CPersistContext& context)\n{\n    context.Transfer(ThreatenGift);\n    context.Transfer(WillAttackCriminals);\n    context.Transfer(Personality);\n    context.Transfer(ReactionMask);\n    context.Transfer(DeedMask);\n}','Slot 18 of the class table.',opt=SZ)
M=[l for l in '''Animation AnimationInto AnimationLoop AnimationOutOf AnimationToOther AnimationToOtherInto AnimationToOtherLoop AnimationToOtherOutOf SpriteDuration SpriteGraphic
SpriteOverrideText SoundCriteria LoopSoundCriteria DummyObject GameEventType ScriptName ScriptLoadResources DeactivateScriptAtEnd PerformAfterScript OpinionDeedType Extendable
SheatheWeapons ReplaceHeldItemWhenDone TextTag ExpressionType'''.split()]
W('004569a7','CExpressionDef::Transfer(CPersistContext& context) -- every member in the order of the class',L('004569a7'),306,PC+'EXPRESSION_FRAME','fable_string.h engine/CPersistContext.h engine/CExpressionDef.h','void CExpressionDef::Transfer(CPersistContext& context)\n{\n'+''.join('    context.Transfer(%s);\n'%m for m in M)+'}',opt=SZ)
W('004e676a','CRumbleDef::Transfer(CPersistContext& context) -- the two tables, by quake strength and by quake length',L('004e676a'),33,PC+'STLP_MAP CRUMBLEDEF_MAPS CRUMBLEDEF_VIRTUALS','fable_string.h engine/NCreatureActionEvents.h stlport/fable_map.h engine/CPersistContext.h engine/CRumbleDef.h','void CRumbleDef::Transfer(CPersistContext& context)\n{\n    context.TransferMap(QuakeIntensities);\n    context.TransferMap(QuakeDurations);\n}','Slot 18 of the class table 0x0124273C. Callees: the two TransferMap instances 0x004E678B and 0x004E6A26.',opt=SZ)
M='FirstHitSound LastHitSound OnHitRumbleLevel OnHitRumbleFalloff DeflectAllHits IsDiggable'.split(); V='SlideFootParticleEffect SwordHitParticleEffect KnockdownHitFloorParticleEffect WindBlowDustEffect BerserkedSwordHitParticleEffect'.split()
W('0046923d','CMaterialDef::Transfer(CPersistContext& context) -- every member in the order of the class',L('0046923d'),151,PC+'CMATERIALDEF_DEF_OVERRIDES','fable_string.h engine/CPersistContext.h engine/CMaterialDef.h','void CMaterialDef::Transfer(CPersistContext& context)\n{\n'+''.join('    context.Transfer(%s);\n'%m for m in M)+''.join('    context.TransferVector(%s);\n'%m for m in V)+'    context.TransferMap(BlendedSwordHitEffects);\n}','Slot 18 of the class table 0x012336DC. TransferVector<long> 0x00466A47, TransferMap<CBlendedParticleEffectSet, long> 0x004692D4.',opt=SZ)
W('0040d350','CUserProfileManager::Load() -- reads the game state from the file of the profile when there is one with a good signature',L('0040d350'),164,'CCHARSTRING CWIDESTRING CDISKFILEWIN32 CDISKFILEWIN32_ISOPEN_INLINE CUSERPROFILEMANAGER_PROFILENAME_MEMBER CUSERPROFILEMANAGER_GETPROFILEDIR CUSERPROFILEMANAGER_LOAD','fable_string.h engine/CDiskFileWin32.h engine/CUserProfileManager.h','''void CUserProfileManager::Load()
{
    CWideString path = GetProfileDir(ProfileName, false);
    if (path != L"" && CAFile::PathExists(path) && VerifySignature(path)) {
        CDiskFileWin32 file(path, FILE_ACCESS_READ, 2);
        if (file.IsOpen()) {
            LoadGameState(file);
            file.Close();
        }
    }
}''','Callees: GetProfileDir 0x004082D0, CWideString::operator!= 0x0099B150, CAFile::PathExists 0x00999230, VerifySignature 0x00409730, the constructor of\nCDiskFileWin32 0x0099AD80, LoadGameState 0x0040BCA0, CDiskFileWin32::Close 0x0099A920. The file closes itself again in its destructor, expanded here.')
W('0042dc94','CNewFrontendGameComponent::Update() -- one step of the front end, at most 0.1 seconds, with the message for a controller that is gone',L2('0042dc94') if 0 else '?Update@CNewFrontendGameComponent@@AAEXXZ',148,'DEF_CLASS_BASE CCHARSTRING CWIDESTRING CNEWFRONTENDGAMECOMPONENT_RUN CNEWFRONTENDGAMECOMPONENT_FILENAMES_FILETIMES CNEWFRONTENDGAMECOMPONENT_CTOR_DTOR CNEWFRONTENDGAMECOMPONENT_ISCONTROLLERDISCONNECTED CMANAGER_ERRORMESSAGE CMANAGER_ERRORMESSAGE_ENUMERATORS CFRONTENDMANAGER CFRONTENDMANAGER_RUN CFRONTENDMANAGER_UPDATE','fable_string.h engine/CNewFrontendGameComponent.h engine/CFrontEndManager.h engine/NUISystem_CManager.h','''double FABLE_FASTCALL GFGetTime();                          // 0x009E1BC0

void CNewFrontendGameComponent::Update()
{
    float dt = (float)(GFGetTime() - m_fLastRealUpdateTime);
    if (dt > 0.1f)
        dt = 0.1f;
    if (IsControllerDisconnected() && !m_pFrontEndManager->CanStartAttractMode()) {
        if (!NUISystem::CManager::GetInstance()->HasErrorMessage())
            ShowErrorMessage(EMT_CONTROLLER_DISCONNECT);
    } else if (NUISystem::CManager::GetInstance()->HasErrorMessage()) {
        NUISystem::CManager::GetInstance()->ClearErrorMessage();
    }
    m_pFrontEndManager->Update(dt);
    m_fLastRealUpdateTime = GFGetTime();
}''','Callees: IsControllerDisconnected 0x0042DC63, NUISystem::CFrontEndManager::CanStartAttractMode 0x00595A03 and Update 0x00599E3F,\nNUISystem::CManager::GetInstance 0x0041E5F2 and ClearErrorMessage 0x0041CE6A, ShowErrorMessage 0x0041E61B.',opt=FY)
FC='CWIDESTRING CCHARSTRING CTEXTURE CFRONTENDGAMECOMPONENT_CTOR_DTOR CFRONTENDGAMECOMPONENT_CHANGESELECTION'
W('00494380','CFrontendGameComponent::ChangeSelection(movement) -- whether the cursor moves now: at once for a new direction, then after a first and a shorter repeat delay',L('00494380'),143,FC,'fable_string.h stlport/fable_containers.h engine/CCountedPointer.h engine/CTexture.h engine/CFrontendGameComponent.h','''double FABLE_FASTCALL GFGetTime();                          // 0x009E1BC0

bool CFrontendGameComponent::ChangeSelection(NGameComponentHelpers::ECursorMovement movement)
{
    if (CurrentMovement != movement) {
        StartedRepeatingMovement = false;
        TimeLastMovementHappened = GFGetTime();
        CurrentMovement = movement;
        return true;
    }
    double delay = StartedRepeatingMovement ? 0.25 : 0.4;
    if (GFGetTime() - TimeLastMovementHappened >= delay) {
        StartedRepeatingMovement = true;
        TimeLastMovementHappened = GFGetTime();
        return true;
    }
    return false;
}''')
GA='BASE_OBJECT CCLASS DEF_CLASS_BASE CTCBASE CTHING C3DVECTOR CIVCOUNTEDPOINTER CENGINEPERSISTENTPRIMITIVEBASE CENGINEPRIMITIVEHANDLE_WASRENDERED CTCGRAPHICAPPEARANCE_MOVEMENT CTCGRAPHICAPPEARANCE_UPDATERENDEREDLASTFRAMEFLAG STLP_LIST CWORLD '
W('004bc620','NGraphicAppearance::CTCGraphicAppearance::UpdateRenderedLastFrameFlag() const -- notes for this frame whether one of the drawn primitives was seen',L('004bc620'),69,GA,'fable_string.h engine/CThing.h engine/NGraphicAppearance_CTCGraphicAppearance.h engine/NGraphicAppearance_CPrimitive.h engine/CWorld.h','''namespace NGraphicAppearance {

void CTCGraphicAppearance::UpdateRenderedLastFrameFlag() const
{
    FrameUpdatedWasRenderedFlag = CWorld::GetFrame();
    if (PrimitivesDrawn) {
        for (std::list<CPrimitive>::const_iterator it = Primitives.begin(); it != Primitives.end(); ++it) {
            if ((*it).PrimitiveHandle.WasRendered()) {
                RenderedLastFrame = true;
                return;
            }
        }
    }
    RenderedLastFrame = false;
}

}''','Callees: CWorld::GetFrame 0x0049D870, CEnginePersistentPrimitiveBase::WasRendered (slot 4).')
