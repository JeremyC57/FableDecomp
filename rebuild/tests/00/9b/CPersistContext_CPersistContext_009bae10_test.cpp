// Behaviour test for 0x009BAE10: CPersistContext::CPersistContext(string) -- a context that saves as text into a string
// Every byte of the context: the four members that are set, and the others as they were. The function returns the context; nothing is written to the string.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void* __fastcall Function(void* context, void* edx, void* string);
#pragma comment(linker, "/alternatename:@Function@12=??0CPersistContext@@QAE@AAVCCharString@@@Z")
int main()
{
    for (int fill = 0; fill < 256; fill += 51) for (int k = 0; k < 2; ++k) {
        unsigned char context[0x40], want[sizeof context], string[8]; memset(context, fill, sizeof context); memset(want, fill, sizeof want); memset(string, 0x77, sizeof string); void* text = k ? string : string + 4;
        At<void*>(want, 0) = 0; want[0x15] = 0; At<long>(want, 0x18) = 1; At<void*>(want, 0x20) = text;
        CHECK(Function(context, 0, text) == context); CHECK(!memcmp(want, context, sizeof want)); for (int i = 0; i < 8; ++i) CHECK(string[i] == 0x77);
    }
    printf(g_fails ? "009bae10_TEST FAIL\n" : "009bae10_TEST PASS\n");
    return g_fails ? 1 : 0;
}
