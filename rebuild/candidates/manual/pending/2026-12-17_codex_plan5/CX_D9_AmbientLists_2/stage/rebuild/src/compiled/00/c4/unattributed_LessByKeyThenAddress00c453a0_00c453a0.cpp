// Leaf: ?IsLess@CAmbientEventList@@UBEHPBX0@Z
// Retail 0x00C453A0. Slot 1 at 012b7ca0 orders the unsigned schedule time at +4, breaking ties by pointer. 00c44eb0 builds this list at emitter +0x20 via 00c45660. 00c44ce0 models pending CAmbientEvent records here.
#include "libpk/PKCTRList.h"
class CAmbientEvent;

class CAmbientEventList : public PKCTRList<CAmbientEvent> {
public:
    virtual int IsLess(const void* first, const void* second) const;
    virtual void TransferAllFrom(PKCTRList<CAmbientEvent>* source);
};

struct SKeyed {
    unsigned char _pad[0x4];
    unsigned long m_key;                   // +0x4
};

int CAmbientEventList::IsLess(const void* first, const void* second) const
{
    const SKeyed* a = static_cast<const SKeyed*>(first);
    const SKeyed* b = static_cast<const SKeyed*>(second);
    if (a->m_key != b->m_key)
        return a->m_key < b->m_key;
    return a < b;
}
