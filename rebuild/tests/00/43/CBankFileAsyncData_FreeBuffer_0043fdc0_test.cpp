// Behaviour test for 0x0043FDC0 ~_Deque_base<CSubtitleRenderer::CSetTextInfo>: frees the nodes from the start node to the finish node, then the map: links the row's object; the row and its callees are bound by their linker names.
#pragma comment(linker, "/alternatename:@row@4=?dtor_0043fdc0@T@@QAEXXZ")
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#define CHECK(x) if (!(x)) { printf("FAIL case %d line %d\n", g_case, __LINE__); return 1; }
static int g_case;
static void* g_freed[64]; static int g_frees;
extern "C" void __cdecl free(void* p) { if (g_frees < 64) g_freed[g_frees] = p; ++g_frees; }   // the program's only free: it records and keeps the block
static int Freed(const void* p) { int n = 0; for (int i = 0; i < g_frees && i < 64; ++i) if (g_freed[i] == p) ++n; return n; }
extern "C" void __fastcall row(void** deque);

int main()
{
    for (int s = 0; s < 8; ++s) for (int f = s; f < 8; ++f) {
        ++g_case;
        void* nodes[8]; void** map = (void**)malloc(sizeof nodes); for (int i = 0; i < 8; ++i) map[i] = nodes[i] = malloc(40 + i);
        void* d[12]; for (int k = 0; k < 12; ++k) d[k] = (void*)(0x1000 + k); d[3] = map + s; d[7] = map + f; d[8] = map;
        g_frees = 0; row(d);
        CHECK(g_frees == f - s + 2 && g_freed[g_frees - 1] == map);
        for (int n = 0; n < 8; ++n) CHECK(Freed(nodes[n]) == (n >= s && n <= f) && map[n] == nodes[n]);
        for (int m = 0; m < 12; ++m) CHECK(m == 3 || m == 7 || m == 8 || d[m] == (void*)(0x1000 + m));
    }
    void* node = malloc(16); void* map1[1] = { node }; void* e[9]; memset(e, 0, sizeof e); e[3] = e[7] = map1;   // no map: nothing is freed
    g_frees = 0; row(e); CHECK(g_frees == 0);
    puts("PASS_0043fdc0");
    return 0;
}
