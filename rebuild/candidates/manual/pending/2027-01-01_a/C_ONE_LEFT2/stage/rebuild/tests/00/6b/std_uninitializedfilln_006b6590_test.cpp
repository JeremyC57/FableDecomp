// Behaviour test for 0x006B6590 std::uninitialized_fill_n over CIDrawEnvironmentParams::CThemeChannel: links the row's object. n channels are built one after the other with the copy constructor 0x006B6010; the place behind the last one is returned.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:??0CThemeChannel@CIDrawEnvironmentParams@@QAE@ABU01@@Z=@Copy@12")
#pragma comment(linker, "/alternatename:??4CThemeChannel@CIDrawEnvironmentParams@@QAEAAU01@ABU01@@Z=_Never")
#pragma comment(linker, "/alternatename:?_M_insert_overflow@?$vector@UCThemeChannel@CIDrawEnvironmentParams@@V?$allocator@UCThemeChannel@CIDrawEnvironmentParams@@@std@@@std@@IAEXPAUCThemeChannel@CIDrawEnvironmentParams@@ABU34@ABU__false_type@2@I_N@Z=_Never")
#pragma comment(linker, "/alternatename:@Row@12=??$uninitialized_fill_n@PAUCThemeChannel@CIDrawEnvironmentParams@@IU12@@std@@YIPAUCThemeChannel@CIDrawEnvironmentParams@@PAU12@IABU12@@Z")
#define WANT(x) do { if (!(x)) { if (++g_bad < 20) printf("line %d: %s\n", __LINE__, #x); } } while (0)
static int g_bad;
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Never() { printf("a function that this row does not call\n"); exit(1); }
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
struct Array { long* start; long* finish; long* room; }; struct Channel { long id; char colours[0x1A4]; Array arrays[6]; };
static char g_raw[12 * sizeof(Channel)]; static Channel* const g_rows = (Channel*)g_raw; static bool g_alive[12]; static int g_copies, g_assigns;
static int Place(const void* p) { int k = (int)(((const char*)p - g_raw) / (int)sizeof(Channel)); return p >= g_raw && p < g_raw + sizeof g_raw && p == g_rows + k ? k : -1; }
static void Make(Channel* c, long id) { memset(c, 0, sizeof *c); c->id = id; for (int j = 0; j < 6; ++j) { Array& a = c->arrays[j]; a.start = (long*)malloc(4); *a.start = id * 8 + j; a.finish = a.room = a.start + 1; } }
static bool Own(const Channel& c, long id)                            // the number, and six blocks of its own with the right words
{
    if (c.id != id) return false;
    for (int j = 0; j < 6; ++j) { int k = 0; while (k < g_count && !(g_blocks[k].live && g_blocks[k].at == (char*)c.arrays[j].start)) ++k; if (k == g_count || *c.arrays[j].start != id * 8 + j) return false; }
    return true;
}
extern "C" void* __fastcall Copy(Channel* self, int, const Channel* other) { int k = Place(self); if (k >= 0) { WANT(!g_alive[k]); g_alive[k] = true; } ++g_copies; Make(self, other->id); return self; }
extern "C" void* __fastcall Assign(Channel* self, int, const Channel* other) { int k = Place(self); WANT(k >= 0 && g_alive[k] && Own(*other, other->id)); ++g_assigns; self->id = other->id; for (int j = 0; j < 6; ++j) *self->arrays[j].start = *other->arrays[j].start; return self; }
extern "C" Channel* __fastcall Row(Channel* first, unsigned int n, const Channel* value);
int main()
{
    for (int n = 0; n < 6; ++n) { static Channel other; int i; NewHeap(); memset(g_raw, 0xEE, sizeof g_raw); memset(g_alive, 0, sizeof g_alive); g_copies = 0; Make(&other, 7); WANT(Row(g_rows + 1, n, &other) == g_rows + 1 + n && g_copies == n && Live() == 6 * (n + 1)); for (i = 0; i < 12; ++i) WANT(g_alive[i] == (i >= 1 && i <= n)); for (i = 1; i <= n; ++i) WANT(Own(g_rows[i], 7)); WANT(Own(other, 7)); }
    printf(g_bad ? "006b6590_TEST FAIL\n" : "006b6590_TEST PASS\n");
    return g_bad ? 1 : 0;
}
