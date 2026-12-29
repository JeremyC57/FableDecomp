// Behaviour test for 0x00935530 CAIStateGroup_MinionFaceHero::Cleanup(), linked with the object of the row. The functions of
// CBaseIntelligentPointer are recorders: an empty local pointer is assigned to Hero (+0x14), the local is destroyed, then the frame of the world
// is read and stored at +0x1C; nothing else changes.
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
static char g_log[32]; static int g_n = 0;     // the order of the calls: C constructor, D destructor, G GetPItem, S SetPItem, F CWorld::GetFrame
static const void* g_ptr[32];                  // and the object of each
static void* const kNoItem = (void*)0x11111111;
static void Log(char what, const void* p) { if (g_n < 31) { g_log[g_n] = what; g_ptr[g_n++] = p; g_log[g_n] = 0; } }
static void Clear() { g_n = 0; g_log[0] = 0; }
CBaseIntelligentPointer::CBaseIntelligentPointer() { Log('C', this); Item = (CBaseObject*)kNoItem; }
CBaseIntelligentPointer::~CBaseIntelligentPointer() { Log('D', this); }
CBaseObject* CBaseIntelligentPointer::GetPItem() const { Log('G', this); return Item; }
void CBaseIntelligentPointer::SetPItem(CBaseObject* item) { Log('S', this); Item = item; }
static int Fail(int line) { std::printf("FAIL line %d log %s\n", line, g_log); return 1; }
class CWorld { public: static long __fastcall GetFrame(); };                // 0x0049D870
static long g_frame = 0;
long __fastcall CWorld::GetFrame() { Log('F', 0); return g_frame; }
class CAIStateGroup_MinionFaceHero { public: virtual void Cleanup(); };
static unsigned char body[0x30], before[0x30];
static bool Same(unsigned from, unsigned to) { return std::memcmp(body + from, before + from, to - from) == 0; }
static int Run(long frame)
{
    for (unsigned i = 0; i < sizeof body; ++i) body[i] = before[i] = (unsigned char)(i * 7 + 3);
    Clear(); g_frame = frame;
    ((CAIStateGroup_MinionFaceHero*)body)->CAIStateGroup_MinionFaceHero::Cleanup();
    if (std::strcmp(g_log, "CSGSDF") != 0) return __LINE__;
    if (g_ptr[0] >= body && g_ptr[0] < body + sizeof body) return __LINE__;
    if (g_ptr[1] != g_ptr[0] || g_ptr[2] != g_ptr[0] || g_ptr[3] != body + 0x14 || g_ptr[4] != g_ptr[0]) return __LINE__;
    if (*(void**)(body + 0x18) != 0 || *(long*)(body + 0x1C) != frame) return __LINE__;
    if (!Same(0, 0x18) || !Same(0x20, 0x30)) return __LINE__;
    return 0;
}
int main()
{
    int r;
    if ((r = Run(1234567)) != 0) return Fail(r);
    if ((r = Run(0)) != 0) return Fail(r);
    if ((r = Run(-1)) != 0) return Fail(r);
    std::printf("00935530_TEST PASS\n");
    return 0;
}
