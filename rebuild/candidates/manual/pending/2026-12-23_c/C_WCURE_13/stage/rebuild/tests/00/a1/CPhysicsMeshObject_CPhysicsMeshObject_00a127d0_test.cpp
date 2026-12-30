// Links the row's object: CPhysicsMeshObject::~CPhysicsMeshObject. The mesh at +0x4 loses a user, the last user deletes it (table entry 1), the pointer is cleared; then the base destructor, bound here.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" void* const OwnTable[];                                                     // the class's own table, in the row's object
struct Item { void* const* Table; long Refs; };                                        // CIVCountedPointeeBase: table, users
static int g_deleted = 0; static Item* g_what = 0; static void __fastcall Wrong(Item*, int) { CHECK(!"table entry"); }
static void __fastcall Delete(Item* self, int) { CHECK(self->Refs == 0); ++g_deleted; g_what = self; }
static void* const g_items[4] = { (void*)Wrong, (void*)Delete, (void*)Wrong, (void*)Wrong };
static int g_bases = 0; extern "C" void __fastcall BaseGone(void* self, int) { ++g_bases; CHECK(((void**)self)[0] == (void*)OwnTable && ((void**)self)[1] == 0); }
extern "C" void __fastcall Row(void* self, int);
#pragma comment(linker, "/alternatename:@Row@8=??1CPhysicsMeshObject@@UAE@XZ")
#pragma comment(linker, "/alternatename:_OwnTable=??_7CPhysicsMeshObject@@6B@")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=@BaseGone@8")
// what the object names beside, for other functions and copies in it; the row does not get there
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }
#pragma comment(linker, "/alternatename:??_GCPhysicsMeshObject@@UAEPAXI@Z=_Never")
int main()
{
    int refs;
    for (refs = 0; refs < 4; ++refs) {                                                 // 0: no mesh
        unsigned long mem[6], want[6]; int i; for (i = 0; i < 6; ++i) mem[i] = want[i] = 0x5A5A5A5A; Item item = { g_items, refs }; g_deleted = g_bases = 0;
        mem[2] = refs ? (unsigned long)&item : 0; want[1] = (unsigned long)OwnTable; want[2] = 0; Row(mem + 1, 0);
        CHECK(std::memcmp(mem, want, sizeof(mem)) == 0 && g_bases == 1 && g_deleted == (refs == 1) && item.Refs == (refs ? refs - 1 : 0)); if (refs == 1) CHECK(g_what == &item);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00a127d0_TEST PASS\n");
    return 0;
}
