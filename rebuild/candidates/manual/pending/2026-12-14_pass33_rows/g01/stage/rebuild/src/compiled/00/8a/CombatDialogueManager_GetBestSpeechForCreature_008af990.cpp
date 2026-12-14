#define FABLE_RETAIL_STLP_LIST_SIZE_DISTANCE
#define FABLE_RETAIL_STLP_LIST_PUSHBACK_NOINLINE
#define FABLE_RETAIL_STLP_RB_INCREMENT_SIZE_OWNER_PASS27
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
// Leaf: ?GetBestSpeechForCreature@CombatDialogueManager@@QBEKABVCThingCreatureBase@@0ABVCCombatManager@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_LEADER_INITIALISE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_PEEKTC_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTH_PERCENTAGE
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_WORLDFRAME
#define FABLE_RETAIL_CMAINGAMECOMPONENT_WORLD
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETWORLD
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_MESSAGEEVENTMANAGER
#define FABLE_RETAIL_COMBAT_DIALOGUE_EVENTS_PASS32
#define FABLE_RETAIL_CTCENTITYEVENTS
#define FABLE_RETAIL_CTCENTITYEVENTS_GETEVENT_BODY
#define FABLE_RETAIL_STLP_LIST_REVERSE
#define FABLE_RETAIL_STLP_LIST

#define FABLE_RETAIL_NENTITYEVENTS_BASE_ORIGINAL_PASS26
#define FABLE_RETAIL_NCREATUREMODE_QUERIES
#define FABLE_RETAIL_CMESSAGEEVENT
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_ISOFTYPE_CTOR
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_FINDALL
#define FABLE_RETAIL_CTCWIFE_MARRY
#define FABLE_RETAIL_COPINIONREACTIONMANAGER
#include "engine/CThingCreatureBase.h"
#include "engine/CCombatManager.h"
#include "engine/CCombatDialogueDef.h"
#include "engine/CMainGameComponent.h"
#include "engine/CWorld.h"
#include "engine/GFRandom.h"
#include "engine/NCreatureMode.h"
#include "engine/EOpinionAttitudeType.h"
#include "engine/COpinionReactionManager.h"
#include "engine/NEntityEvents_CEventHitThing.h"
#include "engine/NEntityEvents_CEventExpressionPerformedTo.h"
#include "engine/NEntityEvents_CEventFilter_None.h"
#include "engine/CTCEntityEvents.h"
#include "engine/CMessageEventManager.h"
#include "engine/CMessageEventFilters.h"

// STLport's shared message-list copies come from the subtitle size-optimised unit.
// Visible bodies also let this speed-optimised caller reuse its event-output slot for the list.
#pragma optimize("s", on)
namespace std {
typedef const CMessageEvent* EventPtr;

template<> inline size_t list<EventPtr>::size() const
{
    return distance(begin(), end());
}
// Inline-budget: the empty list destructor expands to a call to the shared base destructor. The base calls the registered clear.
template<> inline
#ifdef _MSC_VER
__declspec(noinline)
#endif
void _List_base<EventPtr, allocator<EventPtr> >::clear()
{
    _List_node<EventPtr>* cur = (_List_node<EventPtr>*)_M_node._M_data->_M_next;
    while (cur != _M_node._M_data) {
        _List_node<EventPtr>* tmp = cur;
        cur = (_List_node<EventPtr>*)cur->_M_next;
        tmp->_M_data.~EventPtr();
        _M_node.deallocate(tmp, 1);
    }
    _M_node._M_data->_M_next = _M_node._M_data;
    _M_node._M_data->_M_prev = _M_node._M_data;
}
template<> inline _List_base<EventPtr, allocator<EventPtr> >::_List_base(const allocator<EventPtr>&)
    : _M_node(allocator<_List_node<EventPtr> >(), (_List_node<EventPtr>*)0)
{
    _List_node<EventPtr>* node = _M_node.allocate(1);
    node->_M_next = node;
    node->_M_prev = node;
    _M_node._M_data = node;
}
template<> inline
#ifdef _MSC_VER
__declspec(noinline)
#endif
 _List_base<EventPtr, allocator<EventPtr> >::~_List_base()
{
    clear();
    _M_node.deallocate(_M_node._M_data, 1);
}
template<> inline _List_node<EventPtr>* list<EventPtr>::_M_create_node(const EventPtr& value)
{
    _List_node<EventPtr>* node = this->_M_node.allocate(1);
    new ((void*)&node->_M_data) EventPtr(value);
    return node;
}
template<> inline list<EventPtr>::iterator list<EventPtr>::insert(iterator position, const EventPtr& value)
{
    _List_node<EventPtr>* node = _M_create_node(value);
    _List_node_base* next = position._M_node;
    _List_node_base* previous = next->_M_prev;
    node->_M_next = next;
    node->_M_prev = previous;
    previous->_M_next = node;
    next->_M_prev = node;
    return iterator(node);
}
template<> inline void list<EventPtr>::push_back(const EventPtr& value)
{
    insert(end(), value);
}
}

#pragma optimize("y", off)
template<> inline const long CMessageEventManager::FindAllMessages<CMessageEventFilter_IsOfType>(
    const CMessageEventFilter_IsOfType& filter, std::list<const CMessageEvent*>& found) const
{
    for (std::list<CMessageEvent>::const_iterator it = Messages.begin(); it != Messages.end(); ++it) {
        const CMessageEvent& event = *it;
        if (filter(event))
            found.push_back(&event);
    }
    return found.size();
}
#pragma optimize("", on)

inline bool CombatDialogueManager::IsSpeechGroupAllowed(unsigned long group) const
{
    const long frame = CMainGameComponent::Get()->GetCurrentWorldFrame();
    std::map<unsigned long, TSpeechGroupInfo>::const_iterator it = SpeechGroupInfoMap.find(group);
    bool allowed = frame >= it->second.NextAllowedFrame;
    return allowed;
}

unsigned long CombatDialogueManager::GetBestSpeechForCreature(const CThingCreatureBase& creature, const CThingCreatureBase& enemy, const CCombatManager& combat_manager) const
{
    using namespace NEntityEvents;
    if (!IsSpeechAllowed(creature))
        return 0;
    const CTCEntityEvents* ptc_entity_events = 0;
    creature.PeekTC(&ptc_entity_events);
    if (IsSpeechGroupAllowed(PDialogueDef->ReactionToDecapitation)) {
        const CTCEntityEvents* ptc_enemy_entity_events = 0;
        enemy.PeekTC(&ptc_enemy_entity_events);
        CEventHitThing* pevent_hit_thing;
        if (ptc_enemy_entity_events->GetEvent(&pevent_hit_thing, CEventFilter_None())) {
            if (pevent_hit_thing->IsDecapitate())
                return PDialogueDef->ReactionToDecapitation;
        }
    }
    if (NCreatureMode::IsKnockedDown(enemy))
        return PDialogueDef->EnemyKnockedDown;
    CEventExpressionPerformedTo* pevent_expression = 0;
    if (ptc_entity_events->GetEvent(&pevent_expression, CEventFilter_None()))
        return PDialogueDef->Threat;
    if (IsSpeechGroupAllowed(PDialogueDef->WillSeenUsed)) {
        std::list<const CMessageEvent*> message_list;
        if (CMainGameComponent::Get()->GetWorld().GetMessageEventManager().FindAllMessages(
                CMessageEventFilter_IsOfType(MESSAGE_EVENT_HERO_CAST_SPELL), message_list) > 0)
            return PDialogueDef->WillSeenUsed;
    }
    if (IsSpeechGroupAllowed(PDialogueDef->ColleagueInjured)) {
        const std::map<unsigned __int64, CThingCreatureBase*>& combatants = combat_manager.GetCombatantInfo(enemy).DefenderInfo.Attackers;
        for (std::map<unsigned __int64, CThingCreatureBase*>::const_iterator it = combatants.begin(); it != combatants.end(); ++it) {
            const CThingCreatureBase* pattacker = (*it).second;
            if (pattacker != &creature && NCreatureMode::IsKnockedDown(*pattacker))
                return PDialogueDef->ColleagueInjured;
        }
    }
    if (creature.GetHealthPercentage() < 0.15f)
        return PDialogueDef->Injured;
    if (enemy.GetType() == 2 && GFRandom(100, CMainGameComponent::Get()->GetWorld().GetWorldSeed()) > 50) {
        EOpinionAttitudeType attitude = CMainGameComponent::Get()->GetWorld().GetOpinionReactionManager().GetAttitudeType(creature, 0);
        if (attitude == OPINION_ATTITUDE_TYPE_FEAR)
            return PDialogueDef->Scared;
    }
    return PDialogueDef->Threat;
}
