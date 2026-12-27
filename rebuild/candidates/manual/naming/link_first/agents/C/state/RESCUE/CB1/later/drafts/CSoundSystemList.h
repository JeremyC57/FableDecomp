#ifndef FABLE_LIBPK_CSOUNDSYSTEMLIST_H
#define FABLE_LIBPK_CSOUNDSYSTEMLIST_H
#ifndef FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#endif
#ifndef FABLE_RETAIL_PKCTRUNKEYEDLIST
#define FABLE_RETAIL_PKCTRUNKEYEDLIST
#endif
#include "libpk/PKCTRKeyedList.h"
#include "libpk/PKCTRRedblackTree.h"

// The sound system's banks (table 0x012B1C98, 0x30 bytes): a list without a key in a tree of its own. Descriptive names (no PDB or RTTI for libpk).
class CStreamSoundBank;
class CSoundSystemList : public PKCTRUnkeyedList<CStreamSoundBank> {
public:
    CSoundSystemList(PKCTRAllocator* allocator) : PKCTRUnkeyedList<CStreamSoundBank>(&m_tree), m_tree(allocator) { }      // 0x00C0A660
    virtual ~CSoundSystemList() { }                                  // 0x00C0A160
    PKCTRRedblackTree m_tree;                                        // +0x08
};

#endif
