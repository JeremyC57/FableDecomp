#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CBASICSTRING_COMPARE_BODY
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CTCENEMY_QUERIES
// CAIStateGroup_MinionReactToPlayerInteraction::GetGossipPhrase(unsigned long& gossip_group_index) -- pick a gossip line for the creature: collect every active gossip category that is for the player, allowed for the creature's village and faction and has at least one phrase the creature's dialogue voice can say (plain or "_1_5"), then choose a random category and a random phrase of it, returning its text-bank index
// Leaf: ?GetGossipPhrase@CAIStateGroup_MinionReactToPlayerInteraction@@QAE_NAAK@Z
// Inline-budget: retail expands both CCharString compares inline (0x0092F5B6 == CCharString(""), 0x0092F70D GetDialogueVoice() == ""); per-TU opt-ins FABLE_RETAIL_CCHARSTRING_FORCEINLINE_EQ / _TEXT_EQ (shared header fable_string.h) reproduce that.
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_SPEECH
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUP_MINIONREACTTOPLAYERINTERACTION_VIRTUAL_MODEL
#define FABLE_RETAIL_MINION_GETGOSSIPPHRASE
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_TEXTBANK
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_CTCTALK
#define FABLE_RETAIL_CTCTALK_GETDIALOGUEVOICE
#define FABLE_RETAIL_CTCTALK_VOICED_GROUP_PASS24
#define FABLE_RETAIL_CBANKFILE_FINDINDEXBYSYMBOLCRC
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE

#define FABLE_RETAIL_CTCAISCRATCHPAD_GOSSIP_MAPS
#define FABLE_RETAIL_CTCAISCRATCHPAD_GOSSIP_BOOL_MAPS
#define FABLE_RETAIL_CTCAISCRATCHPAD_GOSSIP_GETTERS
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_EQ
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_TEXT_EQ
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY
#include "fable_string.h"
#include "fable_assert.h"
#include "engine/CCRC.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroup_MinionReactToPlayerInteraction.h"
#include "engine/CAIBrain.h"
#include "engine/CMainGameComponent.h"
#include "engine/NGameText_CDataBank.h"
#include "engine/CTCVillage.h"
#include "engine/CTCVillageMember.h"
#include "engine/CTCTalk.h"
#include "engine/CTCEnemy.h"
#include "engine/CFaction.h"
#include "engine/CTCAIScratchpad.h"
#include "engine/CThingBaseDef.h"
#include "engine/CDefString.h"
#include "engine/GFRandom.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "stlport/fable_algorithm.h"

// Inferred: FableWin 018F25B0 calls CBasicString<char>::operator<.
// The separate 0309C8A0 FastCompare uses FastLessThan, as does 009E6530.
// Inline-budget: keep the 0042AAB3 size body and expand only the three pointer tests.
#pragma optimize("s",on)
namespace std {
template<> inline bool less<CCharString>::operator()(const CCharString& x,const CCharString& y) const
{
    struct Access : CCharString { using CCharString::PStringData; };
    CCharStringData* CCharString::* data=static_cast<CCharStringData* CCharString::*>(&Access::PStringData);
    CCharStringData* right=y.*data;
    CCharStringData* left=x.*data;
    if(right==left) return false;
    if(!left) return true;
    if(!right) return false;
    return left->Data<right->Data;
}
}
#pragma optimize("",on)

bool CAIStateGroup_MinionReactToPlayerInteraction::GetGossipPhrase(unsigned long& gossip_group_index)
{
    CThingAICreature& creature = GetCreature();
    CCharString village("");
    if (creature.HasTC(TCI_VILLAGE_MEMBER)) {
        CTCVillageMember* tc_village_member;
        if (!creature.GetTC(&tc_village_member)) FABLE_RETAIL_ASSERT(false);
        if (tc_village_member->GetPVillage())
            village = tc_village_member->GetPVillage()->GetParentThing().PeekBaseDef().GetInstantiationName();
    }
    CCharString faction("");
    if (creature.HasTC(TCI_ENEMY)) {
        CTCEnemy* tc_enemy;
        creature.GetTC(&tc_enemy);
        if (tc_enemy->GetPFaction())
            faction = tc_enemy->GetPFaction()->GetName();
    }
    CTCAIScratchpad* tc_ai_scratchpad;
    if (!GetCreature().GetTC(&tc_ai_scratchpad)) FABLE_RETAIL_ASSERT(false);
    long num_active = 0;
    const std::map<CCharString, std::vector<CCharString> >& gossip_map = CTCAIScratchpad::GetGossip();
    std::vector<CCharString> useable_gossip;
    // Inline-budget: VC6 for-scope expansion on both iterators. Bare loops yield 2009 vs 1945.
    if (false) {} else for (std::map<CCharString, std::vector<CCharString> >::const_iterator gossip_it = gossip_map.begin(); gossip_it != gossip_map.end(); ++gossip_it) {
        CCharString category = (*gossip_it).first;
        bool* is_active = CTCAIScratchpad::GetActiveGossipCategories(category);
        if (!(is_active && *is_active))
            continue;
        bool* is_for_player = CTCAIScratchpad::GetIsGossipForPlayer(category);
        if (is_for_player && !*is_for_player)
            continue;
        const std::vector<CCharString>* gossip_village = CTCAIScratchpad::GetGossipVillages(category);
        if (gossip_village && (village == CCharString("") || std::find(gossip_village->begin(), gossip_village->end(), village) == gossip_village->end()))
            continue;
        const std::vector<CCharString>* gossip_faction = CTCAIScratchpad::GetGossipFactions(category);
        if (gossip_faction && (faction == CCharString("") || std::find(gossip_faction->begin(), gossip_faction->end(), faction) == gossip_faction->end()))
            continue;
        const CTCTalk* ptc_talk;
        if (!GetCreature().PeekTC(&ptc_talk) || ptc_talk->GetDialogueVoice() == "")
            return false;
        const std::vector<CCharString>* pcategory = CTCAIScratchpad::GetGossip(category);
        if (pcategory && pcategory->size()) {
            const NGameText::CDataBank& text_bank = CMainGameComponent::Get()->GetTextBank();
            bool usable_category = false;
            if (false) {} else for (std::vector<CCharString>::const_iterator it = pcategory->begin(); it != pcategory->end(); ++it) {
                unsigned long index = text_bank.FindIndexBySymbolCRC(it->GetCRC());
                if (index) {
                    bool entry_exists = false;
                    text_bank.GetTextEntryFromGroup(index, ptc_talk->GetDialogueVoice(), entry_exists, 0, false);
                    if (!entry_exists)
                        text_bank.GetTextEntryFromGroup(index, ptc_talk->GetDialogueVoice() + "_1_5", entry_exists, 0, false);
                    if (entry_exists) {
                        usable_category = true;
                        break;
                    }
                }
            }
            if (usable_category)
                useable_gossip.push_back(category);
        }
    }
    if (useable_gossip.size() == 0)
        return false;
    CCharString chosen_category = useable_gossip[GFRandom(useable_gossip.size(), GetPWorldSeed())];
    const std::vector<CCharString>* pcategory = CTCAIScratchpad::GetGossip(chosen_category);
    FABLE_RETAIL_ASSERT(pcategory!=NULL);
    if (pcategory) {
        FABLE_RETAIL_ASSERT(pcategory->size()!=0);
        const NGameText::CDataBank& text_bank = CMainGameComponent::Get()->GetTextBank();
        gossip_group_index = text_bank.FindIndexBySymbolCRC((*pcategory)[GFRandom(pcategory->size(), GetPWorldSeed())].GetCRC());
        return gossip_group_index > 0;
    }
    return false;
}
