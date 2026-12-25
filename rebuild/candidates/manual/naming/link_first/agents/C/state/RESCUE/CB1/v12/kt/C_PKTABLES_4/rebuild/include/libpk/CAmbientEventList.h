#ifndef FABLE_LIBPK_CAMBIENTEVENTLIST_H
#define FABLE_LIBPK_CAMBIENTEVENTLIST_H
// The waiting events of an ambient emitter in the order they are due (constructor 0x00C44EB0, member +0x20). Descriptive names (libpk has no PDB or
// RTTI). Each class is told by the tables Fable.exe stores: the abstract PKCTRList<T>, the keyed list over it and the list that owns the container
// (slots 0 to 3 the comparators, 16 TransferAllFrom, 17 FindByKey).
#ifndef FABLE_RETAIL_PKCTRMULTIKEYEDLIST
#define FABLE_RETAIL_PKCTRMULTIKEYEDLIST
#endif
#ifndef FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#endif
#ifndef FABLE_RETAIL_CAMBIENTEVENT_LIST_KEY
#define FABLE_RETAIL_CAMBIENTEVENT_LIST_KEY
#endif
#include "libpk/PKCTRKeyedList.h"
#include "libpk/PKCTRRedblackTree.h"
#include "libpk/CAmbientEventItem.h"


class CAmbientEventList : public PKCTRMultiKeyedList<CAmbientEvent, unsigned long, &CAmbientEvent::GetDueTime> {   // table 0x012B7CA0, over 0x012B7C10
public:
    CAmbientEventList(PKCTRAllocator* allocator) : PKCTRMultiKeyedList<CAmbientEvent, unsigned long, &CAmbientEvent::GetDueTime>(&m_tree), m_tree(allocator) { }
    virtual ~CAmbientEventList() { }
    PKCTRRedblackTree m_tree;                 // +0x08
};

#endif // FABLE_LIBPK_CAMBIENTEVENTLIST_H
