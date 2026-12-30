// Behaviour test for 0x0058044A: std::vector<CHeroMarriageInfo>::_M_insert_overflow(position, value, __false_type, n, at the end) -- a new block with n copies of the value at the position
// Vectors of 0 to 4 marriages of 24 bytes, 0 to 6 new ones, every place; "at the end" leaves out what stands behind the position. Blocks of 8 MB: the memory of the process ends if one of them is not given back.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
struct Marriage { long value; long rest[5]; };

extern "C" void __fastcall Function(void* self, void*, Marriage* position, const Marriage* value, const void* tag, unsigned int n, bool at_end);
#pragma comment(linker, "/alternatename:@Function@28=?_M_insert_overflow@?$vector@VCHeroMarriageInfo@@V?$allocator@VCHeroMarriageInfo@@@std@@@std@@IAEXPAVCHeroMarriageInfo@@ABV3@ABU__false_type@2@I_N@Z")
static Marriage* g_vector[4]; static Marriage* g_new; static unsigned int g_n; static int g_copies;
extern "C" void* __fastcall Allocate(void* self, void*, unsigned int n, const void* hint) { CHECK(self == g_vector + 2 && n == g_n && !hint); return g_new = (Marriage*)malloc(n * 24); }
#pragma comment(linker, "/alternatename:?allocate@?$allocator@VCHeroMarriageInfo@@@std@@QAEPAVCHeroMarriageInfo@@IPBX@Z=@Allocate@16")
extern "C" void* __fastcall Copy(Marriage* self, void*, const Marriage* other) { self->value = other->value; ++g_copies; return self; }
#pragma comment(linker, "/alternatename:??0CHeroMarriageInfo@@QAE@ABV0@@Z=@Copy@12")
int main()
{
    char* const level = Here();
    Marriage value; value.value = 77; int size, n, at, i;
    for (size = 0; size <= 4; ++size) for (n = 0; n <= 6; ++n) for (at = 0; at <= size; ++at) for (int end = 0; end < 2; ++end) {
        if (!size && !n) continue; const int tail = end ? 0 : size - at;
        Marriage* old = size ? (Marriage*)malloc(size * 24) : 0; for (i = 0; i < size; ++i) old[i].value = i + 1; g_vector[0] = old; g_vector[1] = g_vector[2] = old + size; g_vector[3] = (Marriage*)0x5A5A5A5A; g_n = size + (size > n ? size : n); g_copies = 0; g_new = 0;
        Dirty(); Function(g_vector, 0, old + at, &value, 0, n, end != 0);
        CHECK(g_vector[0] == g_new && g_new && g_vector[1] == g_new + at + n + tail && g_vector[2] == g_new + g_n && g_vector[3] == (Marriage*)0x5A5A5A5A && g_copies == at + n + tail);
        for (i = 0; i < at + n + tail; ++i) CHECK(g_new[i].value == (i < at ? i + 1 : i < at + n ? 77 : i - n + 1)); free(g_new);
    }
    for (i = 0; i < 600 && !g_fails; ++i) { g_vector[0] = (Marriage*)malloc(0x800000); if (!g_vector[0]) { CHECK(!"no memory"); break; } g_vector[1] = g_vector[2] = g_vector[0] + 1; g_n = 2; (Dirty(), Function(g_vector, 0, g_vector[1], &value, 0, 1, true)); free(g_vector[0]); }
    CHECK(Here() == level);
    printf(g_fails ? "0058044a_TEST FAIL\n" : "0058044a_TEST PASS\n");
    return g_fails ? 1 : 0;
}
