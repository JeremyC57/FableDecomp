// Behaviour test for 0x00A673B0: CMouse::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: ~CMouse, then operator
// It links the row's own object. The functions that the row calls are stand-ins that note who was called and for which offset of the object;
// the expected values were read from the code of Fable.exe..
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#include "engine/CBaseClassNonCopyable.h"
class CInputManager; class CInputEvent { public: CInputEvent(); int Number; char Body[0x30]; };
class CMouse : public CBaseClassNonCopyable { public: CMouse(CInputManager&, bool); virtual ~CMouse(); virtual void SetHasInputFocus(bool); char Body[0x3410]; };   // as engine/CMouse.h, without its pure functions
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
extern "C" int __cdecl _purecall();
typedef void* (Any::*Deleting)(unsigned int);
static Deleting SlotOf(void** table, int slot) { union { void* at; Deleting call; } u; u.at = table[slot]; return u.call; }
static int g_built; static char* MouseMemory() { static double block[0x3420 / 8]; memset(block, 0xAB, sizeof block); g_obj = (char*)block; g_log[0] = 0; return g_obj; }
// Stand-ins.
CBaseClass::CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { Log("CBaseClassNonCopyable::CBaseClassNonCopyable", this); }
CInputEvent::CInputEvent() { Number = g_built++; }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { if (g_quiet) { if (this == g_whole) g_quiet = false; } else Log("CBaseClassNonCopyable::~CBaseClassNonCopyable", this); }
CMouse::~CMouse() { Log("~CMouse", this); }
void CMouse::SetHasInputFocus(bool) { Log("CMouse::SetHasInputFocus", this); }

static void Test()
{
    char* memory = MouseMemory(); new (memory) CMouse(*(CInputManager*)g_blob, true); EXPECT("CBaseClassNonCopyable::CBaseClassNonCopyable0 ");   // 0x00A66F20
    CHECK(g_built == 256); for (int i = 0; i < 256; ++i) CHECK(At<int>(memory, 4 + i * 0x34) == i && At<int>(memory, 8 + i * 0x34) == (int)0xABABABAB);
    CHECK(At<int>(memory, 0x3404) == 0 && At<int>(memory, 0x3408) == 0 && At<void*>(memory, 0x3410) == g_blob);
    void** node = At<void**>(memory, 0x340C); CHECK(node && node[0] == node && node[1] == node);       // the empty list
    void** table = *(void***)memory; g_last = "";
    for (int i = 1; i < 18; ++i) if (i != 14) CHECK(table[i] == (void*)_purecall);
    union { void* at; void (Any::*call)(bool); } focus; focus.at = table[14]; (((Any*)memory)->*focus.call)(true); CHECK(strcmp(g_last, "CMouse::SetHasInputFocus") == 0); g_log[0] = 0;
    for (unsigned int flag = 0; flag < 2; ++flag) { CHECK((((Any*)memory)->*SlotOf(table, 0))(flag) == memory); if (flag) EXPECT("~CMouse0 CBaseClassNonCopyable::~CBaseClassNonCopyable0 delete "); else EXPECT("~CMouse0 CBaseClassNonCopyable::~CBaseClassNonCopyable0 "); }   // 0x00A673B0
}

int main()
{
    Test();
    printf(g_fails ? "00a673b0_TEST FAIL\n" : "PASS_00a673b0\n");
    return g_fails ? 1 : 0;
}
