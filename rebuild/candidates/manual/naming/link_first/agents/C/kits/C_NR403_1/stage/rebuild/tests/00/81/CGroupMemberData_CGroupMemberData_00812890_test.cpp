// Behaviour test for 0x00812890 CGroupMemberData::CGroupMemberData(const CThingAICreature*, bool, unsigned long, unsigned long), linked with the
// object of the row. The functions of CBaseIntelligentPointer are recorders: PMember (+0) is built and takes the creature, then IsActive (+8),
// JoinedFrame (+0xC) and DeactivatedFrame (+0x10) are stored; the three bytes behind IsActive and the bytes behind the object stay.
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
static char g_log[32]; static int g_n = 0;     // the order of the calls: C constructor, D destructor, G GetPItem, S SetPItem, X operator delete
static const void* g_ptr[32];                  // and the object of each
static void* const kNoItem = (void*)0x11111111;
static void Log(char what, const void* p) { if (g_n < 31) { g_log[g_n] = what; g_ptr[g_n++] = p; g_log[g_n] = 0; } }
static void Clear() { g_n = 0; g_log[0] = 0; }
CBaseIntelligentPointer::CBaseIntelligentPointer() { Log('C', this); Item = (CBaseObject*)kNoItem; }
CBaseIntelligentPointer::~CBaseIntelligentPointer() { Log('D', this); }
CBaseObject* CBaseIntelligentPointer::GetPItem() const { Log('G', this); return Item; }
void CBaseIntelligentPointer::SetPItem(CBaseObject* item) { Log('S', this); Item = item; }
static int Fail(int line) { std::printf("FAIL line %d log %s\n", line, g_log); return 1; }
static bool g_watch = false;
void __cdecl operator delete(void* p) { if (g_watch) Log('X', p); }           // records only, nothing is released
static int CheckTable(void* object)                                          // slot 0 of the class table that the constructor stored
{
    CBaseIntelligentPointer plain;                                           // the base class has another table
    if (*(void**)object == *(void**)&plain) return 1;
    Clear();
    ((CBaseIntelligentPointer*)object)->~CBaseIntelligentPointer();          // through the table, flag 0: destroyed, not freed
    if (std::strcmp(g_log, "D") != 0 || g_ptr[0] != object) return 2;
    return 0;
}
static int CheckDelete(void* object)                                         // the same with flag 1: destroyed, then freed
{
    Clear(); g_watch = true; delete (CBaseIntelligentPointer*)object; g_watch = false;
    if (std::strcmp(g_log, "DX") != 0 || g_ptr[0] != object || g_ptr[1] != object) return 3;
    return 0;
}
class CThingAICreature;
class CGroupMemberData { public: CGroupMemberData(const CThingAICreature* member, bool active, unsigned long joined, unsigned long deactivated); };
inline void* operator new(unsigned int, void* where) { return where; }
static unsigned long body[8];                                               // 20 bytes of the object and 12 more
static int Run(const void* member, bool active, unsigned long joined, unsigned long deactivated)
{
    std::memset(body, 0xA5, sizeof body); Clear();
    void* p = new (body) CGroupMemberData((const CThingAICreature*)member, active, joined, deactivated);
    if (p != body || std::strcmp(g_log, "CS") != 0 || g_ptr[0] != body || g_ptr[1] != body) return __LINE__;
    if ((const void*)body[1] != member) return __LINE__;
    if (((unsigned char*)body)[8] != (active ? 1 : 0) || (body[2] >> 8) != 0xA5A5A5) return __LINE__;
    if (body[3] != joined || body[4] != deactivated) return __LINE__;
    if (body[5] != 0xA5A5A5A5 || body[6] != 0xA5A5A5A5 || body[7] != 0xA5A5A5A5) return __LINE__;
    return 0;
}
int main()
{
    int a, r;
    if ((r = Run(&a, true, 1234, 5678)) != 0) return Fail(r);
    if ((r = Run(&a, false, 0, 0xFFFFFFFF)) != 0) return Fail(r);
    if ((r = Run(0, true, 7, 0)) != 0) return Fail(r);
    if (CheckTable(body) != 0) return Fail(__LINE__);
    if (CheckDelete(body) != 0) return Fail(__LINE__);
    std::printf("00812890_TEST PASS\n");
    return 0;
}
