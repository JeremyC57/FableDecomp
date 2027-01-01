// Behaviour test for 0x00518C00 std::__uninitialized_copy over CStaticMapGenerationVisibiilityInfo::CSeaBodyDesc: links the row's object. Each copy has the same text and the same numbers in a block of its own, which is just large enough; no two share a block. The place behind the last one is returned and nothing is written outside.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@Text@12")
#define WANT(x) do { if (!(x)) { if (++g_bad < 20) printf("line %d: %s\n", __LINE__, #x); } } while (0)
static int g_bad;
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
struct Block { char* at; size_t size; bool live; };                   // malloc and free of this program: every block is written down, a wrong free is counted
static Block g_blocks[4096]; static int g_count, g_wrong; static double g_room[32768], g_first[65536]; static size_t g_used, g_firstUsed; static bool g_on;
extern "C" void* __cdecl malloc(size_t size)
{
    if (!g_on) { char* p = (char*)g_first + g_firstUsed; g_firstUsed += (size + 15) & ~15u; return p; }   // the C library's own, before the first NewHeap
    char* at = (char*)g_room + g_used; g_used += (size + 31) & ~15u; memset(at, 0xCD, size);
    Block b = { at, size, true }; g_blocks[g_count++] = b; return at;
}
extern "C" void __cdecl free(void* p)
{
    if (!p || !g_on) return;
    for (int i = 0; i < g_count; ++i) if (g_blocks[i].at == p && g_blocks[i].live) { g_blocks[i].live = false; memset(p, 0xDD, g_blocks[i].size); return; }
    ++g_wrong;
}
static int Live() { int n = 0; for (int i = 0; i < g_count; ++i) n += g_blocks[i].live; return n; }
static void NewHeap() { if (!g_on) setvbuf(stdout, 0, _IONBF, 0); g_on = true; g_count = g_wrong = 0; g_used = 0; }
static unsigned long g_seed = 77; static int Random(int n) { g_seed = g_seed * 0x343FD + 0x269EC3; return (int)((g_seed >> 16) % n); }
template<class T> class CArray { public: T* start; T* finish; T* room; };
static void Make(CArray<long>* a, int id) { int n = id % 4, j; a->start = n ? (long*)malloc(4 * n + 8) : 0; a->finish = a->start + n; a->room = n ? a->start + n + 2 : 0; for (j = 0; j < n; ++j) a->start[j] = id * 16 + j; }
static bool Own(const CArray<long>& a, int id, int spare)                  // the words of the number, in a block of its own that is as large as it has to be
{
    int n = id % 4, j, k = 0; if (!n) return !a.start && !a.finish && !a.room; if (a.finish - a.start != n || a.room - a.finish != spare) return false;
    for (j = 0; j < n; ++j) if (a.start[j] != id * 16 + j) return false; while (k < g_count && !(g_blocks[k].live && g_blocks[k].at == (char*)a.start)) ++k; return k < g_count && g_blocks[k].size == 4u * (n + spare);
}
static int Blocks(int first, int n) { int c = 0; for (int i = 0; i < n; ++i) c += (first + i) % 4 != 0; return c; }
static int g_names[64], g_texts;                                            // a text is the address of its counter
class CStaticMapGenerationVisibiilityInfo { public: struct CSeaBodyDesc { int* Identifier; CArray<long> Maps; }; }; typedef CStaticMapGenerationVisibiilityInfo::CSeaBodyDesc Desc;
static void Make(Desc* d, int id) { d->Identifier = g_names + id; ++g_names[id]; Make(&d->Maps, id); }
static bool Own(const Desc& d, int id, int spare) { return d.Identifier == g_names + id && Own(d.Maps, id, spare); }
extern "C" void* __fastcall Text(int** self, int, int* const* other) { *self = *other; ++**other; ++g_texts; return self; }
extern "C" void __fastcall Drop(int** self) { --**self; *self = 0; }
namespace std { struct __false_type { }; template<class I, class F> F __fastcall __uninitialized_copy(I first, I last, F result, const __false_type&); }   // the row
int main()
{
    for (int n = 0; n < 7; ++n) for (int first = 1; first < 5; ++first) {
        static Desc from[8], to[9]; int i; NewHeap(); g_texts = 0; memset(from, 0xEE, sizeof from); memset(to, 0xEE, sizeof to); for (i = 0; i < n; ++i) Make(from + i, first + i);
        WANT(std::__uninitialized_copy(from, from + n, to + 1, std::__false_type()) == to + 1 + n); WANT(Live() == 2 * Blocks(first, n) && g_wrong == 0); WANT(g_texts == n);
        for (i = 0; i < n; ++i) WANT(Own(from[i], first + i, 2) && Own(to[1 + i], first + i, 0)); for (i = 0; i < (int)sizeof to[0]; ++i) WANT(((unsigned char*)to)[i] == 0xEE && ((unsigned char*)(to + 1 + n))[i] == 0xEE);
    }
    printf(g_bad ? "00518c00_TEST FAIL\n" : "00518c00_TEST PASS\n");
    return g_bad ? 1 : 0;
}
