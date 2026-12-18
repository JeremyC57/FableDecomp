// Leaf: ?LessByPriorityThenAddress@CEventPriorityList@@SG_NPBUSKeyed@@0@Z
// Retail 0x00C24620. Slot 1 at 012b3ac8 and 012b3cd0 compares unsigned keys and breaks ties by address. CSoundEventSet 00c222d0 uses this list for three event queues. Initialise 00c21c20 adds the event to +0x198. Slot 1 orders the Priority at event +0x14.
struct SKeyed {
    unsigned char _pad[0x14];
    unsigned long m_key;                   // +0x14
};

class CEventPriorityList {
public:
    static bool __stdcall LessByPriorityThenAddress(const SKeyed* a, const SKeyed* b);
};

bool __stdcall CEventPriorityList::LessByPriorityThenAddress(const SKeyed* a, const SKeyed* b)
{
    if (a->m_key != b->m_key)
        return a->m_key < b->m_key;
    return a < b;
}
