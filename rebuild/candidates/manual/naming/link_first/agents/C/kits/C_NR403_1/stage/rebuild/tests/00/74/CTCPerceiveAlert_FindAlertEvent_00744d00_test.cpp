// Behaviour test for 0x00744D00 CTCPerceiveThing::ReactToAlerts(), linked with the object of the row. The search asks the message manager of the
// world (+0x60) for events of type 12 (MESSAGE_EVENT_YELL_I_SEE_HIM) that the owner (+4) can see or hear. When the originator of the event (+0x48)
// is alive and an ally of the owner, and the target of the event is the thing perceived (+0xC), the thing is known directly: +0x30 is set, +0x1C is
// cleared and SetLastAwareInfo runs. In every other case nothing changes.
#include <cstdio>
#include <cstring>

class CBaseObject;
class CBaseIntelligentPointer { public:
    virtual ~CBaseIntelligentPointer();
    CBaseObject* GetPItem() const;             // 0x00A01B50
    CBaseObject* Item;
};
static char g_log[32]; static int g_n = 0;     // the calls: W PeekWorld, F search, o GetPItem of the originator, a AreThingsAllies, T GetPTarget, p GetPItem of the perceived thing, L SetLastAwareInfo
static void Log(char what) { if (g_n < 31) { g_log[g_n++] = what; g_log[g_n] = 0; } }
static unsigned char body[0x60], before[0x60], event[0x60], world[0x100], manager[8], owner[0xA0], sender[0xA0], target[0xA0];
static const void* g_found = 0; static bool g_allies = false; static void* g_target = 0; static int g_bad = 0;
CBaseIntelligentPointer::~CBaseIntelligentPointer() { }
CBaseObject* CBaseIntelligentPointer::GetPItem() const
{
    if ((void*)this == (void*)(event + 0x48)) Log('o'); else if ((void*)this == (void*)(body + 0xC)) Log('p'); else Log('?');
    return Item;
}
class CThing; class CThingCreatureBase; class CWorld; class CMessageEvent;
class CMessageEventFilter_IsOfType { public: long Type; };
class CMessageEventFilter_CanBeSeenOrHeard { public: const CThing* Perceiver; };
template <class A, class B> class CFilter_Bind2 { public: const A* First; const B* Second; };
class CMessageEventManager { public: template <class F> const CMessageEvent* FindMostRecentMessage(const F& filter) const; };
typedef CFilter_Bind2<CMessageEventFilter_IsOfType, CMessageEventFilter_CanBeSeenOrHeard> TFilter;
template <> const CMessageEvent* CMessageEventManager::FindMostRecentMessage<TFilter>(const TFilter& filter) const    // 0x00746260
{
    Log('F'); if ((void*)this != (void*)manager || filter.First->Type != 12 || (void*)filter.Second->Perceiver != (void*)owner) ++g_bad;
    return (const CMessageEvent*)g_found;
}
class CTCBase { protected: const CWorld& PeekWorld() const; };                // 0x00686A80
const CWorld& CTCBase::PeekWorld() const { Log('W'); if ((void*)this != (void*)body) ++g_bad; return *(const CWorld*)world; }
class CTCEnemy { public: static bool __fastcall AreThingsAllies(const CThing& first, const CThing& second); };       // 0x0076D4F0
bool __fastcall CTCEnemy::AreThingsAllies(const CThing& first, const CThing& second)
{
    Log('a'); if ((void*)&first != (void*)sender || (void*)&second != (void*)owner) ++g_bad;
    return g_allies;
}
class CMessageEvent { public: template <class T> T* GetPTarget() const; };
template <> CThingCreatureBase* CMessageEvent::GetPTarget<CThingCreatureBase>() const                                  // 0x006AF520
{
    Log('T'); if ((void*)this != (void*)event) ++g_bad;
    return (CThingCreatureBase*)g_target;
}
class CTCPerceiveThing { friend void Call(); void ReactToAlerts(); void SetLastAwareInfo(); };
void CTCPerceiveThing::SetLastAwareInfo() { Log('L'); if ((void*)this != (void*)body) ++g_bad; }
static int Fail(int line) { std::printf("FAIL line %d log %s bad %d\n", line, g_log, g_bad); return 1; }
void Call() { ((CTCPerceiveThing*)body)->ReactToAlerts(); }
static CBaseIntelligentPointer g_pointer;
static void Put(unsigned char* at, void* item) { *(void**)at = *(void**)&g_pointer; *(void**)(at + 4) = item; }
static bool Run(const void* found, void* originator, unsigned state, unsigned long type, bool allies, void* aim, const char* log, bool aware)
{
    unsigned i;
    for (i = 0; i < sizeof body; ++i) body[i] = (unsigned char)(i * 7 + 3);
    for (i = 0; i < sizeof world; ++i) world[i] = (unsigned char)(i * 3 + 1);
    std::memset(event, 0x55, sizeof event); std::memset(sender, 0xEE, sizeof sender); std::memset(owner, 0xEE, sizeof owner);
    *(void**)(world + 0x60) = manager; *(void**)(body + 4) = owner; Put(body + 0xC, target); Put(event + 0x48, originator); Put(event + 0x50, target);
    sender[0x91] = (unsigned char)state; *(unsigned long*)(sender + 0x6C) = type;
    std::memcpy(before, body, sizeof body); g_found = found; g_allies = allies; g_target = aim; g_n = 0; g_log[0] = 0; g_bad = 0;
    Call();
    if (aware) { before[0x30] = 1; *(long*)(before + 0x1C) = 0; }
    return std::strcmp(g_log, log) == 0 && g_bad == 0 && std::memcmp(before, body, sizeof body) == 0;
}
int main()
{
    if (!Run(0, sender, 0, 0, true, target, "WF", false)) return Fail(__LINE__);                 // no such event
    if (!Run(event, 0, 0, 0, true, target, "WFo", false)) return Fail(__LINE__);                 // its originator is gone
    if (!Run(event, sender, 0x01, 0, true, target, "WFooo", false)) return Fail(__LINE__);       // the originator is dead
    if (!Run(event, sender, 0xFE, 0, false, target, "WFoooa", false)) return Fail(__LINE__);     // alive, but no ally of the owner
    if (!Run(event, sender, 0xFE, 0, true, sender, "WFoooaTp", false)) return Fail(__LINE__);    // the event is about another thing
    if (!Run(event, sender, 0xFE, 0, true, target, "WFoooaTppL", true)) return Fail(__LINE__);   // a thing without type bits counts as well
    if (!Run(event, sender, 0x00, 0xFFFFFFFF, true, target, "WFoooaTppL", true)) return Fail(__LINE__);
    std::printf("00744d00_TEST PASS\n");
    return 0;
}
