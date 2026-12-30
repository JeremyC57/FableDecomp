// Leaf: ?ActivateFeatCard@CQuestManager@@QAE_NPAVCThing@@@Z
// CQuestManager::ActivateFeatCard(CThing*) -- clear the objectives; if the living card thing's quest card is activatable and its feat activates, make the card active (in limbo, persisted), drop its type from the available cards, flag the quest cards for an update and refresh the player GUI
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Naming wave 18: the global stand-in g_pPlayerGui (0x013B8790) is the private static CCountedPointer<CPlayerGui>
//   CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass, read through the inline static accessor Get() (name-only: the bytes are unchanged).
// Retry 10b (getsw sweep, FIXES B-15): the feat index is read through an inline getter `GetFeatIndex()`; the plain member read gives the parked register/scheduling difference.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004B1590, length 223 bytes, `ret 4`
// (PDB ?ActivateFeatCard@CQuestManager@@QAE_NPAVCThing@@@Z).
// Callees: list<CQuestManager::CObjective>::clear 0x004B8C50 (Objectives at +0x74; the manifest's
// CGuiControlTreePane::SortTreeRecursively label is propagated), CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound
// 0x0040F020 (non-const, TC type 0x6c), CTCQuestCard::IsActivatable 0x00702810 (PDB name inferred: the card's only
// bool query that consults the hero; manifest "CViewBase_FindParticleMorph"), CQuestManager::ActivateFeat(long)
// 0x004AF300 (landed), CIntelligentPointer<CThing>::CIntelligentPointer(CThing*) 0x004A96F0,
// list<CIntelligentPointer<CThing>>::push_back 0x004BA4E0, ~CBaseIntelligentPointer 0x00A01C10, CThing::SetInLimbo
// 0x004C8CF0, CThing::SetAsGameStatePersisted 0x004C7880, list<CQuestManager::CQuestCard>::remove_if<
// CIsQuestCardWithFeatIndex> 0x004B91A0, CPlayerGui::UpdateMiniMapMarkers(bool) 0x004378C0 on (&CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get()) 0x013B8790.
// Layout (retail, 4-byte STLport lists): AvailableQuestCardTypes +0x58, ActiveQuestCards +0x5c, Objectives +0x74,
// QuestCardsNeedUpdating +0x8f (PDB +0x7c/+0x88/+0xc8/+0xeb); CThing Dead +0x91 bit 0; CTCQuestCard FeatIndex +0x14.
// Shape: the TC lookup is the checked HasTC + GetTC pair whose key copy VC7.1 homes in the dead `card` argument slot;
// the intelligent pointer is a named temporary built out of line, pushed by reference and destroyed after the call;
// the remove_if predicate is a 4-byte functor passed by value.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_PUSHBACK_DECL_PASS26
#define FABLE_RETAIL_STLP_LIST_REMOVE_IF_OUTOFLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST
#define FABLE_RETAIL_CQUESTMANAGER_BOASTMADE
#define FABLE_RETAIL_CQUESTMANAGER_POSTBOAST
#define FABLE_RETAIL_CQUESTMANAGER_FAILUREBOOKKEEP
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVATEQUESTCARDS
#define FABLE_RETAIL_CARD_ACTIVATION_PASS33
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCQUESTCARD
#define FABLE_RETAIL_CTCQUESTCARD_ACCESSORS
#define FABLE_RETAIL_CTCQUESTCARD_FEATACCESSORS
#define FABLE_RETAIL_CPLAYERGUI
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CQuestManager.h"
#include "engine/CTCQuestCard.h"
#include "engine/CPlayerGui.h"
extern template void std::_List_base<CQuestManager::CObjective, std::allocator<CQuestManager::CObjective> >::clear();   // 0x004B8C50

bool CQuestManager::ActivateFeatCard(CThing* pquest_card)
{
    Objectives.clear();
    if (pquest_card && !pquest_card->IsDead()) {
        CTCQuestCard* card;
        if (pquest_card->GetTC(TCI_QUEST_CARD, &card)) {
            if (card->IsActivatable()) {
                if (ActivateFeat(card->GetFeatIndex())) {
                    {
                        CIntelligentPointer<CThing> pointer(pquest_card);
                        ActiveQuestCards.push_back(pointer);
                    }
                    pquest_card->SetInLimbo(true);
                    pquest_card->SetAsGameStatePersisted(true);
                    AvailableQuestCardTypes.remove_if(CIsQuestCardWithFeatIndex(card->GetFeatIndex()));
                    QuestCardsNeedUpdating = true;
                    CPlayerGui::Get().UpdateMiniMapMarkers(false);
                    return true;
                }
            }
        }
    }
    return false;
}
