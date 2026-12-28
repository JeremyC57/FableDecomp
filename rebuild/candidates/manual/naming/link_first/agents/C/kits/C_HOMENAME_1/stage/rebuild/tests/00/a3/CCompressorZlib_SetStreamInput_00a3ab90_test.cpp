// Behaviour test for 0x00A3AB90: CCompressorZlib::SetStreamInput(source, size) -- the input of the zlib stream, and no output
// Next and available bytes on both sides; the rest of the compressor stays.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __fastcall Function(void* compressor, void* edx, const void* source, unsigned long size);
#pragma comment(linker, "/alternatename:@Function@16=?SetStreamInput@CCompressorZlib@@QAEXPBXK@Z")
int main()
{
    char compressor[0x60], want[sizeof compressor], source[4];
    for (int fill = 0; fill < 256; fill += 51) for (int k = 0; k < 2; ++k) {
        memset(compressor, fill, sizeof compressor); memset(want, fill, sizeof want); Function(compressor, 0, k ? source : 0, 12345u << k);
        At<const void*>(want, 0x1C) = k ? source : 0; At<unsigned long>(want, 0x20) = 12345u << k; At<long>(want, 0x28) = 0; At<long>(want, 0x2C) = 0; CHECK(!memcmp(want, compressor, sizeof want));
    }
    printf(g_fails ? "00a3ab90_TEST FAIL\n" : "SETSTREAMINPUT_OK\n");
    return g_fails ? 1 : 0;
}
