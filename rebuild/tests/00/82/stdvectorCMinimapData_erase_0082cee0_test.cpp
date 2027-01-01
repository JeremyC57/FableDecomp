// Behaviour test for 0x0082CEE0, vector<CMinimapData>::erase(first, last): every member of the tail moves down by its own assignment, the entries at the end are destroyed once. Runs the row's object.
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
struct Entry { int X, Y, Themes[3], Surface[4], Texture[2], Flag, Colours[3]; }; static int g_calls[4], g_ended; static const int DEAD = 0x0DEAD;
extern "C" void* __fastcall SetThemes(int* to, void*, const int* from) { ++g_calls[0]; *to = *from; return to; }
extern "C" void* __fastcall SetSurface(int* to, void*, const int* from) { ++g_calls[1]; *to = *from; return to; }
extern "C" void* __fastcall SetTexture(int* to, void*, const int* from) { ++g_calls[2]; *to = *from; return to; }
extern "C" void* __fastcall SetColours(int* to, void*, const int* from) { ++g_calls[3]; *to = *from; return to; }
extern "C" void __fastcall EndEntry(Entry* e) { CHECK(e->X != DEAD); e->X = DEAD; ++g_ended; }
#pragma comment(linker, "/alternatename:??4?$vector@W4MinimapTheme@CMinimapData@@V?$allocator@W4MinimapTheme@CMinimapData@@@std@@@std@@QAEAAV01@ABV01@@Z=@SetThemes@12")
#pragma comment(linker, "/alternatename:??4CSurface@@QAEAAV0@ABV0@@Z=@SetSurface@12")
#pragma comment(linker, "/alternatename:??4CTexture@@QAEABV0@ABV0@@Z=@SetTexture@12")
#pragma comment(linker, "/alternatename:??4?$vector@VCRGBColour@@V?$allocator@VCRGBColour@@@std@@@std@@QAEAAV01@ABV01@@Z=@SetColours@12")
#pragma comment(linker, "/alternatename:??1CMinimapData@@QAE@XZ=@EndEntry@4")
extern "C" Entry* __fastcall Function(Vec* self, void*, Entry* first, Entry* last);
#pragma comment(linker, "/alternatename:@Function@16=?erase@?$vector@VCMinimapData@@V?$allocator@VCMinimapData@@@std@@@std@@QAEPAVCMinimapData@@PAV3@0@Z")
static bool Is(const Entry* e, int k) { return e->X == k && e->Y == k + 1 && e->Themes[0] == k + 2 && e->Surface[0] == k + 3 && e->Texture[0] == k + 4 && e->Flag == k + 5 && e->Colours[0] == k + 6; }
int main()
{
    CHECK(sizeof(Entry) == 0x3C);
    for (int turn = 0; turn < 4000; ++turn) {
        int n = Random(12), from = Random(n + 1), to = from + Random(n - from + 1), i, key[12]; static Entry item[13]; memset(item, 0x5B, sizeof item); memset(g_calls, 0, sizeof g_calls); g_ended = 0;
        for (i = 0; i < n; ++i) { int k = key[i] = 0x10000 + Random(100000) * 8; Entry* e = &item[i]; e->X = k; e->Y = k + 1; e->Themes[0] = k + 2; e->Surface[0] = k + 3; e->Texture[0] = k + 4; e->Flag = k + 5; e->Colours[0] = k + 6; }
        Vec v = { (char*)item, (char*)(item + n), (char*)(item + 13) }; CHECK(Function(&v, 0, item + from, item + to) == item + from);
        int gone = to - from, left = n - gone; for (i = to; i < n; ++i) key[i - gone] = key[i];
        CHECK(v.First == (char*)item && v.Last == (char*)(item + left) && v.End == (char*)(item + 13) && g_ended == gone); for (i = 0; i < 4; ++i) CHECK(g_calls[i] == n - to);
        for (i = 0; i < left; ++i) CHECK(Is(&item[i], key[i]) && item[i].Themes[1] == 0x5B5B5B5B && item[i].Surface[1] == 0x5B5B5B5B); for (; i < n; ++i) CHECK(item[i].X == DEAD); CHECK(item[n].X == 0x5B5B5B5B);
    }
    printf(g_fails ? "0082cee0_TEST FAIL\n" : "0082cee0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
