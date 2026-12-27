#ifndef FABLE_LIBPK_CAMBIENTSOUNDLIST_H
#define FABLE_LIBPK_CAMBIENTSOUNDLIST_H
// The sounds of one ambient emitter (constructor 0x00C44EB0, member +0x50). Descriptive names (libpk has no PDB or RTTI). The class is told by the tables
// Fable.exe stores: the abstract PKCTRList<T>, the unkeyed list over it and the list that owns the container (slots 0 to 3 the comparators, 16 TransferAllFrom).
#ifndef FABLE_RETAIL_PKCTRUNKEYEDLIST
#define FABLE_RETAIL_PKCTRUNKEYEDLIST
#endif
#ifndef FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#endif
#include "libpk/PKCTRKeyedList.h"
#include "libpk/PKCTRRedblackTree.h"

struct CSoundResource {                                   // only what the lists read; 0x00C377B0 adds to the peak
    const unsigned long& GetNumber() const { return m_number; }
    unsigned char _pad00[8];
    unsigned long m_number;                                 // +0x08
    float Peak;                                             // +0x0C
};

class CAmbientSoundList : public PKCTRUnkeyedList<CSoundResource> {   // table 0x012B7CE8, over 0x012B7C58
public:
    CAmbientSoundList(PKCTRAllocator* allocator) : PKCTRUnkeyedList<CSoundResource>(&m_tree), m_tree(allocator) { }
    virtual ~CAmbientSoundList() { }
    PKCTRRedblackTree m_tree;                 // +0x08
};

#endif // FABLE_LIBPK_CAMBIENTSOUNDLIST_H
