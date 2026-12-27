// Behaviour test for 0x00A6DA40: CPhysicsMesh::CPhysicsMesh(const C3DMeshFile& file, CMovableResourceMemoryPool* pool) -- builds the mesh from a file: points and faces, helpers, navigation lines, bounds, segments, centre of gravity and containment volumes
// It links the row's own object. The functions that the row calls are stand-ins that note who was called and for which offset of the object;
// the expected values were read from the code of Fable.exe.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#define private private: friend struct Access; private
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DHELPERPOINT_LAYOUT_PASS27
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_CCONTAINMENTVOLUME
#define FABLE_RETAIL_CPHYSICSMESH_NAVIGATION
#define FABLE_RETAIL_PHYSICS_MESH_FILE_MAPS_PASS29
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_DTOR_FORCEINLINE
#define FABLE_RETAIL_CPHYSICSMESH_NAVIGATIONLINELEVELS
#define FABLE_RETAIL_CPHYSICSMESH_INTERSECTION_PASS23
#define FABLE_RETAIL_PHYSICS_MESH_READER_PASS30
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#define FABLE_RETAIL_CPHYSICSMESH_CALCULATEBOUNDINGINFO
#define FABLE_RETAIL_CPHYSICSMESH_BOUNDS
#define FABLE_RETAIL_CPHYSICSMESH_CTOR
#define FABLE_RETAIL_PHYSICS_FACE_SEGMENT_CREATE
#define FABLE_RETAIL_CIPHYSICSFACESSEGMENTBASE_LASTSEARCH
#include "fable_string.h"
#include "engine/C2DLineF.h"
#include "engine/CPhysicsMesh.h"
#include "engine/CDateAndTime.h"
#undef private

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
static int g_faces; static char g_triangles[200 * 6];
static void Faces(void* mesh) { At<char*>(mesh, 0x30) = g_triangles; At<char*>(mesh, 0x34) = At<char*>(mesh, 0x38) = g_triangles + 6 * g_faces; }
static void CheckKept(void* mesh) { long* info = At<long*>(mesh, 0xB8); CHECK(At<void*>(mesh, 0xB4) == g_blob + 0x40 && info && info[0] == 1 && *(void**)(info + 2) == g_blob + 0x40); }     // RootSegment holds the new tree
static void Fresh(void* mesh)                                                      // the mesh before the first reader runs
{
    const int fill = (int)0xABABABAB; CHECK(At<int>(mesh, 4) == 1 && At<int>(mesh, 8) == 1 && At<unsigned char>(mesh, 0xC) == 0 && At<unsigned char>(mesh, 0xD) == 0xAB && At<void*>(mesh, 0xBC) == g_blob + 8);
    static const int maps[4] = { 0x10, 0x20, 0x54, 0x64 }, lists[3] = { 0x30, 0x3C, 0x48 }; int i, k;
    for (i = 0; i < 4; ++i) { for (k = 0; k < 12; k += 4) CHECK(At<int>(mesh, maps[i] + k) == 0); CHECK(At<unsigned char>(mesh, maps[i] + 13) == 0); }
    for (i = 0; i < 3; ++i) for (k = 0; k < 12; k += 4) CHECK(At<int>(mesh, lists[i] + k) == 0);
    for (k = 0x74; k < 0x84; k += 4) CHECK(At<int>(mesh, k) == 0); for (k = 0x84; k < 0xB4; k += 4) CHECK(At<int>(mesh, k) == fill); CHECK(At<int>(mesh, 0xB4) == 0 && At<int>(mesh, 0xB8) == 0);
}
// Stand-ins.
CCharString::~CCharString() { Log("CCharString::~CCharString", this); }
CPhysicsMesh::~CPhysicsMesh() { Log("CPhysicsMesh::~CPhysicsMesh", this); }
void CPhysicsMesh::CalculateBoundingInfo() { Log("Bounds", this); }
void CPhysicsMesh::CalculateCentreOfGravity() { Log("Gravity", this); }
void CPhysicsMesh::CalculateNavigationLineInfo() { Log("Lines", this); }
const CIPhysicsFacesSegmentBase* __fastcall CIPhysicsFacesSegmentBase::Create(const CArray<C3DTriangle2>& faces, const CArray<C3DVector>& points) { CHECK((char*)&faces == g_obj + 0x30 && (char*)&points == g_obj + 0x3C); strcat(g_log, "Create "); return (const CIPhysicsFacesSegmentBase*)(g_blob + 0x40); }
void CIVCountedPointeeBase::Delete() const { Log("CIVCountedPointeeBase::Delete", this); }
template<> void __fastcall CCountedPointer<const CIPhysicsFacesSegmentBase>::DeleteData(void*) { CHECK(!"the segments are still held"); }
void CPhysicsMesh::GetContainmentDataFromFileData(const C3DMeshFile& file) { CHECK((void*)&file == g_blob); Log("Containment", this); }
void CPhysicsMesh::GetHelperDataFromFileData(const C3DMeshFile& file) { CHECK((void*)&file == g_blob); Log("Helpers", this); }
void CPhysicsMesh::GetMeshDataFromFileData(const C3DMeshFile& file) { CHECK((void*)&file == g_blob); Fresh(this); Faces(this); Log("Data", this); }

static const Slot g_slots[] = {                       // class table 0x0129DC68 of Fable.exe
    { 1, 0, "CIVCountedPointeeBase::Delete" },
    { 0, 0, 0 } };
struct Access { static void Segments(char* mesh) { ((CPhysicsMesh*)mesh)->CalculateSegmentation(); } };
static void Test()
{
    CHECK(sizeof(CPhysicsMesh) == 0xC0); void** table = 0;
    for (g_faces = 60; g_faces < 62; ++g_faces) {                                 // 0x00A6DA40: the tree of segments is built for more than 60 triangles
        char* memory = Memory(0xAB); new (memory) CPhysicsMesh(*(const C3DMeshFile*)g_blob, (CMovableResourceMemoryPool*)(g_blob + 8)); table = *(void***)memory;
        if (g_faces == 60) EXPECT("Data0 Helpers0 Lines0 Bounds0 Gravity0 Containment0 "); else EXPECT("Data0 Helpers0 Lines0 Bounds0 Create Gravity0 Containment0 "); CHECK(At<void*>(memory, 0xBC) == g_blob + 8); if (g_faces == 61) CheckKept(memory); else CHECK(At<int>(memory, 0xB4) == 0 && At<int>(memory, 0xB8) == 0);
    }
    for (g_faces = 0; g_faces < 200; g_faces += 61) {                             // 0x00A6C850
        char* memory = Memory(0); Faces(memory); Access::Segments(memory); if (g_faces) { EXPECT("Create "); CheckKept(memory); } else { EXPECT(""); CHECK(At<int>(memory, 0xB4) == 0 && At<int>(memory, 0xB8) == 0); }
    }
    char* memory = Memory(0); *(void***)memory = table; CheckTable(memory, g_slots);
}

int main()
{
    Test();
    printf(g_fails ? "00a6da40_TEST FAIL\n" : "00a6da40_TEST PASS\n");
    return g_fails ? 1 : 0;
}
