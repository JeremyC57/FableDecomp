// Behaviour test for 0x00B8FAD0: CEnginePrimitiveTypeInfo::RegisterPrimitiveManager(CEnginePrimitiveManager*) -- the manager names its types and stands for each of them afterwards
// Other entries stay; the list that the manager filled is freed (4,000 lists of one megabyte would not fit into the address space).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" void __fastcall Function(void* self, void*, void* manager);
#pragma comment(linker, "/alternatename:@Function@12=?RegisterPrimitiveManager@CEnginePrimitiveTypeInfo@@QAEXPAVCEnginePrimitiveManager@@@Z")
static long g_types[8], g_count, g_capacity; static void* g_table[3]; static void** g_manager = g_table;
static void __fastcall Wrong() { CHECK(!"wrong slot"); }
static void __fastcall Supported(void* self, void*, long** list) { CHECK(self == &g_manager && !list[0] && !list[1] && !list[2]); if (!g_capacity) return; list[0] = (long*)malloc(g_capacity); if (!list[0]) { CHECK(!"no memory"); return; } memcpy(list[0], g_types, g_count * 4); list[1] = list[0] + g_count; list[2] = list[0] + g_capacity / 4; }
int main()
{
    void* info[0x36]; int i, k; g_table[0] = g_table[1] = (void*)Wrong; g_table[2] = (void*)Supported; g_capacity = 64;
    for (k = 0; k <= 8; ++k) { memset(info, 0x5A, sizeof info); g_count = k; for (i = 0; i < 8; ++i) g_types[i] = (i * 13) % 47; Function(info, 0, &g_manager);
        for (i = 0; i < 0x36; ++i) { bool named = false; for (int j = 0; j < k; ++j) if (g_types[j] + 4 == i) named = true; CHECK(info[i] == (named ? (void*)&g_manager : (void*)0x5A5A5A5A)); } }
    g_capacity = 0; memset(info, 0, sizeof info); Function(info, 0, &g_manager); for (i = 0; i < 0x36; ++i) CHECK(!info[i]);
    g_capacity = 0x100000; g_count = 1; for (k = 0; k < 4000 && !g_fails; ++k) Function(info, 0, &g_manager);
    printf(g_fails ? "00b8fad0_TEST FAIL\n" : "00b8fad0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
