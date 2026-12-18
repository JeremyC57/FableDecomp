// Leaf: ?LessBySourceThenAddress@CEmitterSourceIndex@@SG_NPBUSKeyed@@0@Z
// Retail 0x00C2C3C0. Slot 1 at 012b4558 orders the +8 source pointer as an unsigned key and breaks ties by address. Constructor 00c2bd90 builds this source index at +4, final table 012b45e8. The emitter 00c37c90 registers here. CreateEntriesForSource 00c37c40 uses its +8 source pointer.
struct SKeyed {
    unsigned char _pad[0x8];
    unsigned long m_key;                   // +0x8
};

class CEmitterSourceIndex {
public:
    static bool __stdcall LessBySourceThenAddress(const SKeyed* a, const SKeyed* b);
};

bool __stdcall CEmitterSourceIndex::LessBySourceThenAddress(const SKeyed* a, const SKeyed* b)
{
    if (a->m_key != b->m_key)
        return a->m_key < b->m_key;
    return a < b;
}
