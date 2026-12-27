// Behaviour test for 0x00A6DA40: CPhysicsMesh::CPhysicsMesh(const C3DMeshFile& file, CMovableResourceMemoryPool* pool) -- build a physics mesh from a mesh file: empty helper/dummy maps, face/point/navigation arrays and containment maps, cleared bounding sphere and segment tree, one reference; then read the mesh, helper and containment data and derive the navigation, bounding, segmentation and centre-of-gravity information
// It links the row's own object. The functions that the row calls are stand-ins that note who was called and for which offset of the object;
// the expected values were read from the code of Fable.exe.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#include "rebuild_abi.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#include "engine/CIVCountedPointeeBase.h"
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
typedef void* (Any::*Deleting)(unsigned int);
static Deleting SlotOf(void** table, int slot) { union { void* at; Deleting call; } u; u.at = table[slot]; return u.call; }
class C3DMeshFile; class CMovableResourceMemoryPool;
class CPhysicsMesh : public CIVCountedPointeeBase { public: CPhysicsMesh(const C3DMeshFile& file, CMovableResourceMemoryPool* pool); virtual ~CPhysicsMesh();
private: void GetMeshDataFromFileData(const C3DMeshFile&); void GetHelperDataFromFileData(const C3DMeshFile&); void CalculateNavigationLineInfo(); void CalculateBoundingInfo(); void CalculateCentreOfGravity(); void GetContainmentDataFromFileData(const C3DMeshFile&); };
class C3DTriangle2; class C3DVector; template<class T> class CArray;
class CIPhysicsFacesSegmentBase { public: static const CIPhysicsFacesSegmentBase* __fastcall Create(const CArray<C3DTriangle2>& faces, const CArray<C3DVector>& points); };
static int g_count; static void* g_file; static void* g_root;
static void Step(const char* s, void* mesh, const void* file) { CHECK((char*)mesh == g_obj && (!file || file == g_file)); strcat(g_log, s); }
// Stand-ins.
CPhysicsMesh::~CPhysicsMesh() { Whole("Mesh", this); g_quiet = false; }
void CPhysicsMesh::CalculateBoundingInfo() { Step("Bounds ", this, 0); }
void CPhysicsMesh::CalculateCentreOfGravity() { Step("Centre ", this, 0); }
void CPhysicsMesh::CalculateNavigationLineInfo() { Step("Lines ", this, 0); }
const CIPhysicsFacesSegmentBase* __fastcall CIPhysicsFacesSegmentBase::Create(const CArray<C3DTriangle2>& faces, const CArray<C3DVector>& points) { CHECK((char*)&faces == g_obj + 0x30 && (char*)&points == g_obj + 0x3c); strcat(g_log, "Create "); return (const CIPhysicsFacesSegmentBase*)g_root; }
void CIVCountedPointeeBase::Delete() const { Log("CIVCountedPointeeBase::Delete", this); }
template<class T> class CCountedPointer { public: static void __fastcall DeleteData(void*); };
template<> void __fastcall CCountedPointer<const CIPhysicsFacesSegmentBase>::DeleteData(void* data) { CHECK(data == g_root); }
void CPhysicsMesh::GetContainmentDataFromFileData(const C3DMeshFile& file) { Step("Containment ", this, &file); }
void CPhysicsMesh::GetHelperDataFromFileData(const C3DMeshFile& file) { Step("Helpers ", this, &file); }
void CPhysicsMesh::GetMeshDataFromFileData(const C3DMeshFile& file)
{
    Step("Mesh ", this, &file); CHECK(At<void*>(this, 0xbc) == (void*)(g_blob + 8) && At<long>(this, 8) == 1 && !At<bool>(this, 0xc)); static char faces[6 * 100]; At<char*>(this, 0x30) = faces; At<char*>(this, 0x34) = faces + 6 * g_count;
}

static const Slot g_table0[] = {                       // class table 0x0129DC68 of Fable.exe
    { 1, 0, "CIVCountedPointeeBase::Delete" },
    { 0, 0, 0 } };
static void Test()
{
    g_file = g_blob + 4; g_root = g_blob + 0x40; void** table = 0;
    static const int counts[3] = { 0, 60, 61 };                                  // up to 60 faces stay without a tree of segments
    for (int run = 0; run < 3; ++run) {
        g_count = counts[run]; char* memory = Memory(0xAB); new (memory) CPhysicsMesh(*(const C3DMeshFile*)g_file, (CMovableResourceMemoryPool*)(g_blob + 8));
        if (run == 2) EXPECT("Mesh Helpers Lines Bounds Create Centre Containment "); else EXPECT("Mesh Helpers Lines Bounds Centre Containment ");
        int i; for (i = 0x10; i < 0x74; i += 4) if (i != 0x1c && i != 0x2c && i != 0x60 && i != 0x70 && (i < 0x30 || i > 0x34)) CHECK(At<long>(memory, i) == 0);
        for (i = 0x74; i < 0x84; i += 4) CHECK(At<long>(memory, i) == 0);
        CHECK(!memory[0x1d] && !memory[0x2d] && !memory[0x61] && !memory[0x71] && At<long>(memory, 4) == 1);
        long* info = At<long*>(memory, 0xb8); CHECK(At<void*>(memory, 0xb4) == (run == 2 ? g_root : 0)); if (run == 2) CHECK(info && info[0] == 1 && (void*)info[2] == g_root); else CHECK(info == 0);
        g_log[0] = 0; CheckTable(memory, g_table0); table = *(void***)memory;
    }
    for (unsigned int flag = 0; flag < 2; ++flag) { char* memory = Memory(0); *(void***)memory = table; CHECK((((Any*)memory)->*SlotOf(table, 0))(flag) == memory); if (flag) EXPECT("Mesh0 delete "); else EXPECT("Mesh0 "); }
}

int main()
{
    Test();
    printf(g_fails ? "00a6da40_TEST FAIL\n" : "00a6da40_TEST PASS\n");
    return g_fails ? 1 : 0;
}
