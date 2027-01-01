// Behaviour test for 0x00A3D3E0, vector<C3DAnimationStateAlpha>::erase(first, last): the four values of every state of the tail move down, the class table of each place stays, the states at the end are destroyed once. Runs the row's object.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { if (++g_fails < 20) printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(const void* object, int offset) { return *(T*)((char*)object + offset); }
static unsigned int g_random = 1;
static int Random(int n) { g_random = g_random * 1103515245u + 12345u; return (int)((g_random >> 12) % (unsigned int)n); }
static char g_heap[0x40000]; static unsigned int g_top; static int g_on, g_mallocs, g_frees, g_refuse;      // the heap of the function: every block filled, every block given back once; g_refuse: how many requests go through before one is refused (-1: none)
extern "C" void* __cdecl malloc(unsigned int size) { if (g_on && g_refuse >= 0 && g_refuse-- == 0) return 0; char* p = g_heap + g_top + 8; g_top += (size + 23) & ~7u; if (g_top > sizeof g_heap) exit(3); *(unsigned int*)(p - 8) = 0x600D; *(unsigned int*)(p - 4) = size; memset(p, 0x5B, size + 8); if (g_on) ++g_mallocs; return p; }
extern "C" void __cdecl free(void* p) { if (!g_on || !p) return; CHECK(((unsigned int*)p)[-2] == 0x600D); ((unsigned int*)p)[-2] = 0xDEAD; ++g_frees; }
static unsigned int SizeOf(const void* p) { return p && ((unsigned int*)p)[-2] == 0x600D ? ((unsigned int*)p)[-1] : 0; }      // the size of a block that is in use
static bool EndIsClean(const void* p) { return At<unsigned int>(p, SizeOf(p)) == 0x5B5B5B5B; }
void* __cdecl operator new(unsigned int size) { return malloc(size); }
void __cdecl operator delete(void* p) { free(p); }
static unsigned int g_bottom; static void FreshHeap() { if (!g_bottom) g_bottom = g_top + 0x4000; g_top = g_bottom; g_mallocs = g_frees = 0; g_refuse = -1; g_on = 1; }
static void HeapIsEmpty() { g_on = 0; CHECK(g_mallocs == g_frees); }
struct Vec { char* First; char* Last; char* End; };
struct State { void** Table; int Value[4]; }; static int g_ended; extern "C" void __fastcall EndState(State* s, void*, int flags) { CHECK(flags == 0 && s->Value[0] != 0xDEAD); s->Value[0] = 0xDEAD; ++g_ended; }
extern "C" State* __fastcall Function(Vec* self, void*, State* first, State* last);
#pragma comment(linker, "/alternatename:@Function@16=?erase@?$vector@VC3DAnimationStateAlpha@@V?$allocator@VC3DAnimationStateAlpha@@@std@@@std@@QAEPAVC3DAnimationStateAlpha@@PAV3@0@Z")
int main()
{
    CHECK(sizeof(State) == 0x14);
    for (int turn = 0; turn < 4000; ++turn) {
        int n = Random(16), from = Random(n + 1), to = from + Random(n - from + 1), gone = to - from, i, k; static State item[17], key[17]; static void* table[17]; g_ended = 0;
        for (i = 0; i < 17; ++i) { table[i] = (void*)EndState; key[i].Table = item[i].Table = &table[i]; for (k = 0; k < 4; ++k) key[i].Value[k] = item[i].Value[k] = 0x10000 + Random(100000); }
        Vec v = { (char*)item, (char*)(item + n), (char*)(item + 17) }; CHECK(Function(&v, 0, item + from, item + to) == item + from);
        for (i = to; i < n; ++i) for (k = 0; k < 4; ++k) key[i - gone].Value[k] = key[i].Value[k]; for (i = n - gone; i < n; ++i) key[i].Value[0] = 0xDEAD;
        CHECK(v.First == (char*)item && v.Last == (char*)(item + n - gone) && v.End == (char*)(item + 17) && g_ended == gone); CHECK(!memcmp(item, key, sizeof item));
    }
    printf(g_fails ? "00a3d3e0_TEST FAIL\n" : "00a3d3e0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
