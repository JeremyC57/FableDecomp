// Behaviour test for 0x00A86B30: CPhysicsFacesSegmentBranch::CPhysicsFacesSegmentBranch(const CArray<C3DTriangle2>&, const CArray<C3DVector>&, const CPlane&, const CArray<unsigned short>&,
// It links the row's own object. The functions that the row calls are stand-ins that note who was called and for which offset of the object;
// the expected values were read from the code of Fable.exe.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_CARRAY_ORIGINAL_USER_SPECIAL_MEMBERS_PASS22
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CPLANE_THREEPOINT_CONSTRUCTOR_PASS22
#define FABLE_RETAIL_CPLANE_LINE
#define FABLE_RETAIL_CPHYSICSFACESSEGMENTLEAF_VIRTUAL_MODEL
#define FABLE_RETAIL_CPHYSICSFACESSEGMENTBRANCH_VIRTUAL_MODEL
#define FABLE_RETAIL_PHYSICS_FACE_SEGMENT_CONSTRUCTORS_PASS32
#define FABLE_RETAIL_PHYSICS_FACE_SEGMENT_CALCULATE_PASS32
#define FABLE_RETAIL_FACE_LEAF_MEMBERS_PASS33           // the leaf's destructor 0x00A87140, called by the deleting destructor 0x00A87120
#include "engine/CArray.h"
#include "engine/C3DVector.h"
#include "engine/CPlane.h"
#include "engine/C3DTriangle2.h"
#include "engine/CIPhysicsFacesSegmentBase.h"
#include "engine/CPhysicsFacesSegmentLeaf.h"
#include "engine/CPhysicsFacesSegmentBranch.h"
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
static Deleting Slot3(void* object) { union { void* at; Deleting call; } u; u.at = (*(void***)object)[3]; return u.call; }
struct Child { void** table; int number; void* Gone(unsigned int flag) { char s[16]; sprintf(s, "child%d:%u ", number, flag); strcat(g_log, s); return this; } };
static void* g_childTable[5];
struct List { unsigned short* first; unsigned short* last; unsigned short* end; };
// Stand-ins.
bool __fastcall CIPhysicsFacesSegmentBase::Calculate(const CArray<C3DTriangle2>&, const CArray<C3DVector>&, const CArray<unsigned short>&, long, CPlane&, CArray<unsigned short>&, CArray<unsigned short>&) { return false; }
long CPhysicsFacesSegmentBranch::GetNoFaces() const { Log("CPhysicsFacesSegmentBranch::GetNoFaces", this); return 0; }
long CPhysicsFacesSegmentLeaf::GetNoFaces() const { Log("CPhysicsFacesSegmentLeaf::GetNoFaces", this); return 0; }
void CPhysicsFacesSegmentBranch::GetPossibleCollisionSet(float, C3DVector const &, C3DVector const &, std::vector<long, std::allocator<long> > &) const { Log("CPhysicsFacesSegmentBranch::GetPossibleCollisionSet", this); }
void CPhysicsFacesSegmentLeaf::GetPossibleCollisionSet(float, C3DVector const &, C3DVector const &, std::vector<long, std::allocator<long> > &) const { Log("CPhysicsFacesSegmentLeaf::GetPossibleCollisionSet", this); }
bool CPhysicsFacesSegmentBranch::HasChildren() const { Log("CPhysicsFacesSegmentBranch::HasChildren", this); return false; }
bool CPhysicsFacesSegmentLeaf::HasChildren() const { Log("CPhysicsFacesSegmentLeaf::HasChildren", this); return false; }
long CPhysicsFacesSegmentBranch::Sizeof() const { Log("CPhysicsFacesSegmentBranch::Sizeof", this); return 0; }

static void TestBranch()                                                        // 0x00A85FF0 through the deleting destructor of the class
{
    union { void* at; void* (Child::*call)(unsigned int); } u; u.call = &Child::Gone; g_childTable[3] = u.at;
    Child one = { g_childTable, 1 }, two = { g_childTable, 2 }; double zero[2] = { 0, 0 }; const CPlane& plane = *(const CPlane*)zero; CArray<C3DTriangle2> faces; CArray<C3DVector> points; CArray<unsigned short> none;
    for (int run = 0; run < 3; ++run) {
        char* memory = Memory(0); new (memory) CPhysicsFacesSegmentBranch(faces, points, plane, none, none, 0);
        void** table = *(void***)memory; CHECK(At<void*>(memory, 0x14) != 0 && At<void*>(memory, 0x18) != 0);   // two empty leaves
        At<void*>(memory, 0x14) = run == 1 ? 0 : &one; At<void*>(memory, 0x18) = run == 2 ? 0 : &two; g_log[0] = 0;
        CHECK((((Any*)memory)->*Slot3(memory))(run == 0) == memory);                                     // 0x00A86F60: run 0 frees the memory too
        if (run == 0) EXPECT("child1:1 child2:1 delete "); if (run == 1) EXPECT("child2:1 "); if (run == 2) EXPECT("child1:1 ");
        CHECK(At<void*>(memory, 0x14) == 0 && At<void*>(memory, 0x18) == 0);
        CHECK(*(void***)memory != table);                                         // the base class's table at the end
    }
}
static void TestCopy()                                                           // 0x00A870F0: the list copies itself, the first list stays
{
    CArray<unsigned short> list; list.push_back(9); list.push_back(40000); union { double align; char bytes[0x20]; } place; memset(&place, 0xAB, sizeof place);
    CArray<unsigned short>* copy = new (&place) CArray<unsigned short>(list); List& own = *(List*)copy; List& first = (List&)list;
    CHECK(own.last - own.first == 2 && own.first != first.first && own.first[0] == 9 && own.first[1] == 40000 && first.last - first.first == 2 && first.first[1] == 40000);
}
static void TestLeaf()                                                           // 0x00A87120 (slot 3) and 0x00A87140, which it calls; then 0x00A85F90
{
    CArray<unsigned short> list; list.push_back(7); list.push_back(300); list.push_back(65535);
    for (unsigned int flag = 0; flag < 2; ++flag) {
        char* memory = Memory(0xAB); new (memory) CPhysicsFacesSegmentLeaf(list); void** table = *(void***)memory; List& own = At<List>(memory, 4);
        CHECK(own.last - own.first == 3 && own.first != ((List&)list).first && own.first[0] == 7 && own.first[1] == 300 && own.first[2] == 65535);
        CHECK((((Any*)memory)->*Slot3(memory))(flag) == memory); if (flag) EXPECT("delete "); else EXPECT("");
        void** base = *(void***)memory; CHECK(base != table);                     // the base class's table: its own functions are pure but for slot 3
        CHECK(base[0] == (void*)_purecall && base[1] == (void*)_purecall && base[2] == (void*)_purecall && base[4] == (void*)_purecall && base[3] != table[3]);
        *(void***)memory = table; own.first = own.last = own.end = 0;              // a leaf without a list
        CHECK((((Any*)memory)->*Slot3(memory))(0) == memory); EXPECT("");
        CHECK((((Any*)memory)->*Slot3(memory))(flag) == memory && *(void***)memory == base); if (flag) EXPECT("delete "); else EXPECT("");   // 0x00A85F90
    }
}
static void Test() { TestBranch(); TestLeaf(); TestCopy(); }

int main()
{
    Test();
    printf(g_fails ? "00a86b30_TEST FAIL\n" : "00a86b30_TEST PASS\n");
    return g_fails ? 1 : 0;
}
