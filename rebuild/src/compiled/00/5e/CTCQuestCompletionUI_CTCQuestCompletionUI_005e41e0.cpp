// CTCQuestCompletionUI::~CTCQuestCompletionUI() -- closes the screen: the overlay and the components go, the 3D scene is drawn again, the user interface is cleared, the player's GUI opens
// Leaf: ??1CTCQuestCompletionUI@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005E41E0, 587 bytes, tail jump to the base destructor 0x00686830.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CTCBase::RemoveFromGlobalTCs 0x00686DF0, CTCBase::GetWorld 0x00686A70, CWorld::GetFrame 0x0049D870, NUISystem::CManager::GetInstance 0x0041E5F2, CPlayerGui::IsOpen 0x004374F0
// and Open 0x004374B0; on the 3D engine slot 76 (Enable3DSceneRendering) and slot 56 (CutscenePreload); then the members.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CTCQUESTCOMPLETIONUI_DRAW
#define FABLE_RETAIL_CTCQUESTCOMPLETIONUI_DESCRIPTION
#define FABLE_RETAIL_CTCQUESTCOMPLETIONUI_ACTIVATEREAL
#define FABLE_RETAIL_CTCQUESTCOMPLETIONUI_GLOBALUPDATE
#define FABLE_RETAIL_CTCQUESTCOMPLETIONUI_VSLOTS
#define FABLE_RETAIL_CTCQUESTCOMPLETIONUI_LIFETIME
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_DISPLAYENGINE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CDISPLAYENGINE_GET3DENGINE
#define FABLE_RETAIL_CIENGINE
#define FABLE_RETAIL_CINITBASECLASS
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_QUESTCOMPLETIONUI
#define FABLE_RETAIL_STLP_TREE_MERASE_NOINLINE
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_ISOPEN_PASS26
#define FABLE_RETAIL_CPLAYERGUI_OPEN
#define FABLE_RETAIL_CLIST
#define FABLE_RETAIL_PASS22_SLIDER_PROCESS_EVENT
#include "engine/CTCQuestCompletionUI.h"
#include "engine/NUISystem_CManager.h"
#include "engine/NUISystem_CList.h"
#include "engine/CMainGameComponent.h"
#include "engine/CDisplayEngine.h"
#include "engine/CIEngine.h"
#include "engine/CWorld.h"
#include "engine/CPlayerGui.h"

extern template void std::_List_base<CQuestManager::CBoast, std::allocator<CQuestManager::CBoast> >::clear();   // 0x004B8C00, called out of line

CTCQuestCompletionUI::~CTCQuestCompletionUI()
{
    RemoveFromGlobalTCs();
    delete PBlack;
    PFrame = 0;
    CMainGameComponent::Get()->GetDisplayEngine().Get3DEngine().Enable3DSceneRendering(true);
    GetWorld().SetAsStarting3DRendering();
    for (unsigned long i = 0; i < Components.size(); ++i)
        delete Components[i];
    Components.clear();
    NUISystem::CManager::GetInstance()->ClearObservers();
    NUISystem::CManager::GetInstance()->ClearActionParams();
    NUISystem::CList::GetPreviousSelected().clear();
    NUISystem::CManager::GetInstance()->ClearBastardChild();
    CMainGameComponent::Get()->GetDisplayEngine().Get3DEngine().CutscenePreload(false, false);
    if (!CPlayerGui::Get().IsOpen())
        CPlayerGui::Get().Open();
}
