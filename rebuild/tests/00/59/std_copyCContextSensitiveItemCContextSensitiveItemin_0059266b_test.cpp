// Behaviour test for 0x0059266B: std::__copy(CTCInventory::CContextSensitiveItem* first, last, result, random access) -- moves the items of 12 bytes one by one, the end of the result is returned
// 0 to 5 items, apart and overlapping towards the front; a range that ends before it starts moves nothing.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
extern "C" long* __fastcall Function(long* first, long* last, long* result, const void* tag, int* distance);
#pragma comment(linker, "/alternatename:@Function@20=??$__copy@PAVCContextSensitiveItem@CTCInventory@@PAV12@H@std@@YIPAVCContextSensitiveItem@CTCInventory@@PAV12@00ABUrandom_access_iterator_tag@0@PAH@Z")
int main()
{
    char* const level = Here();
    long block[60], model[60]; int i; for (int count = -2; count <= 5; ++count) for (int to = 0; to <= 40; to += 3) { if (to > 6 && to < 21 + 3) continue; for (i = 0; i < 60; ++i) block[i] = model[i] = i; int n = count < 0 ? 0 : count * 3;
        for (i = 0; i < n; ++i) model[to + i] = model[6 + i]; CHECK((Dirty(), Function(block + 6, block + 6 + count * 3, block + to, 0, 0)) == block + to + n); CHECK(!memcmp(block, model, sizeof block)); }
    CHECK(Here() == level);
    printf(g_fails ? "0059266b_TEST FAIL\n" : "0059266b_TEST PASS\n");
    return g_fails ? 1 : 0;
}
