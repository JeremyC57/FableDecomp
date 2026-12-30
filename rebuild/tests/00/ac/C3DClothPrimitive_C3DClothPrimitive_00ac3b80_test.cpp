// Links the row's object: C3DClothPrimitive::~C3DClothPrimitive. The counted pointer at +0x4 / +0x8 is given up: the count block loses a user, the last one calls its function with the object and frees the block; both words are
// cleared and the base destructor runs, bound here.
// malloc and free of this program: every block is written down, a wrong free is counted
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct Block { char* at; size_t size; bool live; };
static Block g_blocks[8192]; static int g_count = 0, g_wrong = 0; static double g_room[65536], g_first[65536]; static size_t g_used = 0, g_first_used = 0; static bool g_on = false;
extern "C" void* __cdecl malloc(size_t size)
{
    if (!g_on) { char* p = (char*)g_first + g_first_used; g_first_used += (size + 15) & ~15u; return p; }   // the C library's own, before the first NewHeap
    char* at = (char*)g_room + g_used; g_used += (size + 31) & ~15u; std::memset(at, 0xCD, size);
    Block b = { at, size, true }; g_blocks[g_count++] = b; return at;
}
extern "C" void __cdecl free(void* p)
{
    int i; if (!p || !g_on) return; for (i = 0; i < g_count; ++i) if (g_blocks[i].at == p && g_blocks[i].live) { g_blocks[i].live = false; std::memset(p, 0xDD, g_blocks[i].size); return; }
    ++g_wrong;
}
static int Live() { int i, n = 0; for (i = 0; i < g_count; ++i) n += g_blocks[i].live; return n; }
static size_t SizeOf(const void* p) { int i; for (i = 0; i < g_count; ++i) if (g_blocks[i].at == p && g_blocks[i].live) return g_blocks[i].size; return 0; }
static void NewHeap() { if (!g_on) std::setvbuf(stdout, 0, _IONBF, 0); g_on = true; g_count = g_wrong = 0; g_used = 0; }
extern "C" void* const OwnTable[];                                                     // the class's own table, in the row's object
struct Count { long Refs; void (__fastcall* Gone)(void*); void* Object; };
static int g_gone = 0; static void* g_what = 0; static void __fastcall Gone(void* object) { ++g_gone; g_what = object; }
void __cdecl operator delete(void* p) { free(p); }
static Count* NewCount(long refs, void* object) { Count* c = (Count*)malloc(12); c->Refs = refs; c->Gone = Gone; c->Object = object; return c; }
static int g_bases = 0; extern "C" void __fastcall BaseGone(void* self, int) { void** s = (void**)self; ++g_bases; CHECK(s[0] == (void*)OwnTable && s[1] == 0 && s[2] == 0); }
extern "C" void __fastcall Row(void* self, int);
#pragma comment(linker, "/alternatename:@Row@8=??1C3DClothPrimitive@@UAE@XZ")
#pragma comment(linker, "/alternatename:_OwnTable=??_7C3DClothPrimitive@@6B@")
#pragma comment(linker, "/alternatename:??1CBaseClassNonCopyable@@MAE@XZ=@BaseGone@8")
// what the object names beside, for other functions and copies in it; the row does not get there
extern "C" void __cdecl Never() { std::printf("a function that this row does not call\n"); std::exit(1); }
#pragma comment(linker, "/alternatename:??_GC3DClothPrimitive@@UAEPAXI@Z=_Never")
int main()
{
    int refs, thing;
    for (refs = 0; refs < 4; ++refs) {                                                 // 0: no count block
        NewHeap(); unsigned long mem[8], want[8]; std::memset(mem, 0x5A, sizeof(mem)); std::memset(want, 0x5A, sizeof(want)); g_gone = g_bases = 0; Count* c = refs ? NewCount(refs, &thing) : 0;
        mem[3] = (unsigned long)&thing; mem[4] = (unsigned long)c; want[2] = (unsigned long)OwnTable; want[3] = want[4] = 0; Row(mem + 2, 0);
        CHECK(std::memcmp(mem, want, sizeof(mem)) == 0 && g_bases == 1 && g_gone == (refs == 1) && g_wrong == 0 && Live() == (refs > 1)); if (refs == 1) CHECK(g_what == &thing); if (refs > 1) CHECK(c->Refs == refs - 1);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00ac3b80_TEST PASS\n");
    return 0;
}
