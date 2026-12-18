// Leaf: ?LessByUsersThenAddress@CBusyBufferList@@SG_NPBUSKeyed@@0@Z
// Retail 0x00C23220. Slot 1 at 012b38a8 and 012b3e38 compares unsigned keys and breaks ties by address. CSoundEventSet.h places BusyBuffers at +0x2b8. CStreamBuffer.h identifies the +0x10 word as the number of users.
struct SKeyed {
    unsigned char _pad[0x10];
    unsigned long m_key;                   // +0x10
};

class CBusyBufferList {
public:
    static bool __stdcall LessByUsersThenAddress(const SKeyed* a, const SKeyed* b);
};

bool __stdcall CBusyBufferList::LessByUsersThenAddress(const SKeyed* a, const SKeyed* b)
{
    if (a->m_key != b->m_key)
        return a->m_key < b->m_key;
    return a < b;
}
