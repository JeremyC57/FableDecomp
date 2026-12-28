// CTCInventoryStats::ConstructScreen(NUISystem::CComponent* topLevel) -- creates the UI_STATS_LIST screen, touches its three entries, and wires the experience entry's select / back actions (type 3: go to the top-level menu screen in state 0 / 1); returns the screen
// Leaf: ?ConstructScreen@CTCInventoryStats@@UAEPAVCComponent@NUISystem@@PAV23@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005CD074, 562 bytes, thiscall, `ret 4`; size-optimised unit with a frame pointer.
// Name: Ego_r.pdb and FableWin.pdb. All classes come from the shared headers; the two calls at +0x108 and +0x110 are CComponent::AddAction (slot 66) and
//   AddActionOnBack (slot 68).
// Callees: CManager::GetInstance 0x0041E5F2 (called once with the result dropped, then again for CreateComponent 0x0041DB1D), the constructor 0x0099EBF0
//   and destructor 0x0099EAE0 of CCharString, CComponent::FindChild (slot 3), operator new 0x00BFEA1A, the constructor of CAction 0x0042BE50,
//   CCountedPointer<CAction>(CAction*) 0x0042AA29 and ReleaseData 0x00429160, list<CActionParam*>::push_back 0x0042B646.
// The first `if` gives the action to the experience entry, not to the personality entry, as Fable.exe does.
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYSTATS
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_INSERT_OUTOFLINE
#define FABLE_RETAIL_CMANAGER
#define FABLE_RETAIL_CACTION_ORIGINAL_DTOR_DECL_PASS26
#define FABLE_RETAIL_CACTIONPARAMSTATE
#define FABLE_RETAIL_CACTIONPARAMSTATE_INLINE_DTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCInventoryStats.h"
#include "engine/NUISystem_CManager.h"
#include "engine/NUISystem_CAction.h"
#include "engine/NUISystem_CActionParamState.h"
#include "engine/CCountedPointer.h"

NUISystem::CComponent* CTCInventoryStats::ConstructScreen(NUISystem::CComponent* topLevel)
{
    NUISystem::CManager::GetInstance();
    NUISystem::CComponent* screen;
    {
        CCharString name("UI_STATS_LIST");
        screen = NUISystem::CManager::GetInstance()->CreateComponent(name, false);
    }
    screen->FindChild(CCharString("UI_MENU_ENTRY_EXPERIENCE"));
    screen->FindChild(CCharString("UI_MENU_ENTRY_PERSONALITY"));
    screen->FindChild(CCharString("UI_STATS_EXP_SCREEN"));
    CCountedPointer<NUISystem::CAction> action(new NUISystem::CAction);
    action->ActionType = NUISystem::UI_ACTION_TYPE_CHANGESTATE;
    action->UIActionParams.push_back(topLevel->FindChild(CCharString("UI_TOP_LEVEL_MENU_SCREEN")));
    action->UIActionParams.push_back(new NUISystem::CActionParamState(0));
    NUISystem::CComponent* top = topLevel->FindChild(CCharString("UI_TOP_LEVEL_MENU_SCREEN"));
    if (top) {
        CCountedPointer<NUISystem::CAction> back(new NUISystem::CAction);
        back->ActionType = NUISystem::UI_ACTION_TYPE_CHANGESTATE;
        back->UIActionParams.push_back(top);
        back->UIActionParams.push_back(new NUISystem::CActionParamState(1));
        NUISystem::CComponent* personality = screen->FindChild(CCharString("UI_MENU_ENTRY_PERSONALITY"));
        NUISystem::CComponent* experience = screen->FindChild(CCharString("UI_MENU_ENTRY_EXPERIENCE"));
        if (personality) {
            personality->AddActionOnBack(back);
            experience->AddAction(action);
        }
        if (experience) {
            experience->AddActionOnBack(back);
            experience->AddAction(action);
        }
    }
    return screen;
}
