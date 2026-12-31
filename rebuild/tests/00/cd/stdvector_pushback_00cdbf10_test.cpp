// Links the row's object: std::vector<CDataMarkerOutput::CElement>::push_back. With room the element is made at the end; a full vector grows to twice its size.
// The members of CCharString and _M_insert_overflow are bound here.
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
struct Element { unsigned long Name, Value; unsigned long Size; };                   // two CCharString (one word each) and a word
struct Vector { Element *first, *last, *end; };
static int g_strings = 0, g_copies = 0;                                             // living strings
extern "C" unsigned long* __fastcall StringCopy(unsigned long* self, int, const unsigned long* other) { ++g_strings; ++g_copies; CHECK((*other & 0xFF000000) == 0x77000000); *self = *other; return self; }
extern "C" void __fastcall StringGone(unsigned long* self, int) { --g_strings; CHECK((*self & 0xFF000000) == 0x77000000); *self = 0xDEAD; }
static Element E(int i) { Element e; e.Name = 0x77000000 + i; e.Value = 0x77100000 + i; e.Size = i * 3; return e; }
static bool Is(const Element& e, int i) { Element x = E(i); return std::memcmp(&e, &x, 12) == 0; }
static Vector Fill(int n, int cap) { Vector v; int i; v.first = cap ? (Element*)malloc(cap * 12) : 0; for (i = 0; i < n; ++i) v.first[i] = E(i); v.last = v.first + n; v.end = v.first + cap; g_strings = 2 * n; return v; }
static int g_grows = 0;
extern "C" void __fastcall Grow(Vector* self, int, Element* place, const Element* value, const void*, unsigned int n, unsigned char at_end)   // _M_insert_overflow: room for size + max(size, n), here always one element at the end
{
    int i, size = (int)(self->last - self->first); ++g_grows; CHECK(place == self->last && place == self->end && n == 1 && at_end == 1);
    Element* block = (Element*)malloc((size + (size ? size : 1)) * 12); for (i = 0; i < size; ++i) block[i] = self->first[i]; block[size] = *value; g_strings += 2;
    free(self->first); self->first = block; self->last = block + size + 1; self->end = block + size + (size ? size : 1);
}
#pragma comment(linker, "/alternatename:?_M_insert_overflow@?$vector@VCElement@CDataMarkerOutput@@V?$allocator@VCElement@CDataMarkerOutput@@@std@@@std@@IAEXPAVCElement@CDataMarkerOutput@@ABV34@ABU__false_type@2@I_N@Z=@Grow@28")
extern "C" void __fastcall Row(Vector* self, int, const Element* value);
#pragma comment(linker, "/alternatename:@Row@12=?push_back@?$vector@VCElement@CDataMarkerOutput@@V?$allocator@VCElement@CDataMarkerOutput@@@std@@@std@@QAEXABVCElement@CDataMarkerOutput@@@Z")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@StringCopy@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringGone@8")
int main()
{
    int n, room, i;
    for (n = 0; n <= 5; ++n) for (room = 0; room < 3; ++room) {
        NewHeap(); Vector v = Fill(n, n + room), was = v; Element x = E(50); g_grows = 0; Row(&v, 0, &x); CHECK(g_grows == (room == 0));
        CHECK(v.last - v.first == n + 1); for (i = 0; i < n; ++i) CHECK(Is(v.first[i], i)); CHECK(Is(v.first[n], 50) && Is(x, 50));
        CHECK(g_strings == 2 * (n + 1) && Live() == 1 && g_wrong == 0); if (room) CHECK(v.first == was.first && v.end == was.end); else CHECK(v.end - v.first == (n ? 2 * n : 1));
    }
    { Vector v = { 0, 0, (Element*)120 }; Element x = E(50); g_copies = 0; Row(&v, 0, &x); CHECK(g_copies == 0 && v.last == (Element*)12); }   // a place at address 0 takes nothing
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00cdbf10_TEST PASS\n");
    return 0;
}
