// Behaviour test for 0x00A4EEC0: C3DAnimation2::~C3DAnimation2() -- gives the animation's memory back to the pool, then the instance list, the counted pointers and both base classes end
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
typedef void* (Any::*Deleting)(unsigned int);
static Deleting SlotOf(void** table, int slot) { union { void* at; Deleting call; } u; u.at = table[slot]; return u.call; }
static void** g_first; static void** g_second; static void* g_pool;
// Stand-ins.
C3DAnimationStats::C3DAnimationStats() { Note("NewStats "); }
CBaseClass::CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { }
CBaseObject::CBaseObject() { }
CCharString::CCharString() : PStringData(0) { }
CSimpleMemoryPool::CSimpleMemoryPool(unsigned long blocks, unsigned long size) { CHECK(blocks == 256 && size == 4096); g_pool = this; Note("Pool "); }
C3DAnimationStats::~C3DAnimationStats() { Note("Stats "); }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { if (g_quiet) { if (this == g_whole) g_quiet = false; } else Log("CBaseClassNonCopyable::~CBaseClassNonCopyable", this); }
CBaseObject::~CBaseObject() { }
CCharString::~CCharString() { }
bool C3DAnimation2::CanRelocateData(long) const { Log("C3DAnimation2::CanRelocateData", this); return false; }
bool CMovableResource::CanRelocateData(long) const { Log("CMovableResource::CanRelocateData", this); return false; }
void CSimpleMemoryPool::ClearMemoryBlocks() { Log("CSimpleMemoryPool::ClearMemoryBlocks", this); }
void CMovableResourceMemoryPool::FreeResource(long handle) { CHECK((void*)this == (void*)(g_blob + 0x200)); g_first = *(void***)g_obj; g_second = *(void***)(g_obj + 0x2c); char s[24]; sprintf(s, "Free%ld ", handle); Note(s); }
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
struct Item { void** table; void* data; void Gone(unsigned int flag) { CHECK(flag == 0); strcat(g_log, "Item "); } };   // an entry of the instance list
static void* g_itemTable[1];
static char* Animation(bool pool, long handle, int owners, int items)
{
    char* memory = Memory(0); if (pool) At<void*>(memory, 0x38) = g_blob + 0x200; At<long>(memory, 0x3c) = handle;
    if (owners) for (int i = 0x30; i <= 0x48; i += i == 0x30 ? 0x10 : 8) { At<void*>(memory, i) = g_blob; At<void*>(memory, i + 4) = Info(owners); }
    void** head = (void**)malloc(16); head[0] = head[1] = head; At<void*>(memory, 0x78) = head;
    for (; items; --items) { void** node = (void**)malloc(16); Item* item = (Item*)(node + 2); item->table = g_itemTable; node[0] = head; node[1] = head[1]; ((void**)head[1])[0] = node; head[1] = node; }
    return memory;
}
static void Test()
{
    union { void* at; void (Item::*call)(unsigned int); } u; u.call = &Item::Gone; g_itemTable[0] = u.at;
    char* memory = Animation(false, -1, 0, 0); ((C3DAnimation2*)memory)->C3DAnimation2::~C3DAnimation2(); EXPECT("Stats ");                       // 0x00A4EEC0
    memory = Animation(true, -1, 0, 0); ((C3DAnimation2*)memory)->C3DAnimation2::~C3DAnimation2(); EXPECT("Stats ");
    memory = Animation(false, 5, 0, 0); ((C3DAnimation2*)memory)->C3DAnimation2::~C3DAnimation2(); EXPECT("Stats ");
    memory = Animation(true, 5, 2, 0); ((C3DAnimation2*)memory)->C3DAnimation2::~C3DAnimation2(); EXPECT("Free5 Stats ");                         // others still own the three parts
    memory = Animation(true, 5, 1, 2); ((C3DAnimation2*)memory)->C3DAnimation2::~C3DAnimation2(); EXPECT("Free5 Item Item Release delete Release delete Release delete Stats ");
    CHECK(At<void*>(memory, 0x30) == 0 && At<void*>(memory, 0x40) == 0 && At<void*>(memory, 0x48) == 0);
    // 0x00A55400: slot 0 of the second class table gets a pointer to the part at +0x2C and ends the whole animation.
     void** second = g_second; CHECK(second != 0);
    for (unsigned int flag = 0; second && flag < 2; ++flag) {
        memory = Animation(true, 7, 0, 0); *(void***)memory = g_first; *(void***)(memory + 0x2c) = second;
        CHECK((((Any*)(memory + 0x2c))->*SlotOf(second, 0))(flag) == memory); if (flag) EXPECT("Free7 Stats delete "); else EXPECT("Free7 Stats ");
    }
    *(void***)Memory(0) = g_first; CheckTable(g_obj, g_stats); *(void***)Memory(0) = second; CheckTable(g_obj, g_resource);
}

int main()
{
    Test();
    printf(g_fails ? "00a4eec0_TEST FAIL\n" : "00a4eec0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
