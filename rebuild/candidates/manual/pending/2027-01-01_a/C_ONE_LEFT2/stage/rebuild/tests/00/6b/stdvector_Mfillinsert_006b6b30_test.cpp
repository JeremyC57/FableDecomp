// Behaviour test for 0x006B6B30 vector<CIDrawEnvironmentParams::CThemeChannel>::_M_fill_insert: links the row's object. Every size, place, number and room: the new channels stand at the place, the old ones in order round them, and each channel has arrays of its own afterwards (Fable.exe copies and assigns with the class's functions, 0x006B6010 and 0x006B6180); without room it is left to _M_insert_overflow.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:??0CThemeChannel@CIDrawEnvironmentParams@@QAE@ABU01@@Z=@Copy@12")
#pragma comment(linker, "/alternatename:??4CThemeChannel@CIDrawEnvironmentParams@@QAEAAU01@ABU01@@Z=@Assign@12")
#pragma comment(linker, "/alternatename:?_M_insert_overflow@?$vector@UCThemeChannel@CIDrawEnvironmentParams@@V?$allocator@UCThemeChannel@CIDrawEnvironmentParams@@@std@@@std@@IAEXPAUCThemeChannel@CIDrawEnvironmentParams@@ABU34@ABU__false_type@2@I_N@Z=@Overflow@28")
#pragma comment(linker, "/alternatename:@Row@20=?_M_fill_insert@?$vector@UCThemeChannel@CIDrawEnvironmentParams@@V?$allocator@UCThemeChannel@CIDrawEnvironmentParams@@@std@@@std@@QAEXPAUCThemeChannel@CIDrawEnvironmentParams@@IABU34@@Z")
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
struct Vector { Channel *start, *finish, *room; }; static Vector g_vector; static int g_overflows; static Channel* g_place; static const Channel* g_value; static unsigned int g_n;
extern "C" void __fastcall Overflow(Vector* self, int, Channel* place, const Channel* value, const void* tag, unsigned int n, unsigned long atend) { WANT(self == &g_vector && place == g_place && value == g_value && tag != 0 && n == g_n && (atend & 0xff) == 0); ++g_overflows; }
extern "C" void __fastcall Row(Vector* self, int, Channel* place, unsigned int n, const Channel* value);
int main()
{
    for (int size = 0; size < 5; ++size) for (int room = 0; room < 5; ++room) for (int at = 0; at <= size; ++at) for (int n = 0; n < 5; ++n) for (int from = -1; from < size; ++from) {
        static Channel other; int i; NewHeap(); memset(g_raw, 0xEE, sizeof g_raw); memset(g_alive, 0, sizeof g_alive); g_overflows = 0; long want[12]; int count = 0;
        for (i = 0; i < size; ++i) { Make(g_rows + i, 100 + i); g_alive[i] = true; } Make(&other, 7); g_vector.start = g_rows; g_vector.finish = g_rows + size; g_vector.room = g_rows + size + room;
        g_place = g_rows + at; g_value = from < 0 ? &other : g_rows + from; g_n = n; long id = g_value->id; bool fits = n <= room;
        for (i = 0; i < at; ++i) want[count++] = 100 + i; if (fits) for (i = 0; i < n; ++i) want[count++] = id; for (i = at; i < size; ++i) want[count++] = 100 + i;
        Row(&g_vector, 0, g_place, n, g_value);
        WANT(g_overflows == !fits && g_vector.start == g_rows && g_vector.finish == g_rows + count && g_vector.room == g_rows + size + room && g_wrong == 0 && Live() == 6 * (count + 1) && Own(other, 7));
        for (i = 0; i < 12; ++i) WANT(g_alive[i] == (i < count)); for (i = 0; i < count; ++i) { WANT(Own(g_rows[i], want[i])); for (int k = 0; k < i; ++k) for (int j = 0; j < 36; ++j) WANT(g_rows[i].arrays[j / 6].start != g_rows[k].arrays[j % 6].start); }
        for (i = size; i < count; ++i) WANT(g_rows[i].colours[0] == 0); if (g_bad) break;
    }
    printf(g_bad ? "006b6b30_TEST FAIL\n" : "006b6b30_TEST PASS\n");
    return g_bad ? 1 : 0;
}
