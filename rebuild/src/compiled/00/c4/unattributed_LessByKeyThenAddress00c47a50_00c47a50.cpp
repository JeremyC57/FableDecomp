// Leaf: ?IsLess@CAmbientTriggerList@@UBEHPBX0@Z
// Retail 0x00C47A50. Slot 1 at 012b7f88 orders the unsigned schedule time at +4, breaking ties by pointer. 00c47340 creates this list at source +8. 00c47050 constructs and schedules CAmbientTrigger records here.
#include "libpk/PKCTRList.h"
class CAmbientTrigger;

class CAmbientTriggerList : public PKCTRList<CAmbientTrigger> {
public:
    virtual int IsLess(const void* first, const void* second) const;
    virtual void TransferAllFrom(PKCTRList<CAmbientTrigger>* source);
};

struct SKeyed {
    unsigned char _pad[0x4];
    unsigned long m_key;                   // +0x4
};

int CAmbientTriggerList::IsLess(const void* first, const void* second) const
{
    const SKeyed* a = static_cast<const SKeyed*>(first);
    const SKeyed* b = static_cast<const SKeyed*>(second);
    if (a->m_key != b->m_key)
        return a->m_key < b->m_key;
    return a < b;
}
