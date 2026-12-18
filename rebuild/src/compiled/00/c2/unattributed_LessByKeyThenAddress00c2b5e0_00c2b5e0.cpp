// Leaf: ?LessByOwnerThenAddress@CResourceOwnerIndex@@SG_NPBUSKeyed@@0@Z
// Retail 0x00C2B5E0. Slot 1 at 012b42f8 and 012b4418 compares unsigned keys and breaks ties by address. Registry constructor 00c2a8c0 installs this index at +0x98. ReleaseOwnerEntries 00c2a640 repeatedly finds and releases the entries for one owner.
struct SKeyed {
    unsigned char _pad[0x4];
    unsigned long m_key;                   // +0x4
};

class CResourceOwnerIndex {
public:
    static bool __stdcall LessByOwnerThenAddress(const SKeyed* a, const SKeyed* b);
};

bool __stdcall CResourceOwnerIndex::LessByOwnerThenAddress(const SKeyed* a, const SKeyed* b)
{
    if (a->m_key != b->m_key)
        return a->m_key < b->m_key;
    return a < b;
}
