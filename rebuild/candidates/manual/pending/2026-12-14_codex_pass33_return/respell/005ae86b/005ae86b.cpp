// Leaf: ?OpenInventoryPC@CTCInventoryTrade@@UAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCINVENTORYTRADE
#define FABLE_RETAIL_CTCINVENTORYBASE_CAPTUREBACKBUFFER
#define FABLE_RETAIL_CTCINVENTORYTRADE_OPENINVENTORYPC
#define FABLE_RETAIL_CTCINVENTORYTRADE_ACTUALINVENTORYPC
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_DISPLAYENGINE
#define FABLE_RETAIL_CDISPLAYENGINE
#define FABLE_RETAIL_CDISPLAYENGINE_GET3DENGINE
#define FABLE_RETAIL_CIENGINE
#define FABLE_RETAIL_SCOPED_PTR
#include "engine/CTCInventoryTrade.h"
#include "engine/CASoundManager.h"
#include "engine/CMainGameComponent.h"
#include "engine/CDisplayEngine.h"
#include "engine/CIEngine.h"
#include "engine/NUISystem_CManager.h"
#include "engine/NUISystem_CComponent.h"

#pragma optimize("y", off)
#pragma optimize("s", on)
void CTCInventoryTrade::OpenInventoryPC()
{
    CaptureBackBufferToTexture();
    CMainGameComponent::Get()->GetDisplayEngine().Get3DEngine().Enable3DSceneRendering(false);
    AccumFadeTime = 0.0f;
    if (PSoundManager) {
        PSoundManager->SetGainFader(0x10, 0.0f, 500.0f);
        PSoundManager->SetGainFader(0x40, 0.0f, 500.0f);
        PSoundManager->SetGainFader(0x80, 0.0f, 500.0f);
    }
    NUISystem::CManager* manager = NUISystem::CManager::GetInstance();
    manager->SetInventoryTrade(this);
    manager->SetPlayerThing(&GetParentThing());
    ConstructActualInventoryPC();
    {
        CCharString name("UI_MOUSE_POINTER");
        PMouse_Pointer = manager->CreateComponent(name, false);
    }
    PMouse_Pointer->Initialise();
    Components.push_back(PMouse_Pointer);
    NInventory::CTCInventoryBase::OpenInventory();
    InventoryTradeOpen = true;
}
