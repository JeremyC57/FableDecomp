// Behaviour test for 0x00A0A920: CSystemFont's deleting destructor -- the destructor of the base class, then the memory when bit 0 of the flags is set
// It links the row's own object. The functions that the row calls are stand-ins that note who was called and for which offset of the object;
// the expected values were read from the code of Fable.exe.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_CINITBASECLASS
#define FABLE_RETAIL_CINITBASECLASS_VALIDATE
#include "engine/CBaseClassNonCopyable.h"
#include "engine/CInitBaseClass.h"
class CDisplayManager; class CSystemFont : public CInitBaseClass { public: void Uninitialise(); };
class CRenderStateManager { public: CRenderStateManager(unsigned long); virtual ~CRenderStateManager(); };
class CRenderManagerCore : public CRenderStateManager { public: CRenderManagerCore(CDisplayManager&, unsigned long); virtual ~CRenderManagerCore(); };   // the class of the font's owner, whose constructor makes the font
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
typedef void* (Any::*Deleting)(unsigned int);
static Deleting SlotOf(void** table, int slot) { union { void* at; Deleting call; } u; u.at = table[slot]; return u.call; }
static char g_big[0x4000]; static char* Big(int fill) { memset(g_big, fill, sizeof g_big); g_obj = g_big; g_log[0] = 0; g_quiet = false; return g_big; }
// Stand-ins.
CBaseClass::CBaseClass() { }
CInitBaseClass::CInitBaseClass() { Log("CInitBaseClass::CInitBaseClass", this); }
CRenderStateManager::CRenderStateManager(unsigned long) { Log("CRenderStateManager::CRenderStateManager", this); }
CBaseClass::~CBaseClass() { }
CInitBaseClass::~CInitBaseClass() { Log("CInitBaseClass::~CInitBaseClass", this); }
CRenderStateManager::~CRenderStateManager() { Log("CRenderStateManager::~CRenderStateManager", this); }
bool CInitBaseClass::IsValid() const { Log("CInitBaseClass::IsValid", this); return false; }
void CSystemFont::Uninitialise() { Log("CSystemFont::Uninitialise", this); }
void CInitBaseClass::Validate() const { Log("CInitBaseClass::Validate", this); }

static void Test()
{
    char* memory = Big(0xAB); new (memory) CRenderManagerCore(*(CDisplayManager*)g_blob, 7); char* font = memory + 0x3A4C; CHECK(strstr(g_log, "CInitBaseClass::CInitBaseClass- ") != 0);
    void** table = *(void***)font; g_obj = font; g_log[0] = 0; CallSlot(font, 1, 0); CHECK(strcmp(g_last, "CInitBaseClass::Validate") == 0); g_log[0] = 0;       // class table 0x0129C998
    for (unsigned int flag = 0; flag < 2; ++flag) {
        *(void***)font = table; CHECK((((Any*)font)->*SlotOf(table, 0))(flag) == font); if (flag) EXPECT("CInitBaseClass::~CInitBaseClass0 delete "); else EXPECT("CInitBaseClass::~CInitBaseClass0 ");
    }
}

int main()
{
    Test();
    printf(g_fails ? "00a0a920_TEST FAIL\n" : "CLandscapeBackgroundPatch_00a0a920_TEST PASS\n");
    return g_fails ? 1 : 0;
}
