#ifndef FABLE_LIBPK_CEMITTERLISTS_H
#define FABLE_LIBPK_CEMITTERLISTS_H
// The two lists of the emitters that the instance registry keeps (constructor 0x00C2BD90): by source and handle, and by source alone. Descriptive
// names (libpk has no PDB or RTTI). Each class is told by the tables Fable.exe stores: the abstract PKCTRList<T>, the keyed list over it and the list
// that owns the container (slots 0 to 3 the comparators, 16 TransferAllFrom, 17 FindByKey).
#ifndef FABLE_RETAIL_PKCTRMULTIKEYEDLIST
#define FABLE_RETAIL_PKCTRMULTIKEYEDLIST
#endif
#ifndef FABLE_RETAIL_PKCTRKEYEDLIST_DTOR_INLINE
#define FABLE_RETAIL_PKCTRKEYEDLIST_DTOR_INLINE
#endif
#ifndef FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#define FABLE_RETAIL_LIBPK_EVENT_SCRIPT_CTOR_PASS23
#endif
#include "libpk/PKCTRKeyedList.h"
#include "libpk/PKCTRRedblackTree.h"
#include "libpk/CSoundEmitter.h"


class CEmitterKeyIndex : public PKCTRKeyedList<CSoundEmitter, CEmitterKey, &CSoundEmitter::GetEmitterKey> {   // table 0x012B4510, over 0x012B45A0
public:
    CEmitterKeyIndex(PKCTRAllocator* allocator) : PKCTRKeyedList<CSoundEmitter, CEmitterKey, &CSoundEmitter::GetEmitterKey>(&m_tree), m_tree(allocator) { }
    virtual ~CEmitterKeyIndex() { }
    PKCTRRedblackTree m_tree;                 // +0x08
};

class CEmitterSourceIndex : public PKCTRMultiKeyedList<CSoundEmitter, CEmitterSource*, &CSoundEmitter::GetSource> {   // table 0x012B45E8, over 0x012B4558
public:
    CEmitterSourceIndex(PKCTRAllocator* allocator) : PKCTRMultiKeyedList<CSoundEmitter, CEmitterSource*, &CSoundEmitter::GetSource>(&m_tree), m_tree(allocator) { }
    virtual ~CEmitterSourceIndex() { }
    PKCTRRedblackTree m_tree;                 // +0x08
};

#endif // FABLE_LIBPK_CEMITTERLISTS_H
