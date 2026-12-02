// Leaf: ??0CGamePlayerInterface@@QAE@ABVCMainGameComponent@@ABVCPlayerManager@@@Z
// Flags:
#define FABLE_RETAIL_CGAMEPLAYERINTERFACE_CTOR
#define FABLE_RETAIL_EXPRESSION_FRAME
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_CAFILE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CDISKFILEWIN32_DEFAULTCTOR
#define FABLE_RETAIL_CGAMEEVENT_DEFAULT_CONSTRUCTOR_PASS26
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER_GLOBAL
class CEnginePrimitivePrepareInfo;
#include "engine/CGamePlayerInterface.h"
#include "engine/CMainGameComponent.h"
#include "engine/CGlobalDef.h"
#include "engine/CGameDefinitionManager.h"

extern bool GOnlyBuildStaticMaps;

CGamePlayerInterface::CGamePlayerInterface(const CMainGameComponent& component,
                                           const CPlayerManager& player_manager)
    : Component(component), PlayerManager(player_manager)
{
    CurrentQueuedProcessedInputNo = 0;
    PacketSave = false;
    PacketLoad = false;
    InputEventIsLoaded = false;
    CurrentProcessedInput.Clear();
    Suspended = false;
    HasCalledInputUpdateThisFrame = false;
    ControlsDefIndex = 0;
    CurrentEventInProcessedInput = 0;
    if (!GOnlyBuildStaticMaps)
        SetControlScheme(Component.PeekDefinitionManager().PeekGlobalDef().ControlSchemePC);
}
