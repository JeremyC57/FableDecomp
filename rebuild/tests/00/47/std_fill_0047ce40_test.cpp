// Behaviour test for 0x0047CE40, std::fill(first, last, value) for bytes. It links the row's object.
#include <cstdio>
#include <cstring>

#pragma comment(linker, "/alternatename:@Run@12=?fill@std@@YIXPAE0ABE@Z")

extern "C" void __fastcall Run(unsigned char* first, unsigned char* last, const unsigned char& value);
#define CHECK(x) if (!(x)) { std::printf("0047ce40_TEST FAIL line %d\n", __LINE__); return 1; }

int main()
{
    static const unsigned char values[5] = { 0xAB, 0x00, 0xFF, 0x7F, 0x80 };
    for (int v = 0; v < 5; ++v)
        for (int start = 0; start < 8; ++start)
            for (int length = 0; length <= 40; ++length) {      // every remainder of the 4-byte step, every alignment, the empty range
                unsigned char got[64], want[64];
                for (int i = 0; i < 64; ++i) got[i] = want[i] = (unsigned char)(i * 7 + 3);
                for (int i = 0; i < length; ++i) want[start + i] = values[v];
                Run(got + start, got + start + length, values[v]);
                CHECK(!std::memcmp(got, want, 64));
            }
    unsigned char own[8] = { 1, 2, 3, 4, 5, 6, 7, 8 };      // the value lies in the range itself: it is read before the first write
    Run(own, own + 8, own[5]);
    for (int i = 0; i < 8; ++i) CHECK(own[i] == 6);
    std::printf("0047ce40_TEST PASS\n");
    return 0;
}
