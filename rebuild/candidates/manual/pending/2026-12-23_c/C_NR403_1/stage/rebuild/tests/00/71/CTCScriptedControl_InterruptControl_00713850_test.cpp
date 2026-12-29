// Behaviour test for 0x00713850 CTCScriptedControl::InterruptControl(), linked with the object of the row: when the front action of the list
// (+0x14) has started its Exit (slot 5) runs, then the list is cleared, the quest manager hears of the thing (+4), the script handle (+0xC) is
// emptied through a local pointer, and only after that local is destroyed the locked flag (+0x18, one byte) is cleared.
#include <cstdio>
#include <cstring>

class CBaseObject;
class CBaseIntelligentPointer { public:
    CBaseIntelligentPointer();                 // 0x00A01B10
    virtual ~CBaseIntelligentPointer();        // 0x00A01C10
    CBaseObject* GetPItem() const;             // 0x00A01B50
    void SetPItem(CBaseObject* item);          // 0x00A01B90
    CBaseObject* Item;
};
static unsigned char* g_flag = 0; static unsigned char g_seen = 0;             // the locked flag as the destructor of the local finds it
static char g_log[32]; static int g_n = 0;     // the order of the calls: C constructor, D destructor, G GetPItem, S SetPItem, E Exit, K clear, Q OnEntityInterrupted
static const void* g_ptr[32];                  // and the object of each
static void* const kNoItem = (void*)0x11111111;
static void Log(char what, const void* p) { if (g_n < 31) { g_log[g_n] = what; g_ptr[g_n++] = p; g_log[g_n] = 0; } }
static void Clear() { g_n = 0; g_log[0] = 0; }
CBaseIntelligentPointer::CBaseIntelligentPointer() { Log('C', this); Item = (CBaseObject*)kNoItem; }
CBaseIntelligentPointer::~CBaseIntelligentPointer() { g_seen = *g_flag; Log('D', this); }
CBaseObject* CBaseIntelligentPointer::GetPItem() const { Log('G', this); return Item; }
void CBaseIntelligentPointer::SetPItem(CBaseObject* item) { Log('S', this); Item = item; }
static int Fail(int line) { std::printf("FAIL line %d log %s\n", line, g_log); return 1; }
class CScriptGameResourceObjectScriptedThing;
class CTCScriptedControl { public: class CActionBase; void InterruptControl(); };
static unsigned char body[0x30], before[0x30];
static void Fill() { for (unsigned i = 0; i < sizeof body; ++i) body[i] = before[i] = (unsigned char)(i * 7 + 3); Clear(); }
static bool Same(unsigned from, unsigned to) { return std::memcmp(body + from, before + from, to - from) == 0; }
static bool Outside(const void* p) { return p < (void*)body || p >= (void*)(body + sizeof body); }
class CTCScriptedControl::CActionBase { public:                             // the row calls slot 5
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4(); virtual void Exit();
    void* PTCScript; bool Activated; bool Terminated;
};
typedef CTCScriptedControl::CActionBase TAction;
void TAction::Slot0() { Log('0', this); } void TAction::Slot1() { Log('1', this); } void TAction::Slot2() { Log('2', this); }
void TAction::Slot3() { Log('3', this); } void TAction::Slot4() { Log('4', this); } void TAction::Exit() { Log('E', this); }
class CThing;
class CQuestManager { public: void OnEntityInterrupted(CThing& thing); };   // 0x004AFBB0
static const void* g_thing = 0;
void CQuestManager::OnEntityInterrupted(CThing& thing) { Log('Q', this); g_thing = &thing; }
template <class T> class CCountedPointer { public: T* Data; void* Info; };
template <class T> class CTBaseSingletonNoDefaultAlloc { static CCountedPointer<T> PClass; };
static CQuestManager g_quest;
template <> CCountedPointer<CQuestManager> CTBaseSingletonNoDefaultAlloc<CQuestManager>::PClass = { &g_quest, 0 };   // 0x013B89FC
struct SNode { SNode* Next; SNode* Prev; CCountedPointer<TAction> Action; };
namespace std {
template <class T> class allocator;
template <class T, class A> class _List_base { public: void* Node; void clear(); };
template <> void _List_base<CCountedPointer<TAction>, allocator<CCountedPointer<TAction> > >::clear() { Log('K', this); }   // 0x00719280
}
static int Run(int actions, bool activated, const char* log)
{
    static SNode head, first, second; static TAction a, b; static int thing;
    int i = 0;
    Fill();
    a.Activated = activated; a.Terminated = !activated; b.Activated = !activated; b.Terminated = activated;
    first.Action.Data = &a; second.Action.Data = &b;                        // the back action has the other state
    head.Action.Data = &b;                                                  // never to be looked at
    head.Next = actions ? &first : &head; head.Prev = actions ? &second : &head;
    first.Next = &second; first.Prev = &head; second.Next = &head; second.Prev = &first;
    *(void**)(body + 4) = *(void**)(before + 4) = &thing;
    *(void**)(body + 0x14) = *(void**)(before + 0x14) = &head;
    body[0x18] = before[0x18] = 0x40; g_flag = body + 0x18; g_seen = 0; g_thing = 0;
    ((CTCScriptedControl*)body)->InterruptControl();
    if (std::strcmp(g_log, log) != 0) return __LINE__;
    if (log[0] == 'E' && g_ptr[i++] != &a) return __LINE__;
    if (g_ptr[i] != body + 0x14 || g_ptr[i + 1] != &g_quest || g_thing != &thing) return __LINE__;
    i += 2;
    if (!Outside(g_ptr[i]) || g_ptr[i + 1] != g_ptr[i] || g_ptr[i + 2] != g_ptr[i] || g_ptr[i + 3] != body + 0xC || g_ptr[i + 4] != g_ptr[i]) return __LINE__;
    if (*(void**)(body + 0x10) != 0) return __LINE__;
    if (g_seen != 0x40 || body[0x18] != 0) return __LINE__;
    if (!Same(0, 0x10) || !Same(0x14, 0x18) || !Same(0x19, 0x30)) return __LINE__;
    return 0;
}
int main()
{
    int r;
    if ((r = Run(0, true, "KQCSGSD")) != 0) return Fail(r);                  // no action
    if ((r = Run(0, false, "KQCSGSD")) != 0) return Fail(r);                 // no action, and the list's own node is not taken for one
    if ((r = Run(2, false, "KQCSGSD")) != 0) return Fail(r);                 // the front action has not started
    if ((r = Run(2, true, "EKQCSGSD")) != 0) return Fail(r);
    std::printf("00713850_TEST PASS\n");
    return 0;
}
