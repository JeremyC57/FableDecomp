// Behaviour test of 0x0040FEF0, CPersistTraits<ETutorialCategory>::TransferBinaryIn, run on the row's own object.
// Expected from the code of Fable.exe: the value is read at the stream's pointer when the chunk still holds 4 bytes, else by the overflow reader; position, pointer and the bytes left of the
// chunk move by 4. When position + 4 leaves the range 0 to 0x7FFFFFFF nothing is read and the stream stays (the value is then an unset local, so it is not compared). Nothing else changes.
#include <malloc.h>
#include <stdio.h>
#include <string.h>
typedef unsigned long D;
static int g_fails;
#define CHECK(c) do { if (!(c)) { if (++g_fails < 20) printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static char g_bytes[16], g_stream[0x1C], g_value[12]; static int g_overflows;
extern "C" void __fastcall Overflow(char* s, D, char* to, long n) { CHECK(s == g_stream && n == 4 && At<long>(s, 0x14) < 4); ++g_overflows; memcpy(to, "over", 4); }
#pragma comment(linker, "/alternatename:?ReadWithSrcChunkOverflow@CDataInputStream@@AAEXPAEJ@Z=@Overflow@16")
extern "C" void __fastcall Function(void* traits, D, void* stream, void* value);
#pragma comment(linker, "/alternatename:@Function@16=?TransferBinaryIn@?$CPersistTraits@W4ETutorialCategory@@@@QAEXAAVCMemoryDataInputStream@@AAW4ETutorialCategory@@@Z")
int main()
{
    static const unsigned long places[] = { 0, 4, 100, 0x7FFFFFF7, 0x7FFFFFFB, 0x7FFFFFFC, 0x7FFFFFFF, 0x80000000, 0xFFFFFFFB, 0xFFFFFFFC, 0xFFFFFFFF };
    for (int i = 0; i < 16; ++i) g_bytes[i] = (char)(0x91 + 7 * i);
    for (int p = 0; p < 11; ++p) for (long left = -1; left < 9; ++left) {
        char before[0x1C]; memset(g_stream, 0x5B, sizeof g_stream); memset(g_value, 0x5B, sizeof g_value); At<unsigned long>(g_stream, 4) = places[p]; At<char*>(g_stream, 0xC) = g_bytes + 3; At<long>(g_stream, 0x14) = left;
        memcpy(before, g_stream, sizeof before); g_overflows = 0; unsigned long next = places[p] + 4; bool inside = next <= 0x7FFFFFFF;   // the sum is one of 32 bits
        char* level = (char*)_alloca(16); Function(0, 0, g_stream, g_value + 4); CHECK(level - (char*)_alloca(16) == 16);
        CHECK(g_overflows == (inside && left < 4));
        if (inside && left >= 4) { At<unsigned long>(before, 4) += 4; At<char*>(before, 0xC) += 4; At<long>(before, 0x14) -= 4; }
        CHECK(!memcmp(before, g_stream, sizeof before)); if (inside) CHECK(!memcmp(g_value + 4, left < 4 ? "over" : g_bytes + 3, 4));
        for (int i = 0; i < 12; ++i) if (i < 4 || i >= 8) CHECK(g_value[i] == 0x5B);
    }
    printf(g_fails ? "FAIL\n" : "0040fef0_TEST PASS\n"); return g_fails ? 1 : 0;
}
