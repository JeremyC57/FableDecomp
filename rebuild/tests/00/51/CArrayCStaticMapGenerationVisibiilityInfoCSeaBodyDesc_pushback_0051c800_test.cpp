// Behaviour test for 0x0051C800 CArray<CStaticMapGenerationVisibiilityInfo::CSeaBodyDesc>::push_back: links the row's object. With room the copy is built behind the last element; without room _M_insert_overflow 0x0051C110 gets the end, the value, one and "at the end".
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@Text@12")
#pragma comment(linker, "/alternatename:?_M_insert_overflow@?$vector@UCSeaBodyDesc@CStaticMapGenerationVisibiilityInfo@@V?$allocator@UCSeaBodyDesc@CStaticMapGenerationVisibiilityInfo@@@std@@@std@@IAEXPAUCSeaBodyDesc@CStaticMapGenerationVisibiilityInfo@@ABU34@ABU__false_type@2@I_N@Z=@Grow@28")
#pragma comment(linker, "/alternatename:@Row@12=?push_back@?$CArray@UCSeaBodyDesc@CStaticMapGenerationVisibiilityInfo@@@@QAEXABUCSeaBodyDesc@CStaticMapGenerationVisibiilityInfo@@@Z")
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
struct List { Desc *start, *finish, *room; }; static List g_list; static Desc g_raw[8], g_value; static int g_grown;
extern "C" void __fastcall Grow(List* self, int, Desc* place, const Desc* value, const void* type, unsigned int count, unsigned long atEnd) { WANT(self == &g_list && place == g_list.finish && value == &g_value && type != 0 && count == 1 && (atEnd & 0xff) == 1); ++g_grown; }
extern "C" void __fastcall Row(List* self, int, const Desc* value);
int main()
{
    for (int n = 0; n < 6; ++n) for (int room = 0; room < 3; ++room) for (int id = 1; id < 5; ++id) {
        int i, one = id % 4 != 0; NewHeap(); g_texts = g_grown = 0; memset(g_raw, 0xEE, sizeof g_raw); g_list.start = g_raw; g_list.finish = g_raw + n; g_list.room = g_raw + n + room; for (i = 0; i < n; ++i) Make(g_raw + i, 10 + i); Make(&g_value, id); int blocks = Blocks(10, n);
        Row(&g_list, 0, &g_value); WANT(g_list.start == g_raw && g_list.room == g_raw + n + room && g_list.finish == g_raw + n + (room != 0) && g_grown == (room == 0) && g_texts == (room != 0) && g_wrong == 0);
        for (i = 0; i < n; ++i) WANT(Own(g_raw[i], 10 + i, 2)); WANT(Own(g_value, id, 2)); if (room) WANT(Own(g_raw[n], id, 0)); WANT(Live() == blocks + one + (room != 0) * one); for (i = 0; i < (int)sizeof g_raw[0]; ++i) WANT(((unsigned char*)(g_raw + n + (room != 0)))[i] == 0xEE);
    }
    printf(g_bad ? "0051c800_TEST FAIL\n" : "0051c800_TEST PASS\n");
    return g_bad ? 1 : 0;
}
