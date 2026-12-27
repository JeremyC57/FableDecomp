// Behaviour test for 0x00A4EE10: C3DAnimation2::C3DAnimation2() -- an empty animation without data, with a memory pool of its own (256 blocks, 4096 bytes)
// It links the row's own object. The functions that the row calls are stand-ins that note who was called and for which offset of the object;
// the expected values were read from the code of Fable.exe.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL
#define FABLE_RETAIL_CMOVABLERESOURCEMEMORYPOOL
#define FABLE_RETAIL_CMOVABLERESOURCEMEMORYPOOL_FREERESOURCE
#define FABLE_RETAIL_CSIMPLEMEMORYPOOL
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DANIMATION2
#define FABLE_RETAIL_C3DANIMATION2_INSTANCELIST
#define FABLE_RETAIL_C3DANIMATIONSTATS_MOVEMENTVECTOR
#define FABLE_RETAIL_C3DANIMATIONSTATS_TIMINGEVENTS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CBaseObject.h"
#include "engine/CIntelligentPointer.h"
#include "engine/C3DAnimation2.h"
#include "engine/CSimpleMemoryPool.h"
#include "engine/CMovableResourceMemoryPool.h"
#include "engine/CDateAndTime.h"
#include "engine/CQuaternion.h"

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
static void Note(const char* s) { if (!g_quiet) strcat(g_log, s); }
static void* g_pool;
struct Pool { void* Gone(unsigned int flag) { sprintf(g_log + strlen(g_log), "PoolGone:%u ", flag); return this; } };
static void* (Pool::*g_poolGone)(unsigned int) = &Pool::Gone;
// Stand-ins.
C3DAnimationStats::C3DAnimationStats() { Note("NewStats "); }
CBaseClass::CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { }
CBaseObject::CBaseObject() { }
CCharString::CCharString() : PStringData(0) { }
CSimpleMemoryPool::CSimpleMemoryPool(unsigned long blocks, unsigned long size) { CHECK(blocks == 256 && size == 4096); g_pool = this; Note("Pool "); }
C3DAnimation2::~C3DAnimation2() { Whole("Animation", this); }
C3DAnimationStats::~C3DAnimationStats() { Note("Stats "); }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { if (g_quiet) { if (this == g_whole) g_quiet = false; } else Log("CBaseClassNonCopyable::~CBaseClassNonCopyable", this); }
CBaseObject::~CBaseObject() { }
CCharString::~CCharString() { }
bool C3DAnimation2::CanRelocateData(long) const { Log("C3DAnimation2::CanRelocateData", this); return false; }
bool CMovableResource::CanRelocateData(long) const { Log("CMovableResource::CanRelocateData", this); return false; }
void CSimpleMemoryPool::ClearMemoryBlocks() { Log("CSimpleMemoryPool::ClearMemoryBlocks", this); }
void CMovableResourceMemoryPool::FreeResource(long) { }
void C3DAnimation2::GetDeltaMovement(CMatrix3x4 &, float, float) const { Log("C3DAnimation2::GetDeltaMovement", this); }
C3DVector C3DAnimation2::GetMovementAtTime(float) const { Log("C3DAnimation2::GetMovementAtTime", this); return *(const C3DVector*)g_blob; }
C3DVector C3DAnimation2::GetMovementOffsetAtTime(float) const { Log("C3DAnimation2::GetMovementOffsetAtTime", this); return *(const C3DVector*)g_blob; }
CQuaternion C3DAnimation2::GetRotationAtTime(float) const { Log("C3DAnimation2::GetRotationAtTime", this); return *(const CQuaternion*)g_blob; }
bool C3DAnimation2::HasRotation() const { Log("C3DAnimation2::HasRotation", this); return false; }
void C3DAnimation2::RelocateData(long, void *, void *, long) { Log("C3DAnimation2::RelocateData", this); }
void CBaseObject::Validate() const { Log("CBaseObject::Validate", this); }
unsigned long CMovableResource::Verify() const { Log("CMovableResource::Verify", this); return 0; }

static const Slot g_stats[] = {                       // class table 0x0129D548 of Fable.exe
    { 1, 0, "CBaseObject::Validate" },
    { 2, 2, "C3DAnimation2::GetMovementOffsetAtTime" },
    { 3, 2, "C3DAnimation2::GetMovementAtTime" },
    { 4, 0, "C3DAnimation2::HasRotation" },
    { 5, 2, "C3DAnimation2::GetRotationAtTime" },
    { 6, 3, "C3DAnimation2::GetDeltaMovement" },
    { 0, 0, 0 } };
static const Slot g_resource[] = {                       // class table 0x0129D534 of Fable.exe
    { 1, 4, "C3DAnimation2::RelocateData" },
    { 2, 1, "C3DAnimation2::CanRelocateData" },
    { 3, 0, "CMovableResource::Verify" },
    { 0, 0, 0 } };
static void Test()
{
    char* memory = Memory(0xAB); int i; new (memory) C3DAnimation2;
    EXPECT("NewStats Pool "); CHECK(At<void*>(memory, 0x30) == g_pool); long* info = At<long*>(memory, 0x34); CHECK(info && info[0] == 1 && (void*)info[2] == g_pool);
    CHECK(At<long>(memory, 0x38) == 0 && At<long>(memory, 0x3c) == -1 && At<long>(memory, 8) == 0 && At<float>(memory, 0x50) == 0);
    static void* poolTable[1] = { *(void**)&g_poolGone }; void* pool[1] = { poolTable }; ((void (__fastcall*)(void*))info[1])(pool); EXPECT("PoolGone:1 ");   // the last owner ends the pool with its slot 0
    ((void (__fastcall*)(void*))info[1])(0); EXPECT("");
    for (i = 0x40; i < 0x74; i += 4) CHECK(At<long>(memory, i) == 0); CHECK(!At<bool>(memory, 0x74));
    void** head = At<void**>(memory, 0x78); CHECK(head && head[0] == head && head[1] == head); CHECK(At<unsigned long>(memory, 0x7c) == 0xABABABAB);
    CheckTable(memory, g_stats); CheckTable(memory + 0x2c, g_resource);
}

int main()
{
    Test();
    printf(g_fails ? "00a4ee10_TEST FAIL\n" : "00a4ee10_TEST PASS\n");
    return g_fails ? 1 : 0;
}
