// Behaviour test for 0x0046C5F8: std::vector<CObjectFamilyEntry>::_M_insert_overflow(position, value, __false_type, n, at the end) -- a new block with n values at the position
// Vectors of 0 to 4 elements of 8 bytes, 0 to 6 new ones, every place. Blocks of 8 MB: the memory of the process ends if one of them is not given back.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
extern "C" void __fastcall Function(void* self, void*, long* position, const long* value, const void* tag, unsigned int n, bool at_end);
#pragma comment(linker, "/alternatename:@Function@28=?_M_insert_overflow@?$vector@VCObjectFamilyEntry@@V?$allocator@VCObjectFamilyEntry@@@std@@@std@@IAEXPAVCObjectFamilyEntry@@ABV3@ABU__false_type@2@I_N@Z")
int main()
{
    char* const level = Here();
    long* vector[4]; const long value[2] = { 77, 88 }; int size, n, at, i;
    for (size = 0; size <= 4; ++size) for (n = 0; n <= 6; ++n) for (at = 0; at <= size; ++at) for (int end = 0; end < 2; ++end) {
        if (end && at != size) continue;
        long* old = size ? (long*)malloc(size * 8) : 0; for (i = 0; i < size * 2; ++i) old[i] = i + 1; vector[0] = old; vector[1] = vector[2] = old + size * 2; vector[3] = (long*)0x5A5A5A5A;
        Dirty(); Function(vector, 0, old + at * 2, value, 0, n, end != 0); const int capacity = size + (size > n ? size : n);
        CHECK(!vector[0] == !capacity && vector[1] == vector[0] + (size + n) * 2 && vector[2] == vector[0] + capacity * 2 && vector[3] == (long*)0x5A5A5A5A && (!capacity || _msize(vector[0]) == (unsigned int)capacity * 8));
        for (i = 0; i < size + n; ++i) { const int from = i < at ? i : i - n; const long a = i >= at && i < at + n ? 77 : from * 2 + 1, b = i >= at && i < at + n ? 88 : from * 2 + 2; CHECK(vector[0][i * 2] == a && vector[0][i * 2 + 1] == b); }
        free(vector[0]);
    }
    for (i = 0; i < 600 && !g_fails; ++i) { vector[0] = (long*)malloc(0x800000); if (!vector[0]) { CHECK(!"no memory"); break; } vector[1] = vector[2] = vector[0] + 2; (Dirty(), Function(vector, 0, vector[1], value, 0, 1, true)); free(vector[0]); }
    CHECK(Here() == level);
    printf(g_fails ? "0046c5f8_TEST FAIL\n" : "0046c5f8_TEST PASS\n");
    return g_fails ? 1 : 0;
}
