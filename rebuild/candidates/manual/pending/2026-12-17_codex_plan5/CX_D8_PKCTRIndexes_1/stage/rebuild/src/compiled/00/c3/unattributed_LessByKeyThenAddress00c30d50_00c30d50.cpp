// Leaf: ?LessBySequenceThenAddress@CLoadMessageComparator@@SG_NPBUSKeyed@@0@Z
// Retail 0x00C30D50. Slot 1 at 012b4c78 and 012b4cc0 compares unsigned keys and breaks ties by address. CScriptHost.h places Sequence at +8 in CLoadMessage. The log constructor 00c308f0 and message insertion 00c307e0 use this list.
struct SKeyed {
    unsigned char _pad[0x8];
    unsigned long m_key;                   // +0x8
};

class CLoadMessageComparator {
public:
    static bool __stdcall LessBySequenceThenAddress(const SKeyed* a, const SKeyed* b);
};

bool __stdcall CLoadMessageComparator::LessBySequenceThenAddress(const SKeyed* a, const SKeyed* b)
{
    if (a->m_key != b->m_key)
        return a->m_key < b->m_key;
    return a < b;
}
