// Behaviour test for 0x006AEB10: CDefString::EqualsCaseInsensitive(text) -- the text of the definition string and a CCharString, upper and lower case alike
// Pairs of texts that agree, differ in case, in length or in one letter; a string without data counts as empty.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
extern "C" bool __fastcall Function(const long* self, void* edx, const void* text);
#pragma comment(linker, "/alternatename:@Function@12=?EqualsCaseInsensitive@CDefString@@QBE_NABVCCharString@@@Z")
static const char* const g_texts[] = { "", "a", "A", "GHOSTLY_SWORD", "ghostly_sword", "Ghostly_Swore", "GHOSTLY_SWORD2", "[", "{" };
extern "C" { char g_null[4]; char g_table[4]; }
extern "C" const char* __fastcall GetChars(void* table, void*, long index) { CHECK(table == g_table); return g_texts[index - 100]; }
#pragma comment(linker, "/alternatename:?NullChar@CCharString@@1DB=_g_null")
#pragma comment(linker, "/alternatename:?GDefStringTable@@3VCDefStringTable@@A=_g_table")
#pragma comment(linker, "/alternatename:?GetStringAsCharArray@CDefStringTable@@QBEPBDJ@Z=@GetChars@12")
int main()
{
    for (long i = 0; i < 9; ++i) for (int k = -1; k < 9; ++k) {
        long self = 100 + i; const char* chars[2] = { k < 0 ? 0 : g_texts[k], 0 }; const void* text = k < 0 ? 0 : chars;
        bool same = !_stricmp(g_texts[i], k < 0 ? "" : g_texts[k]); CHECK(Function(&self, 0, &text) == same); CHECK(self == 100 + i);
    }
    printf(g_fails ? "006aeb10_TEST FAIL\n" : "006aeb10_TEST PASS\n");
    return g_fails ? 1 : 0;
}
