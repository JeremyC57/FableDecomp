#define FABLE_RETAIL_GUARD_FRAMEUPDATE_PASS29
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_STLP_RB_INCREMENT_SIZE_OWNER_PASS27
// Leaf: ?TakeQuest@CTCInventoryQuests@@QAEXJ@Z
#define FABLE_RETAIL_CTCINVENTORYQUESTS_TAKEQUEST_PASS32
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CBASEOBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_ANGLE_BODIES
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVATEQUESTCARDS
#define FABLE_RETAIL_CTCQUESTCARD
#define FABLE_RETAIL_CTCQUESTCARD_ACCESSORS
#define FABLE_RETAIL_CTCQUESTCARD_STATGETINTERFACETYPE
#define FABLE_RETAIL_CTCQUESTCARD_FEATACCESSORS
#define FABLE_RETAIL_CTCHEROCENTRE_CLASS
#define FABLE_RETAIL_HERO_CENTRE_STAT_GET_INTERFACE_TYPE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYBASE_BUILDINGTHING
#define FABLE_RETAIL_CTCINVENTORYBASE_VTABLE
#define FABLE_RETAIL_CTCINVENTORYQUESTS_MEMBERS
#define FABLE_RETAIL_CTCINVENTORYQUESTS_OPENINVENTORY
#define FABLE_RETAIL_CTCINVENTORYQUESTS_QUESTLIST
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CAIGAMECAMERABASE
#define FABLE_RETAIL_CGAMECAMERAMANAGER_RESETCAMERA
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_STLP_SET_EMPTY
#define FABLE_RETAIL_STLP_MAP_EMPTY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_FIRSTTHING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY
#define FABLE_RETAIL_CTHING_GETTC_DONOR_NAMES_PASS23
#define FABLE_RETAIL_CCOMPONENT
#define FABLE_RETAIL_NUISYSTEM_CCOMPONENT_ORIGINAL_COMPLETE_CLASS_PASS22
#define FABLE_RETAIL_CMENUENTRY_VSLOTS
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "fable_string.h"
#include "fable_assert.h"
#include "engine/C3DVector.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/ThingAlive.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_HasScriptName.h"
#include "engine/CQuestCardDef.h"
#include "engine/CTCQuestCard.h"
#include "engine/CTCHeroCentre.h"
#include "engine/CQuestManager.h"
#include "engine/CWorld.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CAIGameCameraBase.h"
#include "engine/CGameCameraManager.h"
#include "engine/CTCInventoryQuests.h"
#include "engine/NUISystem_CMenuEntry.h"

#ifndef FABLE_TEST_DECLARATIONS_00621F70
#define FABLE_RETAIL_POINTER_ACCESS_PASS33
#include "engine/CBaseIntelligentPointerAccess.h"
void CTCInventoryQuests::TakeQuest(long quest_def_index)
{
    CThing* pbuilding_thing = GetBuildingThing();
    if (!IS_THING_ALIVE(pbuilding_thing)) { FABLE_RETAIL_ASSERT(false); }
    CTCHeroCentre* ptc_hero_centre = 0;
    if (!pbuilding_thing->GetTC(&ptc_hero_centre)) { FABLE_RETAIL_ASSERT(false); }
    std::vector<CIntelligentPointer<CThing> > quest_cards;
    ptc_hero_centre->GetQuestCards(quest_cards);
    CThing* pquest = 0;
    for (long c1 = 0; c1 < quest_cards.size(); ++c1) {
        if (IS_THING_ALIVE(quest_cards[c1]) && quest_cards[c1]->GetDefGlobalIndex() == quest_def_index) {
            pquest = quest_cards[c1].Get();
            break;
        }
    }
    if (IS_THING_ALIVE(pquest)) {
        const CTCQuestCard* ptc_quest_card = 0;
        if (!pquest->PeekTC(&ptc_quest_card)) {
            FABLE_RETAIL_ASSERT(false);
        } else {
            if (ptc_quest_card->GetFeatIndex() > -1) {
                if (!CQuestManager::Get().ActivateFeatCard(pquest))
                    return;
            } else if (!CQuestManager::Get().ActivateQuestCard(pquest, false)) {
                return;
            }
            CThing* pbuilding = GetBuildingThing();
            if (pbuilding) {
                CTCHeroCentre* pTCHeroCentre = 0;
                if (!pbuilding->GetTC(&pTCHeroCentre)) { FABLE_RETAIL_ASSERT(false); }
                pTCHeroCentre->RemoveQuestCard(pquest);
            }

            CThing* pguild_door = 0;
            if (GetWorld().PeekThingSearchTools().GetPFirstThing(CThingFilter_HasScriptName("GuildDoors"), &pguild_door)) {
                FABLE_RETAIL_ASSERT(IS_THING_ALIVE(pguild_door));
                C3DVector vector_from_parent_to_door = pguild_door->GetPos() - GetParentThing().GetPos();
                FABLE_RETAIL_ASSERT(vector_from_parent_to_door.IsNonZero());
                GetParentThing().GetPhysicsTC()->SetFacingAngleXY(vector_from_parent_to_door.GetAngleXY());
                CGameCameraManager* pcamera_manager = 0;
                if (!GetWorld().GetGameCamera()->GetCameraManager(&pcamera_manager)) { FABLE_RETAIL_ASSERT(false); }
                pcamera_manager->ResetCamera();
            }

            typedef std::map<CThing*, NUISystem::CComponent*> QuestMap;
            QuestMap::iterator found = AvailableQuests.find(pquest);
            if (found != AvailableQuests.end())
                AvailableQuests.erase(found);
            for (QuestMap::iterator it = AvailableQuests.begin(); it != AvailableQuests.end(); ++it) {
                CTCQuestCard* ptc_card = 0;
                if (!it->first->GetTC(&ptc_card)) { FABLE_RETAIL_ASSERT(false); }
                if (!IsQuestCardAvailable(*ptc_card)) {
                    NUISystem::CMenuEntry* pmenu_entry = GFDebugPDynamicCast(it->second, (NUISystem::CMenuEntry*)0);
                    unsigned long sz = pmenu_entry->GetChildren().size();
                    if (sz && pmenu_entry->GetChildren()[sz-1]->GetType()==NUISystem::UI_TYPE_LIST) {
                        pmenu_entry->RemoveChild(sz-1);
                        pmenu_entry->MakeUnavailable();
                    }
                }
            }
            if (AvailableQuests.empty())
                AddCloseInventoryEvent();
            InitialiseQuestCardList();
            return;
        }
    }
}

#endif
