// Behaviour test for 0x005B3440, CDefString::operator==(const char*), linked with the row's object: the string of the global table under TablePos is asked for
// once and compared with the text; equal strings only give true, whatever their length and wherever they differ.
#include <stdio.h>

extern "C" bool __fastcall Equal(const void* self, int, const char* text);
#pragma comment(linker, "/alternatename:@Equal@12=??8CDefString@@QBE_NPBD@Z")

extern "C" int Table[8] = { 0 };
#pragma comment(linker, "/alternatename:?GDefStringTable@@3VCDefStringTable@@A=_Table")
static const char* Current; static int Calls, Wrong;
extern "C" const char* __fastcall GetString(const void* table, int, long id)
{
    ++Calls;
    if (table != Table || id != 0x1234567) ++Wrong;
    return Current;
}
#pragma comment(linker, "/alternatename:?GetStringAsCharArray@CDefStringTable@@QBEPBDJ@Z=@GetString@12")

int main()
{
    // Pairs that differ at an even and at an odd place, by length, and by the top bit.
    static const char* const Text[] = { "", "a", "b", "ab", "ac", "bb", "abc", "abd", "abcd", "abce", "abcdefgh", "abcdefgi", "abcdefg", "xbcdefgh", "\xe1", "a\x80" };
    const int n = sizeof(Text) / sizeof(Text[0]);
    long self[2] = { 0x1234567, -1 };
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j) {
            char copy[16]; int k = 0; do copy[k] = Text[j][k]; while (Text[j][k++]);   // another address, so that only the characters can be equal
            Current = Text[i]; Calls = Wrong = 0;
            bool r = Equal(self, 0, copy);
            if ((r ? 1 : 0) != (i == j) || *(unsigned char*)&r > 1) { printf("FAIL %d %d gives %d\n", i, j, r); return 1; }
            if (Calls != 1 || Wrong) { printf("FAIL %d %d calls %d wrong %d\n", i, j, Calls, Wrong); return 2; }
        }
    if (self[0] != 0x1234567 || self[1] != -1) { printf("FAIL the object changed\n"); return 3; }
    printf("005b3440_TEST PASS\n");
    return 0;
}
