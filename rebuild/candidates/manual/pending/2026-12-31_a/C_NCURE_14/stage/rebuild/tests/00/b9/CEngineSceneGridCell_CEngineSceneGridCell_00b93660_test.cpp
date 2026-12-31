// Links the row's object: CEngineSceneGridCell::~CEngineSceneGridCell. The primitive list is cleared first, then the two handles at +0x2C and +0x24 (the last one first) let go of their primitives: a primitive with one
// user is told which handle goes (table entry 3), the user count falls, the last user deletes it (entry 1); then the handle's base goes. The list's function and the base destructor are bound here.
#include <cstdio>
#include <cstring>
#include <cstdlib>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct Primitive { void* const* Table; long Refs; };
struct Handle { const void* Table; Primitive* Item; };
extern "C" void* const HandleTable[];                                                  // the handle's vtable in the row's object
static unsigned char g_cell[0x50]; static char g_log[64]; static int g_logs = 0; static Primitive g_items[2];
static void Log(char what, const void* item) { g_log[g_logs++] = what; g_log[g_logs++] = item == &g_items[0] || item == g_cell + 0x24 ? '0' : item == &g_items[1] || item == g_cell + 0x2C ? '1' : '?'; g_log[g_logs] = 0; }
static void __fastcall Wrong(Primitive*, int) { CHECK(!"table entry"); }
static void __fastcall Delete(Primitive* self, int) { CHECK(self->Refs == 0); Log('D', self); }
static void __fastcall Going(Primitive* self, int, Handle* handle) { CHECK(self->Refs == 1 && handle->Item == self && handle->Table == HandleTable); Log('G', self); }
static void* const g_table[4] = { (void*)Wrong, (void*)Delete, (void*)Wrong, (void*)Going };
extern "C" void __fastcall ClearList(void* first) { CHECK(first == (void*)0x1230); Log('L', &g_items[0]); }
extern "C" void __fastcall BaseGone(void* self, int) { CHECK(((Handle*)self)->Item == 0); Log('B', self); }
extern "C" void __fastcall Row(void* self, int);
#pragma comment(linker, "/alternatename:@Row@8=??1CEngineSceneGridCell@@QAE@XZ")
#pragma comment(linker, "/alternatename:_HandleTable=??_7CEnginePrimitiveHandle@@6B@")
#pragma comment(linker, "/alternatename:?ClearPrimitiveList@CEngineInternalPrimitiveBase@@SIXPAV1@@Z=@ClearList@4")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=@BaseGone@8")
// what the object names beside, for other functions and copies in it; the row does not get there
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }
int main()
{
    int a, b, i;                                                                       // users of the two primitives, 0: an empty handle
    for (a = 0; a < 4; ++a) for (b = 0; b < 4; ++b) {
        char want[64] = "L0"; int k = 2; unsigned char was[0x50]; std::memset(g_cell, 0x5A, sizeof(g_cell)); g_logs = 0; *(void**)(g_cell + 4) = (void*)0x1230;
        for (i = 1; i >= 0; --i) { int n = i ? b : a; Handle* h = (Handle*)(g_cell + 0x24 + 8 * i); g_items[i].Table = g_table; g_items[i].Refs = n; h->Table = 0; h->Item = n ? &g_items[i] : 0;
            if (n == 1) { want[k++] = 'G'; want[k++] = (char)('0' + i); want[k++] = 'D'; want[k++] = (char)('0' + i); } want[k++] = 'B'; want[k++] = (char)('0' + i); want[k] = 0; }
        std::memcpy(was, g_cell, sizeof(was)); *(const void**)(was + 0x24) = *(const void**)(was + 0x2C) = HandleTable; *(void**)(was + 0x28) = *(void**)(was + 0x30) = 0;
        Row(g_cell, 0); CHECK(std::strcmp(g_log, want) == 0); CHECK(g_items[0].Refs == (a ? a - 1 : 0) && g_items[1].Refs == (b ? b - 1 : 0) && std::memcmp(was, g_cell, sizeof(was)) == 0);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00b93660_TEST PASS\n");
    return 0;
}
