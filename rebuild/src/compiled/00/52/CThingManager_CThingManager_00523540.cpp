// CThingManager::CThingManager(..) -- the manager of all things: the parts of the world it needs, empty lists, the unique ids from 1, a draw distance of 60
// Leaf: ??0CThingManager@@QAE@ABVCMainGameComponent@@ABVCGameDefinitionManager@@AAVCWorld@@AAVCPlayerManager@@AAVCNavigatorManager@@PAKKKK@Z
// Name: all three PDBs. Retail: Fable.exe (TLC, VC7.1) @ 0x00523540, 426 bytes.
// The class table 0x01245C44 is written with it, and with the table the deleting destructor 0x0052C610, which is a row of this unit.
// Callees: CClassFactory::CClassFactory 0x00A373B0, CWorld::GetWorldMap (slot 12), malloc for the heads of the three maps, CCharString::CCharString
// 0x0099E4B0, CThing::SetCurrentThingManager 0x004C74F0, InitThingTypes 0x00522A20. The last three numbers are not read.
#define FABLE_RETAIL_CENTITYRUNTIMEPERSISTENCE_DTOR_DECL
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTHINGMANAGER
#define FABLE_RETAIL_CTHINGMANAGER_ADDDEADLIST
#define FABLE_RETAIL_CTHINGMANAGER_LOADSINGLE
#define FABLE_RETAIL_CTHINGMANAGER_ADDTORENDERLIST
#define FABLE_RETAIL_CTHINGMANAGER_NPCNAMES
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_ENVIRONMENT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_SETCURRENTTHINGMANAGER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_THING_TYPE_IDS
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingManager.h"
#include "engine/CWorld.h"

CThingManager::CThingManager(const CMainGameComponent& component, const CGameDefinitionManager& definition_manager, CWorld& world,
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
}
