// Behaviour test for 0x009BAA10: CPersistContext::Init(string, definition manager) -- a context that saves as text into the string
// Four fields are set: the definition manager, no check sum, the mode, the string; the rest stays.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* context, void* edx, void* string, const void* manager);
#pragma comment(linker, "/alternatename:@Function@16=?Init@CPersistContext@@QAEXAAVCCharString@@PBVCDefinitionManager@@@Z")
int main()
{
    char context[0x40], want[sizeof context], string[4], manager[4];
    for (int fill = 0; fill < 256; fill += 51) for (int k = 0; k < 2; ++k) {
        memset(context, fill, sizeof context); memset(want, fill, sizeof want); Function(context, 0, string, k ? manager : 0);
        At<void*>(want, 0) = k ? manager : 0; want[0x15] = 0; At<long>(want, 0x18) = 1; At<void*>(want, 0x20) = string; CHECK(!memcmp(context, want, sizeof want));
    }
    printf(g_fails ? "009baa10_TEST FAIL\n" : "PERSISTINIT_OK\n");
    return g_fails ? 1 : 0;
}
