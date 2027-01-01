// Behaviour test for 0x006B5B80 CIDrawEnvironmentParams::CThemeChannel::~CThemeChannel: links the row's object. The six arrays are freed, the last one first; an array without a block is left out.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:??0CThemeChannel@CIDrawEnvironmentParams@@QAE@ABU01@@Z=_Never")
#pragma comment(linker, "/alternatename:??4CThemeChannel@CIDrawEnvironmentParams@@QAEAAU01@ABU01@@Z=_Never")
#pragma comment(linker, "/alternatename:?_M_insert_overflow@?$vector@UCThemeChannel@CIDrawEnvironmentParams@@V?$allocator@UCThemeChannel@CIDrawEnvironmentParams@@@std@@@std@@IAEXPAUCThemeChannel@CIDrawEnvironmentParams@@ABU34@ABU__false_type@2@I_N@Z=_Never")
#pragma comment(linker, "/alternatename:@Row@4=??1CThemeChannel@CIDrawEnvironmentParams@@QAE@XZ")
#define WANT(x) do { if (!(x)) { if (++g_bad < 20) printf("line %d: %s\n", __LINE__, #x); } } while (0)
static int g_bad;
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Never() { printf("a function that this row does not call\n"); exit(1); }
struct Block { char* at; size_t size; bool live; };                   // malloc and free of this program: every block is written down, a wrong free is counted
static Block g_blocks[4096]; static int g_order[16], g_frees; static int g_count, g_wrong; static double g_room[32768], g_first[65536]; static size_t g_used, g_firstUsed; static bool g_on;
extern "C" void* __cdecl malloc(size_t size)
{
    if (!g_on) { char* p = (char*)g_first + g_firstUsed; g_firstUsed += (size + 15) & ~15u; return p; }   // the C library's own, before the first NewHeap
    char* at = (char*)g_room + g_used; g_used += (size + 31) & ~15u; memset(at, 0xCD, size);
    Block b = { at, size, true }; g_blocks[g_count++] = b; return at;
}
extern "C" void __cdecl free(void* p)
{
    if (!p || !g_on) return;
    for (int i = 0; i < g_count; ++i) if (g_blocks[i].at == p && g_blocks[i].live) { g_blocks[i].live = false; g_order[g_frees++] = i; memset(p, 0xDD, g_blocks[i].size); return; }
    ++g_wrong;
}
static int Live() { int n = 0; for (int i = 0; i < g_count; ++i) n += g_blocks[i].live; return n; }
static void NewHeap() { if (!g_on) setvbuf(stdout, 0, _IONBF, 0); g_on = true; g_count = g_wrong = 0; g_used = 0; }
struct Array { long* start; long* finish; long* room; }; struct Channel { long id; char colours[0x1A4]; Array arrays[6]; };
extern "C" void __fastcall Row(Channel* self);
int main()
{
    for (int mask = 0; mask < 64; ++mask) { Channel c; int j, want[6], n = 0; NewHeap(); g_frees = 0; memset(&c, 0x44, sizeof c); for (j = 0; j < 6; ++j) { c.arrays[j].start = mask >> j & 1 ? (long*)malloc(8) : 0; } for (j = 6; j-- > 0;) if (mask >> j & 1) { int k = 0; while (g_blocks[k].at != (char*)c.arrays[j].start) ++k; want[n++] = k; }
        Row(&c); WANT(g_frees == n && Live() == 0 && g_wrong == 0); for (j = 0; j < n; ++j) WANT(g_order[j] == want[j]); WANT(c.id == 0x44444444); }
    printf(g_bad ? "006b5b80_TEST FAIL\n" : "006b5b80_TEST PASS\n");
    return g_bad ? 1 : 0;
}
