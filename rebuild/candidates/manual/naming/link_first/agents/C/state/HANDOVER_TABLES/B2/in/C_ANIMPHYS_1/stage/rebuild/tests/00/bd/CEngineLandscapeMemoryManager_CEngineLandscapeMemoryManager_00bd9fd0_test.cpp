// Behaviour test for 0x00BD9FD0: CEngineLandscapeMemoryManager::CEngineLandscapeMemoryManager(const CEngineMemoryInit& init) -- construct the landscape memory manager: its two base subobjects, the three-deep texture / vertex-buffer / index-buffer disposal lists (each STLport list with a self-linked sentinel), and cleared defragment, allocation and delayed-destruction state
// It links the row's own object. The functions that the row calls are stand-ins that note who was called and for which offset of the object;
// the expected values were read from the code of Fable.exe.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#include "rebuild_abi.h"
#define FABLE_RETAIL_CMOVABLERESOURCE
#include "engine/CMovableResource.h"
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
    union { void* at; void (Any::*f0)(); void (Any::*f1)(void*); void (Any::*f2)(void*, int); void (Any::*f3)(void*, int, int); void (Any::*f4)(void*, int, int, int); void (Any::*f5)(void*, int, int, int, int); void (Any::*f7)(void*, int, int, int, int, int, int); } u;
    u.at = (*(void***)object)[slot]; Any* any = (Any*)object; g_last = "";
    switch (words) {
    case 0: (any->*u.f0)(); break;
    case 1: (any->*u.f1)(g_blob); break;
    case 2: (any->*u.f2)(g_blob, 0); break;
    case 3: (any->*u.f3)(g_blob, 0, 0); break;
    case 4: (any->*u.f4)(g_blob, 0, 0, 0); break;
    case 5: (any->*u.f5)(g_blob, 0, 0, 0, 0); break;
    case 7: (any->*u.f7)(g_blob, 0, 0, 0, 0, 0, 0); break;
    }
}
struct Slot { int index; int words; const char* function; };
static void CheckTable(void* object, const Slot* slots)
{
    for (; slots->function; ++slots) { CallSlot(object, slots->index, slots->words); if (strcmp(g_last, slots->function)) { ++g_fails; printf("slot %d: %s, expected %s\n", slots->index, g_last, slots->function); } }
    g_log[0] = 0;
}
class CEngineMemoryInit;
class CFailedAllocationHandler { public: virtual ~CFailedAllocationHandler() { } virtual bool HandleFailedAllocation(unsigned long size) = 0; };
class CEngineLandscapeMemoryManager : public CFailedAllocationHandler, public CMovableResource {        // the functions as in the row; the members only as room
public: CEngineLandscapeMemoryManager(const CEngineMemoryInit&); virtual ~CEngineLandscapeMemoryManager(); char Members[0x3c];
private: virtual bool HandleFailedAllocation(unsigned long); virtual void RelocateData(long, void*, void*, long); virtual bool CanRelocateData(long) const; };
// Stand-ins.
CEngineLandscapeMemoryManager::~CEngineLandscapeMemoryManager() { }
bool CEngineLandscapeMemoryManager::CanRelocateData(long) const { Log("CEngineLandscapeMemoryManager::CanRelocateData", this); return false; }
bool CMovableResource::CanRelocateData(long) const { Log("CMovableResource::CanRelocateData", this); return false; }
bool CEngineLandscapeMemoryManager::HandleFailedAllocation(unsigned long) { Log("CEngineLandscapeMemoryManager::HandleFailedAllocation", this); return false; }
void CEngineLandscapeMemoryManager::RelocateData(long, void *, void *, long) { Log("CEngineLandscapeMemoryManager::RelocateData", this); }
unsigned long CMovableResource::Verify() const { Log("CMovableResource::Verify", this); return 0; }

static const Slot g_failed[] = {                       // class table 0x012A7CBC of Fable.exe
    { 1, 1, "CEngineLandscapeMemoryManager::HandleFailedAllocation" },
    { 0, 0, 0 } };
static const Slot g_movable[] = {                       // class table 0x012A7CA8 of Fable.exe
    { 1, 4, "CEngineLandscapeMemoryManager::RelocateData" },
    { 2, 1, "CEngineLandscapeMemoryManager::CanRelocateData" },
    { 3, 0, "CMovableResource::Verify" },
    { 0, 0, 0 } };
static void Test()
{
    char* memory = Memory(0xAB); int i; new (memory) CEngineLandscapeMemoryManager(*(const CEngineMemoryInit*)g_blob); EXPECT("");
    for (i = 0x10; i < 0x34; i += 4) { void** head = At<void**>(memory, i); CHECK(head && head[0] == head && head[1] == head); for (int j = 0x10; j < i; j += 4) CHECK(At<void**>(memory, j) != head); }   // nine empty lists
    CHECK(At<long>(memory, 0x34) == 0 && !memory[0x38] && !memory[0x39] && At<long>(memory, 0x3c) == 0 && !memory[0x40]);
    CHECK(At<unsigned long>(memory, 8) == 0xABABABAB && At<unsigned long>(memory, 0xc) == 0xABABABAB);      // the two pools are set elsewhere
    CheckTable(memory, g_failed); CheckTable(memory + 4, g_movable);
}

int main()
{
    Test();
    printf(g_fails ? "00bd9fd0_TEST FAIL\n" : "00bd9fd0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
