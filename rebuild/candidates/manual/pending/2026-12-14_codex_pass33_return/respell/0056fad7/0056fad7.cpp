#define FABLE_RETAIL_TRADE_COMPONENT_QUERY_PASS33
#define FABLE_RETAIL_CTHING_HASTC_SPEED_OWNER_PASS27
// Leaf: ?OpenInventory@CTCInventoryExperience@@UAEXXZ
class CThing;
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_CVECTORMAP_COMPONENT_LOWERBOUND_OWNER_PASS26
#include "engine/CVectorMap.h"
#ifdef _MSC_VER
#pragma optimize("y", off)
#pragma optimize("s", on)
#endif
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_EHEROTRAINABLESTATTYPE
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE_VIRTUALS
#define FABLE_RETAIL_STLP_MAP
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
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCINVENTORYBASE_CAPTUREBACKBUFFER
#define FABLE_RETAIL_EXPERIENCE_OPEN_PASS33
#define FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE
#include "engine/ETCInterfaceType.h"
#include "engine/CTCInventoryExperience.h"
#include "engine/NUISystem_CManager.h"
#include "engine/CDefPointer.h"
#include "engine/NUISystem_CUIMiscThingsDef.h"
#include "engine/CMainGameComponent.h"
#include "engine/CDisplayEngine.h"
#include "engine/CIEngine.h"
#include "engine/C3DVector.h"
#include "engine/CASoundManager.h"
#include "engine/CThing.h"
#include "engine/CTCHeroExperience.h"

void CTCInventoryExperience::OpenInventory()
{
    NUISystem::CManager::OnOpenMenus();
    NUISystem::CManager::GetInstance()->SetPlayerThing(&GetParentThing());
    CaptureBackBufferToTexture();
    AccumFadeTime = 0;
    CMainGameComponent::Get()->GetDisplayEngine().Get3DEngine().Enable3DSceneRendering(false);
    CTCHeroExperience* hero;
    GetParentThing().GetTC(&hero);
    if (PSoundManager) {
        PSoundManager->SetGainFader(0x10,0,500.0f);
        PSoundManager->SetGainFader(0x80,0,500.0f);
        TutorialSoundHandles.clear();
    }
    OrigGeneral = hero->GetExperiencePointsAvailableToSpend();
    OrigStrength = hero->GetStatExperience(HERO_STAT_STRENGTH);
    OrigSkill = hero->GetStatExperience(HERO_STAT_SKILL);
    OrigWill = hero->GetStatExperience(HERO_STAT_WILL);
    OpenInventoryInternalPC(true);
}
