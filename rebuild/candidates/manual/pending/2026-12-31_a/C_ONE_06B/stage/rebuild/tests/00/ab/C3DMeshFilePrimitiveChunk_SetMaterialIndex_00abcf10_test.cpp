// Behaviour test for 0x00ABCF10 C3DMeshFilePrimitiveChunk::SetMaterialIndex(long): links the row's object; the row and its callees are bound by their linker names.
#pragma comment(linker, "/alternatename:?resize@?$vector@JV?$allocator@J@std@@@std@@QAEXIABJ@Z=@resize@16")
#pragma comment(linker, "/alternatename:@row@12=?SetMaterialIndex@C3DMeshFilePrimitiveChunk@@QAEXJ@Z")
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) if (!(x)) { printf("FAIL case %d line %d\n", g_case, __LINE__); return 1; }
static int g_case;
static unsigned char g_chunk[0x50]; static long g_store[4]; static int g_resizes, g_bad;
extern "C" void __fastcall resize(long** t, void*, unsigned n, const long* x) { ++g_resizes; if ((unsigned char*)t != g_chunk + 0x2c || n != 1 || *x != 0) ++g_bad; t[0] = g_store + 1; t[1] = g_store + 2; t[2] = g_store + 3; }
extern "C" void __fastcall row(void* t, void*, long index);

int main()
{
    const long values[6] = { 0, 1, -1, 77, 0x7fffffff, 0x12345678 };
    for (g_case = 0; g_case < 6; ++g_case) {
        memset(g_chunk, 0x5A, sizeof g_chunk); for (int i = 0; i < 4; ++i) g_store[i] = -5; g_resizes = g_bad = 0;
        row(g_chunk, 0, values[g_case]);
        CHECK(g_resizes == 1 && g_bad == 0 && g_store[0] == -5 && g_store[1] == values[g_case] && g_store[2] == -5 && g_store[3] == -5);
        for (int k = 0; k < 0x50; ++k) CHECK(k >= 0x2c && k < 0x38 || g_chunk[k] == 0x5A);
    }
    puts("00abcf10_TEST PASS");
    return 0;
}
