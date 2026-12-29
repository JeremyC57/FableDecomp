// Behaviour test for 0x00C27EA0: PKCHandleBasedMemoryPool::CreateArea(address, size, prev, next)
// The header field by field, with and without neighbours, whose links point at the new area.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void* __fastcall Function(void* self, void*, void* address, unsigned long size, void* prev, void* next);
#pragma comment(linker, "/alternatename:@Function@24=?CreateArea@PKCHandleBasedMemoryPool@@AAEPAVCHeader@1@PAXKPAV21@1@Z")
static long g_area[9], g_prev[8], g_next[8];
int main()
{
    for (int k = 0; k < 4; ++k) {
        memset(g_area, 0x5A, sizeof g_area); memset(g_prev, 0x5A, sizeof g_prev); memset(g_next, 0x5A, sizeof g_next); void* prev = k & 1 ? g_prev : 0; void* next = k & 2 ? g_next : 0; CHECK(Function(0, 0, g_area, 0x120, prev, next) == g_area);
        CHECK(g_area[2] == 0x100 && At<short>(g_area, 0xc) == 0 && At<char>(g_area, 0xe) == 'N' && g_area[6] == (long)prev && g_area[7] == (long)next && g_area[8] == 0x5A5A5A5A);
        CHECK(g_prev[7] == (k & 1 ? (long)g_area : 0x5A5A5A5A) && g_next[6] == (k & 2 ? (long)g_area : 0x5A5A5A5A) && g_prev[6] == 0x5A5A5A5A && g_next[7] == 0x5A5A5A5A);
        CHECK(g_area[0] == 0 && At<char>(g_area, 0xf) == 0 && g_area[1] == 0x5A5A5A5A && g_area[4] == 0x5A5A5A5A && g_area[5] == 0x5A5A5A5A);              // handle and list links stay as they were
    }
    printf(g_fails ? "00c27ea0_TEST FAIL\n" : "00c27ea0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
