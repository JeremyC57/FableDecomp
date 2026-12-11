// Leaf: ?OpenInventoryPC@CTCInventoryQuests@@UAEXXZ
#define FABLE_RETAIL_STLP_RB_INCREMENT_SIZE_OWNER_PASS27
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_NUISYSTEM_CCOMPONENT_SIZE_BODY
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_NUISYSTEM_CCOMPONENT_SIZE_BODY
#define FABLE_RETAIL_STLP_FILL_N_FASTCALL
#define FABLE_RETAIL_STLP_ORIGINAL_TRUE_UNINIT_COPY_PASS22
#define FABLE_RETAIL_STLP_ORIGINAL_COPY_DISPATCH_PASS22
#define FABLE_RETAIL_STLP_COPY_TRIVIAL_EXPANDED_RANGE
#define FABLE_RETAIL_STLP_COPY_TRIVIAL_OUTOFLINE
#define FABLE_RETAIL_STLP_COMPONENT_OVERFLOW_ALLOCATE_INLINE_PASS26
#define FABLE_RETAIL_STLP_FILL_N_NUISYSTEM_CCOMPONENT_SIZE_BODY
#define FABLE_RETAIL_STLP_VECTOR
#include "rebuild_abi.h"
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_DONOR_NAMES_PASS23
#define FABLE_RETAIL_CTCHEROCENTRE_CLASS
#define FABLE_RETAIL_HERO_CENTRE_STAT_GET_INTERFACE_TYPE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_CTCINVENTORYBASE_CAPTUREBACKBUFFER
#define FABLE_RETAIL_CTCINVENTORYBASE_BUILDINGTHING
#define FABLE_RETAIL_CTCINVENTORYBASE_SELECTEDCATEGORYINDEX
#define FABLE_RETAIL_CTCINVENTORYQUESTS_MEMBERS
#define FABLE_RETAIL_CTCINVENTORYQUESTS_OPENPC
#define FABLE_RETAIL_CTCHEROCENTRE_GETQUESTCARDS
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_CMANAGER_MENUCOUNT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_DISPLAYENGINE
#define FABLE_RETAIL_CMAINGAMECOMPONENT_PLAYERMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETPLAYERMANAGER
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CDISPLAYENGINE
#define FABLE_RETAIL_CDISPLAYENGINE_GET3DENGINE
#define FABLE_RETAIL_CIENGINE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER
// The original 12,356-byte callee precedes its caller in this translation unit.
#include "core/CTCInventoryQuests_ConstructQuestListPC_0061e6d0.cpp"
#include "engine/ETCInterfaceType.h"
#include "engine/ThingAlive.h"
#include "engine/CTCHeroCentre.h"
#include "engine/CASoundManager.h"
#include "engine/CDisplayEngine.h"
#include "engine/CIEngine.h"
#include "engine/CPlayerManager.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerGui.h"
#include "engine/NHeroInformationScreens_CManager.h"
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#include "fable_assert.h"
void CTCInventoryQuests::OpenInventoryPC()
{
    CaptureBackBufferToTexture();
    CMainGameComponent::Get()->GetDisplayEngine().Get3DEngine().Enable3DSceneRendering(false);
    AccumFadeTime = 0.0f;
    NUISystem::CManager* pmanager = NUISystem::CManager::GetInstance();
    pmanager->SetPlayerThing((CThing*)CMainGameComponent::Get()->GetPlayerManager().GetMainPlayer().GetPControlledCreature());
    PreviousScreenType = NHeroInformationScreens::NULL_SCREEN_TYPE;
    if (!IsInventoryScreen()) {
        if (PSoundManager) {
            PSoundManager->SetGainFader(0x10, 0.0f, 500.0f);
            PSoundManager->SetGainFader(0x40, 0.0f, 500.0f);
            PSoundManager->SetGainFader(0x80, 0.0f, 500.0f);
        }
        NUISystem::CManager::GetInstance()->SetPlayerThing(&GetParentThing());
        NUISystem::CManager::OnOpenMenus();
        PreviousScreenType = CPlayerGui::Get().GetPHeroInfoScreensManager()->GetCurrentScreen()->GetScreenType();
        ActiveTestQuestMode = false;
    } else {
        CPlayerGui& gui = CPlayerGui::Get();
        gui.GetPHeroInfoScreensManager()->SelectScreenOfType(GetScreenType());
        ActiveTestQuestMode = true;
    }
    IsGuildValid = GetInventoryGuildValidity();
    InitialiseQuestCardList();
    if (QuestCardCount > 0) {
        long last = QuestCardCount - 1;
        if (GetSelectedCategoryIndex() > last)
            SetSelectedCategoryIndex(last);
    }
    NInventory::CTCInventoryBase::OpenInventory();
    if (IsInventoryScreen())
        return;

    NUISystem::CManager::GetInstance()->SetQuestInventory(this);
    pmanager = NUISystem::CManager::GetInstance();
    CComponent* pmouse = pmanager->CreateComponent("UI_MOUSE_POINTER", false);
    pmouse->Initialise();
    CComponent* plist_component = pmanager->CreateComponent("PC_QUESTS_SELECTION_MENU", false);
    NUISystem::CList* plist = static_cast<NUISystem::CList*>(plist_component);

    CComponent* pscroll_up = plist->FindChild("SCROLL_LIST_UP");
    if (pscroll_up)
        pscroll_up->ObserveEvent(NUISystem::UI_EVENT_MOUSE_MOVEMENT);
    pscroll_up = plist->FindChild("SCROLL_DESCRIPTION_UP");
    if (pscroll_up)
        pscroll_up->ObserveEvent(NUISystem::UI_EVENT_MOUSE_MOVEMENT);
    CComponent* pscroll_down = plist->FindChild("SCROLL_LIST_DOWN");
    if (pscroll_down)
        pscroll_down->ObserveEvent(NUISystem::UI_EVENT_MOUSE_MOVEMENT);
    pscroll_down = plist->FindChild("SCROLL_DESCRIPTION_DOWN");
    if (pscroll_down)
        pscroll_down->ObserveEvent(NUISystem::UI_EVENT_MOUSE_MOVEMENT);

    CComponent* pframe = plist->FindChild("PC_UI_MAP_FRAME");
    CComponent* pposition_child = plist->FindChild("PC_TITLE_QUEST_SELECTION");
    pframe->AddPositionChild(pposition_child);
    CComponent* pviewport = plist->FindChild("PC_DESCRIPTION_VIEWPORT");
    if (pviewport)
        pframe->AddPositionChild(pviewport);

    std::vector<CThing*> quests;
    CThing* pbuilding_thing = GetBuildingThing();
    if (IS_THING_ALIVE(pbuilding_thing)) {
        CTCHeroCentre* ptc_hero_centre = 0;
        if (!pbuilding_thing->GetTC(&ptc_hero_centre)) { FABLE_RETAIL_ASSERT(false); }
        std::vector<CIntelligentPointer<CThing> > fquests;
        ptc_hero_centre->GetQuestCards(fquests);
        for (std::vector<CIntelligentPointer<CThing> >::iterator it = fquests.begin(); it != fquests.end(); it++) {
            if (IS_THING_ALIVE(*it)) {
                CTCQuestCard* ptc_card = 0;
                if (!(*it)->GetTC(&ptc_card)) { FABLE_RETAIL_ASSERT(false); }
                quests.push_back(it->Get());
            }
        }
    }
    AvailableQuests.clear();
    DisplayQuests.clear();
    ConstructQuestListPC(0, quests, plist, QUEST_SCREEN_TYPE_AVAILABLE, 0);
    plist->Initialise();

    CComponent* pback = plist->FindChild("PC_BACK_CLICKABLE");
    if (pback) {
        NUISystem::CManager::GetInstance()->AddObserver(pback);
        pback->ObserveEvent(NUISystem::UI_EVENT_MOUSE_MOVEMENT);
    }
    CComponent* pclose = plist->FindChild("PC_CLOSE_CLICKABLE");
    if (pclose) {
        NUISystem::CManager::GetInstance()->AddObserver(pclose);
        pclose->ObserveEvent(NUISystem::UI_EVENT_MOUSE_MOVEMENT);
    }
    plist->ChangeState(5);
    Components.push_back(plist);
    Components.push_back(pmouse);
}
