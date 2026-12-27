// Behaviour test for 0x00AB7A70: CStaticFontBank::~CStaticFontBank() -- static font bank destructor: free every glyph bank's glyph array, release the font texture when the display manager is still up, then ~CFontBank (Name) and ~CBaseClassNonCopyable
// It links the row's own object. The functions that the row calls are stand-ins that note who was called and for which offset of the object;
// the expected values were read from the code of Fable.exe.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_CINITBASECLASS
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CSYSTEMMANAGER
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CFONTBANK
#define FABLE_RETAIL_CFONTBANK_BASE
#define FABLE_RETAIL_CFONTBANK_DTOR_INLINE
#define FABLE_RETAIL_CSTATICFONTBANK
#define FABLE_RETAIL_CSTATICFONTBANK_CTOR
#include "engine/CSystemManager.h"
#include "engine/CTexture.h"
#include "engine/CStaticFontBank.h"
#include "engine/CDateAndTime.h"

static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static unsigned char g_blob[0x400];
static char* g_obj; static char g_log[4096]; static const char* g_last; static bool g_quiet; static const void* g_whole;
static void Log(const char* what, const void* where)            // who ran, and for which offset of the object
{
    g_last = what; if (g_quiet) return;
    unsigned offset = (unsigned)((const char*)where - g_obj);
    if (offset < 0x400) sprintf(g_log + strlen(g_log), "%s%x ", what, offset); else sprintf(g_log + strlen(g_log), "%s- ", what);
}
// The stand-in of a constructor whose base classes noted themselves for the same place: their notes are taken out again.
static void Instead(const char* what, const void* where)
{
    static const char* const base[] = { "CBankFile::CBankFile", "CBaseClassNonCopyable::CBaseClassNonCopyable" }; char s[128];
    for (int i = 0; i < 2; ++i) { sprintf(s, "%s%x ", base[i], (unsigned)((const char*)where - g_obj)); size_t n = strlen(s), m = strlen(g_log); if (m >= n && strcmp(g_log + m - n, s) == 0) g_log[m - n] = 0; }
    Log(what, where);
}
static void Whole(const char* what, const void* where) { Log(what, where); if (!g_quiet) { g_quiet = true; g_whole = where; } }   // a destructor with base classes: they stay quiet up to the last one
template<class T> static T& At(void* p, int offset) { return *(T*)((char*)p + offset); }
void __cdecl operator delete(void* p) { if (!g_quiet) strcat(g_log, "delete "); if (p != g_obj) free(p); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static char* Memory(int fill) { static double block[0x400 / 8]; memset(block, fill, sizeof block); g_obj = (char*)block; g_log[0] = 0; g_quiet = false; return g_obj; }
class Any { };
static void __fastcall Release(void* data) { CHECK(data == g_blob); strcat(g_log, "Release "); }
static void* Info(long references) { void** p = (void**)malloc(12); p[0] = (void*)references; p[1] = (void*)Release; p[2] = g_blob; return p; }   // the count block of a counted pointer
// Calls one function of a class table with zeros for its arguments (the first one a place for a result).
static void CallSlot(void* object, int slot, int words)
{
    union { void* at; void (Any::*f0)(); void (Any::*f1)(void*); void (Any::*f2)(void*, int); void (Any::*f3)(void*, int, int); void (Any::*f4)(void*, int, int, int); void (Any::*f5)(void*, int, int, int, int); void (Any::*f6)(void*, int, int, int, int, int); void (Any::*f7)(void*, int, int, int, int, int, int); } u;
    u.at = (*(void***)object)[slot]; Any* any = (Any*)object; g_last = "";
    switch (words) {
    case 0: (any->*u.f0)(); break;
    case 1: (any->*u.f1)(g_blob); break;
    case 2: (any->*u.f2)(g_blob, 0); break;
    case 3: (any->*u.f3)(g_blob, 0, 0); break;
    case 4: (any->*u.f4)(g_blob, 0, 0, 0); break;
    case 5: (any->*u.f5)(g_blob, 0, 0, 0, 0); break;
    case 6: (any->*u.f6)(g_blob, 0, 0, 0, 0, 0); break;
    case 7: (any->*u.f7)(g_blob, 0, 0, 0, 0, 0, 0); break;
    }
}
struct Slot { int index; int words; const char* function; };
static void CheckTable(void* object, const Slot* slots)
{
    for (; slots->function; ++slots) { CallSlot(object, slots->index, slots->words); if (strcmp(g_last, slots->function)) { ++g_fails; printf("slot %d: %s, expected %s\n", slots->index, g_last, slots->function); } }
    g_log[0] = 0;
}
typedef void* (Any::*Deleting)(unsigned int);
static Deleting SlotOf(void** table, int slot) { union { void* at; Deleting call; } u; u.at = table[slot]; return u.call; }
static char g_big[0x2034]; static char* Big(int fill) { memset(g_big, fill, sizeof g_big); g_obj = g_big; g_log[0] = 0; g_quiet = false; return g_big; }
static void** g_table; static CSystemManager* g_system; static bool g_valid;
// Stand-ins.
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { if (g_quiet) { if (this == g_whole) g_quiet = false; } else Log("CBaseClassNonCopyable::~CBaseClassNonCopyable", this); }
CCharString::~CCharString() { Log("CCharString::~CCharString", this); }
void __cdecl operator delete[](void* p) { g_table = *(void***)g_obj; strcat(g_log, "delete[] "); free(p); }
CSystemManager* __fastcall GFGetSystemManager() { return g_system; }
float CStaticFontBank::GetFontMaxHeight() const { Log("CStaticFontBank::GetFontMaxHeight", this); return 0.0f; }
C2DExtentsF CStaticFontBank::GetStringExtents(unsigned short const *, bool) const { Log("CStaticFontBank::GetStringExtents", this); return *(const C2DExtentsF*)g_blob; }
bool CInitBaseClass::IsValid() const { return g_valid; }
bool CFontBank::Preload(CWideString const &, bool) const { Log("CFontBank::Preload", this); return false; }
void CStaticFontBank::PrepareToRender(bool) const { Log("CStaticFontBank::PrepareToRender", this); }
void CStaticFontBank::Render(CWideString const &, C3DVector const &, float, CRGBColour const &, unsigned long, CTexture const *) const { Log("CStaticFontBank::Render", this); }
void CTexture::Uninitialise() { Log("CTexture::Uninitialise", this); }

static const Slot g_slots[] = {                       // class table 0x0129EAD4 of Fable.exe
    { 1, 3, "CStaticFontBank::GetStringExtents" },
    { 2, 0, "CStaticFontBank::GetFontMaxHeight" },
    { 3, 1, "CStaticFontBank::PrepareToRender" },
    { 4, 2, "CFontBank::Preload" },
    { 5, 6, "CStaticFontBank::Render" },
    { 0, 0, 0 } };
static void Test()
{
    for (int run = 0; run < 5; ++run) {                                           // 0x00AB7A70 with everything there, then without the texture, the display manager, the valid flag, the system manager
        char* memory = Big(0); static void* manager[0x180 / 4]; memset(manager, 0, sizeof manager); if (run != 2) manager[0x60 / 4] = g_blob;
        g_system = run == 4 ? 0 : (CSystemManager*)manager; g_valid = run != 3; void* texture = run == 1 ? 0 : malloc(16); At<void*>(memory, 0x2030) = texture;
        for (int i = 0; i < 1024; i += 1023) At<void*>(memory, 0x34 + 8 * i) = malloc(24);
        ((CStaticFontBank*)memory)->CStaticFontBank::~CStaticFontBank();
        if (run == 0) EXPECT("delete[] delete[] CTexture::Uninitialise- delete CCharString::~CCharString8 CBaseClassNonCopyable::~CBaseClassNonCopyable0 ");
        else EXPECT("delete[] delete[] CCharString::~CCharString8 CBaseClassNonCopyable::~CBaseClassNonCopyable0 ");
        CHECK(At<void*>(memory, 0x2030) == (run < 2 ? 0 : texture)); for (int i = 0; i < 1024; ++i) CHECK(At<void*>(memory, 0x34 + 8 * i) == 0);
    }
    CHECK(g_table != 0); g_system = 0;                                            // the class table, as it stood while the arrays were deleted
    for (unsigned int flag = 0; flag < 2; ++flag) {                               // 0x00AB9990
        char* memory = Big(0); *(void***)memory = g_table; CHECK((((Any*)memory)->*SlotOf(g_table, 0))(flag) == memory);
        if (flag) EXPECT("CCharString::~CCharString8 CBaseClassNonCopyable::~CBaseClassNonCopyable0 delete "); else EXPECT("CCharString::~CCharString8 CBaseClassNonCopyable::~CBaseClassNonCopyable0 ");
    }
    *(void***)g_big = g_table; CheckTable(g_big, g_slots);
}

int main()
{
    Test();
    printf(g_fails ? "00ab7a70_TEST FAIL\n" : "00ab7a70_TEST PASS\n");
    return g_fails ? 1 : 0;
}
