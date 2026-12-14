#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_NUISYSTEM_CCOMPONENT_SIZE_BODY
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_NUISYSTEM_CCOMPONENT_SIZE_BODY
#define FABLE_RETAIL_STLP_FILL_N_FASTCALL
#define FABLE_RETAIL_STLP_ORIGINAL_TRUE_UNINIT_COPY_PASS22
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_DISPATCH_PASS22
#define FABLE_RETAIL_STLP_COPY_TRIVIAL_EXPANDED_RANGE
#define FABLE_RETAIL_STLP_COPY_TRIVIAL_OUTOFLINE
#define FABLE_RETAIL_STLP_COMPONENT_OVERFLOW_ALLOCATE_INLINE_PASS26
#define FABLE_RETAIL_STLP_FILL_N_NUISYSTEM_CCOMPONENT_SIZE_BODY
// Leaf: ?OpenInventory@CTCInventoryMap@@UAEXXZ
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_CTCINVENTORYBASE_CAPTUREBACKBUFFER
#define FABLE_RETAIL_CMANAGER
#define FABLE_RETAIL_CMANAGER_MENUCOUNT
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_DISPLAYENGINE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CDISPLAYENGINE_GET3DENGINE
#define FABLE_RETAIL_CIENGINE
#define FABLE_RETAIL_CINITBASECLASS
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCINVENTORYMAP_OPEN_PASS33
#define FABLE_RETAIL_CTCINVENTORYMAP_FINDTELEPORTS
#define FABLE_RETAIL_CTCINVENTORYMAP_PCMAPLIST
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#include "engine/ETCInterfaceType.h"
#include "engine/CTCInventoryMap.h"
#include "engine/NUISystem_CManager.h"
#include "engine/NUISystem_CComponent.h"
#include "engine/CDefPointer.h"
#include "engine/NUISystem_CUIMiscThingsDef.h"
#include "engine/CMainGameComponent.h"
#include "engine/CDisplayEngine.h"
#include "engine/CIEngine.h"
#include "engine/C3DVector.h"
#include "engine/CASoundManager.h"
#include "engine/CPlayerGui.h"
#include "engine/NHeroInformationScreens_CManager.h"
#include "engine/CTBaseSingletonNoDefaultAlloc.h"

void CTCInventoryMap::OpenInventory()
{
    PreviousScreenType = NHeroInformationScreens::NULL_SCREEN_TYPE;
    if (!IsInventoryScreen()) {
        CaptureBackBufferToTexture();
        AccumFadeTime = 0.0f;
        NUISystem::CManager::GetInstance()->SetPlayerThing(&GetParentThing());
        PreviousScreenType = CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get().GetPHeroInfoScreensManager()->GetCurrentScreen()->GetScreenType();
        SetInventorySelectionState(INVENTORY_SELECTION_STATE_CATEGORIES);
        WorldMapActive = true;
        FindTeleports();
    }
    if (!IsInventoryScreen()) {
        CPlayerGui& gui = CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get();
        gui.GetPHeroInfoScreensManager()->SelectScreenOfType(GetScreenType());
    }
    NInventory::CTCInventoryBase::OpenInventory();
    NUISystem::CManager::GetInstance()->SetMapInventory(this);
    if (IsInventoryScreen())
        return;
    if (PSoundManager) {
        PSoundManager->SetGainFader(0x10, 0, 500.0f);
        PSoundManager->SetGainFader(0x40, 0, 500.0f);
        PSoundManager->SetGainFader(0x80, 0, 500.0f);
    }
    NUISystem::CManager::OnOpenMenus();
    CMainGameComponent::Get()->GetDisplayEngine().Get3DEngine().Enable3DSceneRendering(false);
    NUISystem::CComponent* screen = ConstructPCMapList(false, 0);
    if (screen) {
        NUISystem::CComponent* pointer = NUISystem::CManager::GetInstance()->CreateComponent("UI_MOUSE_POINTER", false);
        pointer->Initialise();
        Components.push_back(pointer);
        screen->Initialise();
        screen->ChangeState(5UL);
        Components.push_back(screen);
    } else {
        AddCloseInventoryEvent();
    }
}
