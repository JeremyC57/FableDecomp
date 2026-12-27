// Behaviour test for 0x00A47110: CNavigatorBase::CNavigatorBase(CNavigatorManager& manager, unsigned long type, const CNavigatorExternalInterface& iface) -- registers the navigator with its manager, copies the interface and makes the steering agent for it
// It links the row's own object. The functions that the row calls are stand-ins that note who was called and for which offset of the object;
// the expected values were read from the code of Fable.exe.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_CNAVIGATORBASE
#define FABLE_RETAIL_VT_CNAVIGATORMANAGER
#define FABLE_RETAIL_CSBIAGENTS_PROCESS_PASS28
#define FABLE_RETAIL_CCLASS_CTOR
#define FABLE_RETAIL_CNAVIGATORBASE_HEIGHTTHEMES
#include "rebuild_abi.h"
#include "engine/CNavigatorManager.h"
#include "engine/CNavigatorExternalInterface.h"
#include "engine/CSteeringAgent.h"
#include "engine/CNavigatorBase.h"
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
static bool g_noMemory; static void* g_new;                                    // operator new: says the size; memory with every bit set, or none
void* __cdecl operator new(size_t size) { sprintf(g_log + strlen(g_log), "new%x ", (unsigned)size); return g_new = g_noMemory ? 0 : memset(malloc(size), 0xFF, size); }
static char* g_manager; static void* g_face;
static void* __fastcall CloneStandIn(void* face) { CHECK(face == g_face); strcat(g_log, "Clone "); return g_blob; }           // slot 24 of the interface
// Stand-ins.
CBaseClass::CBaseClass() { }
CBaseObject::CBaseObject() { }
CClass::CClass(CClassFactory& factory, unsigned long type, bool reg) { CHECK((char*)this == g_obj && (char*)&factory == g_manager && type == 0x1234 && reg); strcat(g_log, "Class "); }
CSteeringAgent::CSteeringAgent(const CNavigatorExternalInterface* face, bool flag) { CHECK(this == g_new && (void*)face == g_blob && !flag); strcat(g_log, "Agent "); }
CBaseClass::~CBaseClass() { }
CBaseObject::~CBaseObject() { Log("CBaseObject::~CBaseObject", this); }
CNavigatorBase::~CNavigatorBase() { Log("CNavigatorBase::~CNavigatorBase", this); }
void CNavigatorBase::CalculateNavigableWidthOfLine(C3DVector const &, C3DVector const &, float &, float &) { Log("CNavigatorBase::CalculateNavigableWidthOfLine", this); }
void CNavigatorBase::CreateLineList(std::vector<C3DVector, std::allocator<C3DVector> > &) { Log("CNavigatorBase::CreateLineList", this); }
CANavQuadTreeNode const * CNavigatorBase::GetNextNeighbour(CANavQuadTreeNode const &, CANavQuadTreeNode const *, C2DVector const &) { Log("CNavigatorBase::GetNextNeighbour", this); return 0; }
void CNavigatorBase::Interrupt() { Log("CNavigatorBase::Interrupt", this); }
void CClass::Save(CCharString &) { Log("CClass::Save", this); }
void CBaseObject::Validate() const { Log("CBaseObject::Validate", this); }

static const Slot g_slots[] = {                       // class table 0x0129D4A4 of Fable.exe
    { 1, 0, "CBaseObject::Validate" },
    { 2, 1, "CClass::Save" },
    { 16, 3, "CNavigatorBase::GetNextNeighbour" },
    { 17, 1, "CNavigatorBase::CreateLineList" },
    { 18, 0, "CNavigatorBase::Interrupt" },
    { 19, 4, "CNavigatorBase::CalculateNavigableWidthOfLine" },
    { 0, 0, 0 } };
static void Test()
{
    void* table[25]; for (int i = 0; i < 25; ++i) table[i] = 0; table[24] = (void*)CloneStandIn; void* face[2] = { table, 0 };
    for (int run = 0; run < 2; ++run) {                                           // with and without memory for the steering agent
        char* memory = Memory(0xAB); g_noMemory = run == 1; g_manager = (char*)calloc(1, 0x40); g_face = face;
        ((CNavigatorBase*)memory)->CNavigatorBase::CNavigatorBase(*(CNavigatorManager*)g_manager, 0x1234, *(const CNavigatorExternalInterface*)face);
        if (run) EXPECT("Class Clone new68 "); else EXPECT("Class Clone new68 Agent ");
        CHECK(At<void*>(memory, 0x14) == g_blob && At<unsigned char>(memory, 0x18) == 0 && At<unsigned char>(memory, 0x19) == 0 && At<unsigned char>(memory, 0x1A) == 0xAB && At<void*>(memory, 0x1C) == g_manager && At<void*>(memory, 0x20) == g_new && (g_new != 0) == !run && At<int>(memory, 0x24) == (int)0xABABABAB);
        if (!run) CheckTable(memory, g_slots);
    }
}

int main()
{
    Test();
    printf(g_fails ? "00a47110_TEST FAIL\n" : "00a47110_TEST PASS\n");
    return g_fails ? 1 : 0;
}
