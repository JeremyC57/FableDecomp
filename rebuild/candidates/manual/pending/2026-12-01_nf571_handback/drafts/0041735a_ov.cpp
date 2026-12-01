// Leaf: ?InitWorld@CMainGameComponent@@IAEXXZ
// NF571 header-lane probe (overlay F571-4: CWorldInit inline ctor): CMainGameComponent.h INIT_PASS30 / CTOR / EVENTPACKAGES, CWorld.h PASS23.
#define FABLE_RETAIL_CMAINGAMECOMPONENT_INIT_PASS30
#define FABLE_RETAIL_CMAINGAMECOMPONENT_CTOR
#define FABLE_RETAIL_CMAINGAMECOMPONENT_EVENTPACKAGES
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_CTOR_PASS23
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CWORLDINIT_INLINE_CTOR
#define FABLE_RETAIL_CMAINGAMECOMPONENT_EVENTPACKAGE_INIT_DECLS
#include "fable_string.h"
#include "engine/CMainGameComponent.h"
#include "engine/CWorldInit.h"
#include "engine/CWorld.h"
#include "engine/CGameDefinitionManager.h"
namespace NProgressDisplay { void __fastcall DisplayProgress(CCharString const &, float, bool, bool); }
extern CWideString GEventPackageFileName;   // 0x013B8660
extern unsigned char g_flag1, g_flag2;
void CMainGameComponent::InitWorld()
{
    CWorldInit init;
    init.Component = this;
    init.PlayerManager = PPlayerManager.get();
    init.DefinitionManager = &CGameDefinitionManager::Get();
    PWorld.reset(new CWorld(init));
    if (g_flag1) InitEventPackageLoading(GEventPackageFileName);
    if (g_flag2) InitEventPackageSaving(GEventPackageFileName);
    NProgressDisplay::DisplayProgress(CCharString("Init World Init"), -1.0f, false, false);
    PWorld->Init();
}
