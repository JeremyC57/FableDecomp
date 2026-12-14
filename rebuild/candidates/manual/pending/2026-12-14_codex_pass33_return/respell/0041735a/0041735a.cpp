// Leaf: ?InitWorld@CMainGameComponent@@IAEXXZ
// Flags: /O2 /Oy /W3 /Os
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_INIT_PASS30
#define FABLE_RETAIL_CMAINGAMECOMPONENT_CTOR
#define FABLE_RETAIL_CMAINGAMECOMPONENT_SMART_POINTER_ACCESSORS
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_CWORLD_CTOR_PASS23
#define FABLE_RETAIL_INIT_WORLD_PASS33
#include "engine/CMainGameComponent.h"
#include "engine/CWorld.h"
#include "engine/CWorldInit.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/NProgressDisplay.h"

extern CWideString GEventPackageFileName;
extern unsigned char g_flag1, g_flag2;

inline CWorldInit::CWorldInit()
    : Component(0), ScavengeWorld(0), PlayerManager(0), DefinitionManager(0), DisplayEngine(0)
{
}

void CMainGameComponent::InitWorld()
{
    CWorldInit init;
    init.Component = this;
    init.PlayerManager = PPlayerManager.get();
    init.DefinitionManager = &CGameDefinitionManager::Get();
    PWorld.reset(new CWorld(init));
    if (g_flag1)
        InitEventPackageLoading(GEventPackageFileName);
    if (g_flag2)
        InitEventPackageSaving(GEventPackageFileName);
    NProgressDisplay::DisplayProgress("Init World Init", -1.0f, false, false);
    PWorld->Init();
}
