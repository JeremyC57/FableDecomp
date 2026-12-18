// Leaf: ?LessBySampleThenAddress@CEventSampleList@@SG_NPBUSKeyed@@0@Z
// Retail 0x00C24FF0. Slot 1 at 012b3c88 and 012b3f58 compares unsigned keys and breaks ties by address. CSoundEventSet.h places WaitingForData at +0x108, built at 00c222d0. The comparator uses the sample pointer at event +0x18 and StopWaitingForData 00c20920 removes the event.
struct SKeyed {
    unsigned char _pad[0x18];
    unsigned long m_key;                   // +0x18
};

class CEventSampleList {
public:
    static bool __stdcall LessBySampleThenAddress(const SKeyed* a, const SKeyed* b);
};

bool __stdcall CEventSampleList::LessBySampleThenAddress(const SKeyed* a, const SKeyed* b)
{
    if (a->m_key != b->m_key)
        return a->m_key < b->m_key;
    return a < b;
}
