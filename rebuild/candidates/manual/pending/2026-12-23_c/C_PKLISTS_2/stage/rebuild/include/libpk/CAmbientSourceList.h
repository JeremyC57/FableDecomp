#ifndef FABLE_LIBPK_CAMBIENTSOURCELIST_H
#define FABLE_LIBPK_CAMBIENTSOURCELIST_H
// The ambient sources of a sound emitter by their definition (constructor 0x00C37C90, member +0x28). Descriptive names (libpk has no PDB or RTTI).
// Each class is told by the tables Fable.exe stores: the abstract PKCTRList<T>, the keyed list over it and the list that owns the container (slots 0
// to 3 the comparators, 16 TransferAllFrom, 17 FindByKey).
#ifndef FABLE_RETAIL_PKCTRKEYEDLIST_DTOR_INLINE
#define FABLE_RETAIL_PKCTRKEYEDLIST_DTOR_INLINE
#endif
#ifndef FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#endif
#ifndef FABLE_RETAIL_CAMBIENTSOURCE_LIST_KEY
#define FABLE_RETAIL_CAMBIENTSOURCE_LIST_KEY
#endif
#include "libpk/PKCTRKeyedList.h"
#include "libpk/PKCTRRedblackTree.h"
#include "libpk/CAmbientSource.h"


class CAmbientSourceList : public PKCTRKeyedList<CAmbientSource, void*, &CAmbientSource::GetDefinition> {   // table 0x012B5328, over 0x012B52E0
public:
    CAmbientSourceList(PKCTRAllocator* allocator) : PKCTRKeyedList<CAmbientSource, void*, &CAmbientSource::GetDefinition>(&m_tree), m_tree(allocator) { }
    virtual ~CAmbientSourceList() { }
    PKCTRRedblackTree m_tree;                 // +0x08
};

#endif // FABLE_LIBPK_CAMBIENTSOURCELIST_H
