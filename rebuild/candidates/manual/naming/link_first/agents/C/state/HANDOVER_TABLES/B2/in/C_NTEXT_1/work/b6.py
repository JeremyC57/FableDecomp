exec(open('b4.py').read().split("W('00771230'")[0])
W('00523540','CThingManager::CThingManager(..) -- the manager of all things: the parts of the world it needs, empty lists, the unique ids from 1, a draw distance of 60',L('00523540'),426,'CENTITYRUNTIMEPERSISTENCE_DTOR_DECL CCLASSFACTORY CTHINGMANAGER CTHINGMANAGER_ADDDEADLIST CTHINGMANAGER_LOADSINGLE CTHINGMANAGER_ADDTORENDERLIST CTHINGMANAGER_NPCNAMES CWORLD CWORLD_ENVIRONMENT CTHING CTHING_SETCURRENTTHINGMANAGER CCHARSTRING CWIDESTRING','fable_string.h engine/CThing.h engine/CThingManager.h engine/CWorld.h','''CThingManager::CThingManager(const CMainGameComponent& component, const CGameDefinitionManager& definition_manager, CWorld& world,
                             CPlayerManager& player_manager, CNavigatorManager& navigator_manager, unsigned long* world_seed,
                             unsigned long, unsigned long, unsigned long)
    : CClassFactory(MAX_NO_THING_TYPES),
      Component(component),
      DefinitionManager(definition_manager),
      World(world),
      WorldMap(world.GetWorldMap()),
      WorldSeed(world_seed),
      PlayerManager(player_manager),
      NavigationManager(navigator_manager),
      NonScriptedEntitesPauseMode(false),
      AllEntitesPauseMode(false),
      CurrentLocalThingUniqueID(0),
      DrawCombatCollisionDebug(false),
      DrawAttitudeDebug(false),
      GlobalThingLoadingBehaviour(1),
      LoadingEntitiesFromSaveGame(false),
      ErrorFlag(false)
{
    RenderList.Head = 0;
    RenderList.Tail = 0;
    CThing::SetCurrentThingManager(*this);
    CurrentlyLoading = false;
    UseMapSpecificUIDs = false;
    PEnvironment = &World.GetEnvironment();
    CurrentUniqueID = 1;
    MaxThingDrawDist = 60;
    UpdateAndRenderAllFlag = false;
    InitThingTypes();
    EntityRuntimePersistence.SaveFormatVersion = 2;
}''','The class table 0x01245C44 is written with it, and with the table the deleting destructor 0x0052C610, which is a row of this unit.\nCallees: CClassFactory::CClassFactory 0x00A373B0, CWorld::GetWorldMap (slot 12), malloc for the heads of the three maps, CCharString::CCharString\n0x0099E4B0, CThing::SetCurrentThingManager 0x004C74F0, InitThingTypes 0x00522A20. The last three numbers are not read.'.replace('\\n','\n'),pre='#define FABLE_RETAIL_THING_TYPE_IDS\n')
GA='BASE_OBJECT CCHARSTRING CCLASS DEF_CLASS_BASE CTCBASE CTHING C3DVECTOR CIVCOUNTEDPOINTER CENGINEPERSISTENTPRIMITIVEBASE CTCGRAPHICAPPEARANCE_MOVEMENT CTCGRAPHICAPPEARANCE_UPDATERENDEREDLASTFRAMEFLAG CTCGRAPHICAPPEARANCE_WASRENDERED STLP_LIST CWORLD CWORLD_GAMESCRIPTINTERFACE CWORLD_GETFRAMESTARTED3DRENDERING CTHINGBASEDEF NSCRIPT '
W('004bd200','NGraphicAppearance::CTCGraphicAppearance::WasRenderedLastFrame() const -- whether the thing was seen in the last frame; always yes when its definition forces it or a movie runs','?WasRenderedLastFrame@CTCGraphicAppearance@NGraphicAppearance@@QBE_NXZ',211,GA,'fable_string.h engine/CThing.h engine/CThingBaseDef.h engine/NGraphicAppearance_CTCGraphicAppearance.h engine/CWorld.h engine/CGameScriptInterface.h','''namespace NGraphicAppearance {

bool CTCGraphicAppearance::WasRenderedLastFrame() const
{
    if (!ParentThing->GetPBaseDef().IsNull() && ParentThing->GetPBaseDef()->ForceRenderedLastFrameOverride)
        return true;
    if (GetWorld().GetGameScriptInterface().IsInMovieSequence())
        return true;
    if (FrameUpdatedWasRenderedFlag < CWorld::GetFrame()) {
        long frame = GetWorld().GetFrameStarted3DRendering();
        if (frame + 1 < CWorld::GetFrame())
            UpdateRenderedLastFrameFlag();
    }
    return RenderedLastFrame;
}

}''','Callees: CTCBase::GetWorld 0x00686A70, CGameScriptInterface::IsInMovieSequence (slot 395), CWorld::GetFrame 0x0049D870,\nUpdateRenderedLastFrameFlag 0x004BC620.'.replace('\\n','\n'))
