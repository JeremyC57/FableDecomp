// Behaviour test for 0x00AD88C0: QuadricOptimiserInternals::COptimisedMesh's deleting destructor -- the list of sub-meshes 0x00AD83A0, the base classes, then the memory
// It links the row's own object. The functions that the row calls are stand-ins that note who was called and for which offset of the object;
// the expected values were read from the code of Fable.exe.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CARRAY_ORIGINAL_USER_SPECIAL_MEMBERS_PASS22
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_BASE_PASS22
#define FABLE_RETAIL_CARRAY_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#define FABLE_RETAIL_C3DMESHFILESUBMESHCHUNK
#define FABLE_RETAIL_C3DMESHFILEPRIMITIVECHUNK
#define FABLE_RETAIL_C3DMESHFILEBONECHUNK_GETBONE
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_QUADRIC_CUNIQUEVERTEX
#define FABLE_RETAIL_QUADRIC_COPTIMISEDVERTEX_GROUPS
#define FABLE_RETAIL_QUADRIC_COPTIMISEDFACE
#define FABLE_RETAIL_QUADRIC_COPTIMISEDEDGE
#define FABLE_RETAIL_QUADRIC_COPTIMISEDPRIMITIVE
#define FABLE_RETAIL_QUADRIC_COPTIMISEDPRIMITIVE_CTOR
#define FABLE_RETAIL_COPTIMISEDSUBMESH_PASS22
#include "engine/CArray.h"
#include "engine/COptimisedSubMesh.h"
#define FABLE_RETAIL_QUADRIC_MESH_CTOR_PASS30
#include "engine/C3DMeshFileRootChunk.h"
#include "engine/C3DMeshFile.h"
#include "engine/C3DMeshFileSubMeshChunk.h"
#include "engine/C3DMeshFilePrimitiveChunk.h"
#include "engine/C3DMeshFileBoneChunk.h"
#include "engine/QuadricOptimiserTypes.h"
#include "engine/COptimisedPrimitive.h"
#include "engine/COptimisedMesh.h"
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
static void Note(const char* s) { if (!g_quiet) strcat(g_log, s); }
typedef void* (Any::*Deleting)(unsigned int);
static Deleting SlotOf(void** table, int slot) { union { void* at; Deleting call; } u; u.at = table[slot]; return u.call; }
extern "C" int __cdecl _purecall();
// Stand-ins.
CBaseClass::CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { Note("Base "); }
CCharString::CCharString(const CCharString&) : PStringData(0) { }
QuadricOptimiserInternals::COptimisedPrimitive::COptimisedPrimitive(C3DMeshFilePrimitiveChunk &) { Log("QuadricOptimiserInternals::COptimisedPrimitive::COptimisedPrimitive", this); }
template std::vector<QuadricOptimiserInternals::COptimisedSubMesh>::~vector();
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { Note("EndBase "); }
CCharString::~CCharString() { Note("Bone "); }
QuadricOptimiserInternals::COptimisedPrimitive::~COptimisedPrimitive() { Log("QuadricOptimiserInternals::COptimisedPrimitive::~COptimisedPrimitive", this); }
QuadricOptimiserInternals::COptimisedVertex::~COptimisedVertex() { Log("QuadricOptimiserInternals::COptimisedVertex::~COptimisedVertex", this); }
QuadricOptimiserInternals::CUniqueVertex::~CUniqueVertex() { Log("QuadricOptimiserInternals::CUniqueVertex::~CUniqueVertex", this); }
void QuadricOptimiserInternals::COptimisedMesh::CopyTo(C3DMeshFile &) { Log("QuadricOptimiserInternals::COptimisedMesh::CopyTo", this); }
CCountedPointer<C3DMeshFileBoneChunk> C3DMeshFileSubMeshChunk::FindFirstBone() { Log("C3DMeshFileSubMeshChunk::FindFirstBone", this); return *(const CCountedPointer<C3DMeshFileBoneChunk>*)g_blob; }
CCountedPointer<C3DMeshFilePrimitiveChunk> C3DMeshFileSubMeshChunk::FindFirstPrimitive() { Log("C3DMeshFileSubMeshChunk::FindFirstPrimitive", this); return *(const CCountedPointer<C3DMeshFilePrimitiveChunk>*)g_blob; }
CCountedPointer<C3DMeshFileSubMeshChunk> C3DMeshFileRootChunk::FindFirstSubMesh() { return CCountedPointer<C3DMeshFileSubMeshChunk>(); }
CCountedPointer<C3DMeshFileBoneChunk> C3DMeshFileSubMeshChunk::FindNextBone(CCountedPointer<C3DMeshFileBoneChunk const> const &) { Log("C3DMeshFileSubMeshChunk::FindNextBone", this); return *(const CCountedPointer<C3DMeshFileBoneChunk>*)g_blob; }
CCountedPointer<C3DMeshFilePrimitiveChunk> C3DMeshFileSubMeshChunk::FindNextPrimitive(CCountedPointer<C3DMeshFilePrimitiveChunk const> const &) { Log("C3DMeshFileSubMeshChunk::FindNextPrimitive", this); return *(const CCountedPointer<C3DMeshFilePrimitiveChunk>*)g_blob; }
CCountedPointer<C3DMeshFileSubMeshChunk> C3DMeshFileRootChunk::FindNextSubMesh(CCountedPointer<C3DMeshFileSubMeshChunk const> const &) { Log("C3DMeshFileRootChunk::FindNextSubMesh", this); return *(const CCountedPointer<C3DMeshFileSubMeshChunk>*)g_blob; }
CCountedPointer<C3DMeshFileRootChunk> C3DMeshFile::GetRoot() { CHECK((void*)this == (void*)g_blob); Note("Root "); CCountedPointer<C3DMeshFileRootChunk> p; p.Data = (C3DMeshFileRootChunk*)g_blob; p.Info = (CCPPointerInfo*)Info(1); return p; }
void QuadricOptimiserInternals::COptimisedMesh::RemoveBones(std::set<CCharString, std::less<CCharString>, std::allocator<CCharString> > const &) { Log("QuadricOptimiserInternals::COptimisedMesh::RemoveBones", this); }

static const Slot g_mesh[] = {                       // class table 0x0129F05C of Fable.exe
    { 1, 1, "QuadricOptimiserInternals::COptimisedMesh::RemoveBones" },
    { 2, 1, "QuadricOptimiserInternals::COptimisedMesh::CopyTo" },
    { 0, 0, 0 } };
typedef QuadricOptimiserInternals::COptimisedMesh Mesh;
static void Test()
{
    char* memory = Memory(0xAB); new (memory) Mesh(*(C3DMeshFile*)g_blob); void** table = *(void***)memory;   // a file without sub-meshes
    EXPECT("Base Root Release delete "); CHECK(At<void*>(memory, 4) == 0 && At<void*>(memory, 8) == 0 && At<void*>(memory, 12) == 0); CheckTable(memory, g_mesh);
    memory = Memory(0xAB); ((C3DOptimisedMeshBase*)memory)->C3DOptimisedMeshBase::C3DOptimisedMeshBase(); EXPECT("Base ");      // 0x00ACED20
    void** base = *(void***)memory; CHECK(base != table && At<unsigned long>(memory, 4) == 0xABABABAB && base[1] == (void*)_purecall && base[2] == (void*)_purecall);
    for (unsigned int flag = 0; flag < 2; ++flag) {                               // 0x00AD88C0: the list first, then the base class with its own table
        memory = Memory(0); *(void***)memory = table; char* list = (char*)calloc(2, 24); At<char*>(memory, 4) = list; At<char*>(memory, 8) = At<char*>(memory, 12) = list + 48;   // two sub-meshes with one bone each
        for (int i = 0; i < 2; ++i) { char* bone = (char*)calloc(1, 16); At<char*>(list, 24 * i + 12) = bone; At<char*>(list, 24 * i + 16) = At<char*>(list, 24 * i + 20) = bone + 16; }
        CHECK((((Any*)memory)->*SlotOf(table, 0))(flag) == memory);
        if (flag) EXPECT("Bone Bone EndBase delete "); else EXPECT("Bone Bone EndBase ");
    }
    for (unsigned int flag = 0; flag < 2; ++flag) {                               // 0x00AC6AE0
        memory = Memory(0); CHECK((((Any*)memory)->*SlotOf(base, 0))(flag) == memory);
        if (flag) EXPECT("EndBase delete "); else EXPECT("EndBase ");
    }
}

int main()
{
    Test();
    printf(g_fails ? "00ad88c0_TEST FAIL\n" : "00ad88c0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
