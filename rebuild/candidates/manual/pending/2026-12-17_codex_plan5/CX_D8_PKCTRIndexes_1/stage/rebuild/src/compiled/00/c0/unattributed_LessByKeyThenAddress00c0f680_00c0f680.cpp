// Leaf: ?LessBySampleThenAddress@CDriverSampleComparator@@SG_NPBUSKeyed@@0@Z
// Retail 0x00C0F680. Slot 1 at 012b2350 and 012b2488 compares unsigned keys and breaks ties by address. CScriptHost.h places the driver list at +0x50. CCustomDriver.h puts its sample pointer at driver +4. The list looks up drivers by sample.
struct SKeyed {
    unsigned char _pad[0x4];
    unsigned long m_key;                   // +0x4
};

class CDriverSampleComparator {
public:
    static bool __stdcall LessBySampleThenAddress(const SKeyed* a, const SKeyed* b);
};

bool __stdcall CDriverSampleComparator::LessBySampleThenAddress(const SKeyed* a, const SKeyed* b)
{
    if (a->m_key != b->m_key)
        return a->m_key < b->m_key;
    return a < b;
}
