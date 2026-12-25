#ifndef FABLE_LIBPK_CAMBIENTTRIGGERLISTS_H
#define FABLE_LIBPK_CAMBIENTTRIGGERLISTS_H
// The two lists of an ambient source (constructor 0x00C47340): the triggers in the order they are due (+0x08) and the channels (+0x38). Descriptive
// names (libpk has no PDB or RTTI). Each class is told by the tables Fable.exe stores: the abstract PKCTRList<T>, the keyed list over it and the list
// that owns the container (slots 0 to 3 the comparators, 16 TransferAllFrom, 17 FindByKey).
#ifndef FABLE_RETAIL_PKCTRMULTIKEYEDLIST
#define FABLE_RETAIL_PKCTRMULTIKEYEDLIST
#endif
#ifndef FABLE_RETAIL_PKCTRUNKEYEDLIST
#define FABLE_RETAIL_PKCTRUNKEYEDLIST
#endif
#ifndef FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#endif
#ifndef FABLE_RETAIL_CAMBIENTTRIGGER_LIST_KEY
#define FABLE_RETAIL_CAMBIENTTRIGGER_LIST_KEY
#endif
#include "libpk/PKCTRKeyedList.h"
#include "libpk/PKCTRRedblackTree.h"
#include "libpk/CAmbientTrigger.h"


class CAmbientTriggerList : public PKCTRMultiKeyedList<CAmbientTrigger, unsigned long, &CAmbientTrigger::GetTime> {   // table 0x012B7F88, over 0x012B7EF8
public:
    CAmbientTriggerList(PKCTRAllocator* allocator) : PKCTRMultiKeyedList<CAmbientTrigger, unsigned long, &CAmbientTrigger::GetTime>(&m_tree), m_tree(allocator) { }
    virtual ~CAmbientTriggerList() { }
    PKCTRRedblackTree m_tree;                 // +0x08
};

class CAmbientChannelList : public PKCTRUnkeyedList<CAmbientChannel> {   // table 0x012B7FD0, over 0x012B7F40
public:
    CAmbientChannelList(PKCTRAllocator* allocator) : PKCTRUnkeyedList<CAmbientChannel>(&m_tree), m_tree(allocator) { }
    virtual ~CAmbientChannelList() { }
    PKCTRRedblackTree m_tree;                 // +0x08
};

#endif // FABLE_LIBPK_CAMBIENTTRIGGERLISTS_H
