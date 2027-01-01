// Behaviour test for 0x005BB4E6 vector<EClothingSuitPart>::_M_insert_overflow: links the row's object. The new block has room for the old number plus the larger of it and the count; the old block is freed.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:@Row@28=?_M_insert_overflow@?$vector@W4EClothingSuitPart@@V?$allocator@W4EClothingSuitPart@@@std@@@std@@IAEXPAW4EClothingSuitPart@@ABW43@ABU__false_type@2@I_N@Z")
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
struct Vector { long *first, *last, *end; };
extern "C" void __fastcall Row(Vector* self, int, long* place, const long* value, const void* tag, unsigned int count, unsigned long atEnd);
int main()
{
    for (int size = 0; size < 6; ++size) for (int at = 0; at <= size; ++at) for (int count = 1; count < 9; ++count) for (int end = 0; end < 2; ++end) {
        if (end && at != size) continue;
        NewHeap(); Vector v; long value = -7, i; v.first = size ? (long*)malloc(4 * size) : 0; v.last = v.end = v.first + size; for (i = 0; i < size; ++i) v.first[i] = 100 + i; long* old = v.first;
        Row(&v, 0, v.first + at, &value, 0, count, end); int room = size + (size > count ? size : count), now = end ? size + count : size + count;
        WANT(v.end - v.first == room && v.last - v.first == now && v.first != old && Live() == 1 && !g_wrong); for (i = 0; i < now; ++i) WANT(v.first[i] == (i < at ? 100 + i : i < at + count ? -7 : 100 + i - count));
    }
    printf(g_bad ? "005bb4e6_TEST FAIL\n" : "005bb4e6_TEST PASS\n");
    return g_bad ? 1 : 0;
}
