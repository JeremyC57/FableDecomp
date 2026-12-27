// Behaviour test for 0x009937B0: CASoundManager's deleting destructor -- the destructor, then the memory when bit 0 of the flags is set
// It links the row's own object. The functions that the row calls are stand-ins that note who was called and for which offset of the object;
// the expected values were read from the code of Fable.exe.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCELIST_CTOR
#define FABLE_RETAIL_CRESOURCELIST_SETRESOURCEUNLOADDELAY
#define FABLE_RETAIL_CRESOURCE_SET_MAXIMUM_PASS33
#define FABLE_RETAIL_C3DANIMATIONINFO_BUILD
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#define FABLE_RETAIL_SOUND_BANK_REGISTER_PASS32
#define FABLE_RETAIL_CASOUNDMANAGER_REGISTEREDBANKS
#define FABLE_RETAIL_CASOUNDMANAGER_ENABLEFLAGS
#define FABLE_RETAIL_CASOUNDMANAGER_SETTINGS
#define FABLE_RETAIL_CASOUNDMANAGER_SIZE40
#define FABLE_RETAIL_CASOUNDMANAGER_CTOR
#include "engine/CResourceBank.h"
#include "engine/CSoundManagerInit.h"
#include "engine/CASoundManager.h"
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
static void** g_table; static void __fastcall Look(void* bank) { CHECK(bank == g_blob); g_table = *(void***)g_obj; strcat(g_log, "Look "); }     // the bank of the counted pointer ends while the object still has the table of the row's destructor
// Stand-ins.
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { if (g_quiet) { if (this == g_whole) g_quiet = false; } else Log("CBaseClassNonCopyable::~CBaseClassNonCopyable", this); }
CCharString::~CCharString() { Log("CCharString::~CCharString", this); }
CASoundManager::CRegisteredBank::~CRegisteredBank() { Log("CASoundManager::CRegisteredBank::~CRegisteredBank", this); }
bool CASoundManager::CanAllocateEmitter() { Log("CASoundManager::CanAllocateEmitter", this); return false; }
bool CASoundManager::GetExclusiveMode() const { Log("CASoundManager::GetExclusiveMode", this); return false; }
void CASoundManager::SetExclusiveMode(bool) { Log("CASoundManager::SetExclusiveMode", this); }
void CASoundManager::SetHeadRelativePosition(C3DVector const &) { Log("CASoundManager::SetHeadRelativePosition", this); }
void CASoundManager::SetHeadroomBits(unsigned long) { Log("CASoundManager::SetHeadroomBits", this); }
void CASoundManager::Update() { Log("CASoundManager::Update", this); }

static const Slot g_slots[] = {                       // class table 0x0129A574 of Fable.exe
    { 3, 0, "CASoundManager::Update" },
    { 6, 0, "CASoundManager::CanAllocateEmitter" },
    { 12, 1, "CASoundManager::SetExclusiveMode" },
    { 13, 0, "CASoundManager::GetExclusiveMode" },
    { 52, 1, "CASoundManager::SetHeadRelativePosition" },
    { 53, 1, "CASoundManager::SetHeadroomBits" },
    { 0, 0, 0 } };
static void Test()
{
    char* memory = Memory(0); void* block[3] = { (void*)1, (void*)Look, g_blob }; At<void*>(memory, 0x28) = g_blob; At<void*>(memory, 0x2C) = malloc(12); memcpy(At<void*>(memory, 0x2C), block, 12);
    ((CASoundManager*)memory)->CASoundManager::~CASoundManager(); void** table = g_table; EXPECT("Look delete CBaseClassNonCopyable::~CBaseClassNonCopyable0 ");
    for (unsigned int flag = 0; flag < 2; ++flag) {
        memory = Memory(0); *(void***)memory = table; CHECK((((Any*)memory)->*SlotOf(table, 0))(flag) == memory);
        if (flag) EXPECT("CBaseClassNonCopyable::~CBaseClassNonCopyable0 delete "); else EXPECT("CBaseClassNonCopyable::~CBaseClassNonCopyable0 ");
    }
    memory = Memory(0); *(void***)memory = table; CheckTable(memory, g_slots);
}

int main()
{
    Test();
    printf(g_fails ? "009937b0_TEST FAIL\n" : "CLandscapeBackgroundPatch_009937b0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
