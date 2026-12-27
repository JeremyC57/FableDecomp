#ifndef FABLE_LIBPK_CREGIONNODELIST_H
#define FABLE_LIBPK_CREGIONNODELIST_H
// The nodes of a region map (destructor 0x00C46860, member +0x04) by position and length. Descriptive names (libpk has no PDB or RTTI). Each class is
// told by the tables Fable.exe stores: the abstract PKCTRList<T>, the keyed list over it and the list that owns the container (slots 0 to 3 the
// comparators, 16 TransferAllFrom, 17 FindByKey).
#ifndef FABLE_RETAIL_PKCTRKEYEDLIST_DTOR_INLINE
#define FABLE_RETAIL_PKCTRKEYEDLIST_DTOR_INLINE
#endif
#ifndef FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#endif
#include "libpk/PKCTRKeyedList.h"
#include "libpk/PKCTRRedblackTree.h"
#include "libpk/SRegionLookupKey.h"         // SRegionNode

class CRegionNodeList : public PKCTRKeyedList<SRegionNode, SRegionLookupKey, &SRegionNode::GetKey> {   // table 0x012B7DF8, over 0x012B7DB0
public:
    CRegionNodeList(PKCTRAllocator* allocator) : PKCTRKeyedList<SRegionNode, SRegionLookupKey, &SRegionNode::GetKey>(&m_tree), m_tree(allocator) { }
    virtual ~CRegionNodeList() { }
    PKCTRRedblackTree m_tree;                 // +0x08
};

#endif // FABLE_LIBPK_CREGIONNODELIST_H
