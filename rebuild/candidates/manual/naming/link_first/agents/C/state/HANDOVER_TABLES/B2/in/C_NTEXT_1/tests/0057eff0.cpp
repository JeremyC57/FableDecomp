// Behaviour test for 0x0057EFF0: std::allocator<CHeroMarriageInfo>::allocate(unsigned int n, const void*) -- memory for n elements of 24 bytes
// The size of the block; none for 0 elements.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
extern "C" void* __fastcall Function(void* self, void*, unsigned int n, const void* hint);
#pragma comment(linker, "/alternatename:@Function@16=?allocate@?$allocator@VCHeroMarriageInfo@@@std@@QAEPAVCHeroMarriageInfo@@IPBX@Z")
int main()
{
    char* const level = Here();
    long allocator = 0; CHECK(!(Dirty(), Function(&allocator, 0, 0, 0))); for (unsigned int n = 1; n < 40; ++n) { void* block = (Dirty(), Function(&allocator, 0, n, 0)); CHECK(block && _msize(block) == n * 24); free(block); } CHECK(!allocator);
    CHECK(Here() == level);
    printf(g_fails ? "0057eff0_TEST FAIL\n" : "0057eff0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
