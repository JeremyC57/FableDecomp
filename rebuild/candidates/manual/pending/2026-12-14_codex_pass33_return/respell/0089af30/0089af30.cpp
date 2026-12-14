// Leaf: ?RemoveAllCutSceneSkippedMessages@CGameScriptInterface@@UBEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_MESSAGEEVENTMANAGER
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_REMOVE
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_FINDALL
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS
#define FABLE_RETAIL_CMESSAGEEVENTFILTERS_ISOFTYPE_CTOR
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CMESSAGEEVENT
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_REVERSE
#define FABLE_RETAIL_STLP_LIST_SIZE_DISTANCE
#define FABLE_RETAIL_STLP_LIST_PUSHBACK_NOINLINE
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CMessageEvent.h"
#include "engine/CMessageEventFilters.h"
#define FABLE_RETAIL_MINION_CONFIRMATION_PASS29
#include "engine/CMessageEventManager.h"
#include "engine/CWorld.h"
#include "engine/CGameScriptInterface.h"


// Inline-budget: subtitle list owners 00493911, 00493BC2, 00493BDD and
// 00493EAB use size optimization. Ordinary clear expands in the speed
// caller while the two distinct destructor symbols both fold to 00493BDD.
#pragma optimize("s", on)
namespace std {
typedef const CMessageEvent* EventPtr;
template<> inline size_t list<EventPtr>::size() const
{
    return distance(begin(), end());
}
template<> inline void _List_base<EventPtr, allocator<EventPtr> >::clear()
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
template<> FABLE_FORCEINLINE _List_base<EventPtr, allocator<EventPtr> >::~_List_base()
{
    clear();
    _M_node.deallocate(_M_node._M_data, 1);
}
template<> inline list<EventPtr>::~list() { }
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

void CGameScriptInterface::RemoveAllCutSceneSkippedMessages() const
{
    CMessageEventManager& manager = World->GetMessageEventManager();
    std::list<const CMessageEvent*> found;
    if (manager.FindAllMessages(CMessageEventFilter_IsOfType(MESSAGE_EVENT_SKIP_CUT_SCENE), found) > 0) {
        for (std::list<const CMessageEvent*>::iterator it = found.begin(); it != found.end(); ++it)
            manager.RemoveMessage(*it);
    }
}
