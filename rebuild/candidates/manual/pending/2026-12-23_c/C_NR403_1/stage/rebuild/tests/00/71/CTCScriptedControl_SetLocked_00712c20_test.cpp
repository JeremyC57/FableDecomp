// Behaviour test for 0x00712C20 CTCScriptedControl::SetLocked(CScriptGameResourceObjectScriptedThing&, EScriptAIPriority), linked with the object
// of the row. The functions of CBaseIntelligentPointer are recorders: the thing goes through one local pointer into the pointer at +0xC, the
// local is destroyed, and only then the locked flag (+0x18, one byte) and the priority (+0x1C) are stored; nothing else changes.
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
static char g_log[32]; static int g_n = 0;     // the order of the calls: C constructor, D destructor, G GetPItem, S SetPItem, X operator delete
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
enum EScriptAIPriority { EScriptAIPriority_Force32 = 0x7fffffff };
class CTCScriptedControl { public: void SetLocked(CScriptGameResourceObjectScriptedThing& thing, EScriptAIPriority priority); };
static unsigned char body[0x30], before[0x30];
static void Fill() { for (unsigned i = 0; i < sizeof body; ++i) body[i] = before[i] = (unsigned char)(i * 7 + 3); Clear(); }
static bool Same(unsigned from, unsigned to) { return std::memcmp(body + from, before + from, to - from) == 0; }
static bool Outside(const void* p) { return p < (void*)body || p >= (void*)(body + sizeof body); }
static int Run(const void* thing, long priority)
{
    Fill(); body[0x18] = before[0x18] = 0x40; g_flag = body + 0x18; g_seen = 0;
    ((CTCScriptedControl*)body)->SetLocked(*(CScriptGameResourceObjectScriptedThing*)thing, (EScriptAIPriority)priority);
    if (std::strcmp(g_log, "CSGSD") != 0) return __LINE__;
    if (!Outside(g_ptr[0]) || g_ptr[1] != g_ptr[0] || g_ptr[2] != g_ptr[0] || g_ptr[3] != body + 0xC || g_ptr[4] != g_ptr[0]) return __LINE__;
    if (*(const void**)(body + 0x10) != thing) return __LINE__;
    if (g_seen != 0x40 || body[0x18] != 1 || *(long*)(body + 0x1C) != priority) return __LINE__;
    if (!Same(0, 0x10) || !Same(0x14, 0x18) || !Same(0x19, 0x1C) || !Same(0x20, 0x30)) return __LINE__;
    return 0;
}
int main()
{
    int a, b, r;
    if ((r = Run(&a, 3)) != 0) return Fail(r);
    if ((r = Run(&b, 0)) != 0) return Fail(r);
    if ((r = Run(&a, 0x01020304)) != 0) return Fail(r);
    std::printf("00712c20_TEST PASS\n");
    return 0;
}
