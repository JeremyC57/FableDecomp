// CAIStateGroup_MinionReactToPlayerInteraction::GetGossipPhrase(unsigned long& phrase) -- pick a gossip line for the creature: collect every active gossip category that is for the player, allowed for the creature's village and faction and has at least one phrase the creature's dialogue voice can say (plain or "_1_5"), then choose a random category and a random phrase of it, returning its text-bank index
// Grade: DIFFER(1945v1945) -- register / schedule ties only: by-value CCharString arg copies (edx v eax at 0x0092F580 / 0x0092F755), begin load placement at both std::find calls (0x0092F5EE / 0x0092F67B), GetCreature chain registers at 0x0092F6B8, xor edx v eax 0x0092F725
// Next idea: the residue is eax/edx ties at four independent sites -- look for one upstream IL-order difference (e.g. an explicit CCharString temp v an implicit conversion, which flipped load order and registers in 0x00524290), not local spellings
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
#define FABLE_RETAIL_CTCENEMY_FACTION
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

bool CAIStateGroup_MinionReactToPlayerInteraction::GetGossipPhrase(unsigned long& phrase)
{
    CThingAICreature& creature = GetCreature();
    CCharString village_name("");
    CTCVillageMember* member;
    if (creature.GetTC(TCI_VILLAGE_MEMBER, &member) && member->GetPVillage())
        village_name = member->GetPVillage()->GetParentThing().PeekBaseDef().GetInstantiationName();
    CCharString faction_name("");
    CTCEnemy* enemy;
    if (creature.GetTC(TCI_ENEMY, &enemy) && enemy->GetPFaction())
        faction_name = enemy->GetPFaction()->GetName();
    std::vector<CCharString> categories;
    if (false) {} else for (std::map<CCharString, std::vector<CCharString> >::const_iterator it = CTCAIScratchpad::Gossip.begin(); it != CTCAIScratchpad::Gossip.end(); ++it) {
        CCharString category = it->first;
        bool* active = CTCAIScratchpad::GetActiveGossipCategories(category);
        if (!active || !*active)
            continue;
        bool* for_player = CTCAIScratchpad::GetIsGossipForPlayer(category);
        if (for_player && !*for_player)
            continue;
        const std::vector<CCharString>* villages = CTCAIScratchpad::GetGossipVillages(category);
        if (villages && (village_name == CCharString("") || std::find(villages->begin(), villages->end(), village_name) == villages->end()))
            continue;
        const std::vector<CCharString>* factions = CTCAIScratchpad::GetGossipFactions(category);
        if (factions && (faction_name == CCharString("") || std::find(factions->begin(), factions->end(), faction_name) == factions->end()))
            continue;
        const CTCTalk* talk;
        if (!GetCreature().PeekTC(&talk) || talk->GetDialogueVoice() == "")
            return false;
        const std::vector<CCharString>* phrases = CTCAIScratchpad::GetGossip(category);
        if (phrases && phrases->size()) {
            const NGameText::CDataBank& bank = CMainGameComponent::Get()->GetTextBank();
            bool add_category = false;
            if (false) {} else for (std::vector<CCharString>::const_iterator name = phrases->begin(); name != phrases->end(); ++name) {
                unsigned long index = bank.FindIndexBySymbolCRC(name->GetCRC());
                if (index) {
                    bool found = false;
                    bank.GetTextEntryFromGroup(index, talk->GetDialogueVoice(), found, 0, false);
                    if (!found)
                        bank.GetTextEntryFromGroup(index, talk->GetDialogueVoice() + "_1_5", found, 0, false);
                    if (found) {
                        add_category = true;
                        break;
                    }
                }
            }
            if (add_category)
                categories.push_back(category);
        }
    }
    if (categories.size() == 0)
        return false;
    CCharString chosen = categories[GFRandom(categories.size(), GetPWorldSeed())];
    const std::vector<CCharString>* phrases = CTCAIScratchpad::GetGossip(chosen);
    FABLE_RETAIL_ASSERT(phrases);
    if (phrases) {
        FABLE_RETAIL_ASSERT(phrases->size());
        const NGameText::CDataBank& bank = CMainGameComponent::Get()->GetTextBank();
        phrase = bank.FindIndexBySymbolCRC((*phrases)[GFRandom(phrases->size(), GetPWorldSeed())].GetCRC());
        return phrase > 0;
    }
    return false;
}
