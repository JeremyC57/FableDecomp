// Leaf: ?LessByEntryKeyThenAddress@CSoundEventEntryQueue@@SG_NPBUSKeyed@@0@Z
// Retail 0x00C248E0. Slot 1 at 012b3b58 and 012b3d60 compares unsigned keys and breaks ties by address. FindEntry 00c21eb0 gets the first CSoundEventEntry at set +0x228 and compares its +0x1c key against the supplied limit. Constructor 00c222d0 builds the queue.
struct SKeyed {
    unsigned char _pad[0x1c];
    unsigned long m_key;                   // +0x1c
};

class CSoundEventEntryQueue {
public:
    static bool __stdcall LessByEntryKeyThenAddress(const SKeyed* a, const SKeyed* b);
};

bool __stdcall CSoundEventEntryQueue::LessByEntryKeyThenAddress(const SKeyed* a, const SKeyed* b)
{
    if (a->m_key != b->m_key)
        return a->m_key < b->m_key;
    return a < b;
}
