// Links the row's object: pair<unsigned long, CCountedPointer<CVertexBufferWin32> >::operator=. The key is copied; the pointer changes only when the count blocks differ: the old block loses a user
// (the last one destroys object and block), the new one gets one.
// malloc and free of this program: every block is written down, a wrong free is counted
#include <cstdio>
#include <cstring>
#include <cstdlib>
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
struct Count { long Refs; void (__fastcall* Gone)(void*); void* Object; };
struct Pair { unsigned long Key; void* Object; Count* Info; };
struct Vector { Pair *first, *last, *end; };
static int g_gone = 0; static void* g_what = 0; static void __fastcall Gone(void* object) { ++g_gone; g_what = object; }
extern "C" void __fastcall DestroyRange(Pair* first, Pair* last, const void*) { for (; first != last; ++first) if (first->Info && --first->Info->Refs == 0) { Gone(first->Info->Object); free(first->Info); } }
static Count* NewCount(long refs, void* object) { Count* c = (Count*)malloc(12); c->Refs = refs; c->Gone = Gone; c->Object = object; return c; }
extern "C" Pair* __fastcall Row(Pair* self, int, const Pair* other);
#pragma comment(linker, "/alternatename:@Row@12=??4?$pair@KV?$CCountedPointer@VCVertexBufferWin32@@@@@std@@QAEAAU01@ABU01@@Z")
#pragma comment(linker, "/alternatename:?__destroy_aux@std@@YIXPAU?$pair@KV?$CCountedPointer@VCVertexBufferWin32@@@@@1@0ABU__false_type@1@@Z=@DestroyRange@12")
int main()
{
    int a, b, refs, things[4];
    for (a = 0; a < 2; ++a) for (b = 0; b < 3; ++b) for (refs = 1; refs < 3; ++refs) {
        NewHeap(); g_gone = 0; Pair x, y, was; Count *c = a ? NewCount(refs, &things[0]) : 0, *d = b == 0 ? 0 : b == 1 ? NewCount(5, &things[1]) : c;
        x.Key = 1; x.Object = &things[0]; x.Info = c; y.Key = 2; y.Object = &things[1]; y.Info = d; was = y;
        CHECK(Row(&x, 0, &y) == &x); CHECK(x.Key == 2 && x.Info == d && std::memcmp(&was, &y, 12) == 0 && g_wrong == 0);
        if (c == d) CHECK(x.Object == &things[0] && g_gone == 0 && (c == 0 || c->Refs == refs));
        else { CHECK(x.Object == &things[1]); if (d) CHECK(d->Refs == 6); if (c) CHECK(refs == 1 ? g_gone == 1 && g_what == &things[0] && SizeOf(c) == 0 : g_gone == 0 && c->Refs == 1); }
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00b8ec90_TEST PASS\n");
    return 0;
}
