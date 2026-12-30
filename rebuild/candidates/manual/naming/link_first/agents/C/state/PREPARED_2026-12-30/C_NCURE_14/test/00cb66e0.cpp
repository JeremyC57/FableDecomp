// Links the row's object: std::__median(a, b, c, less) for pair<CCharString, CScriptInfo>. Every triple of names from an empty one, four strings and a second string object of equal text: the entry in the middle, by the
// order of STLport's questions where names are equal.
#include <cstdio>
#include <cstring>
#include <cstdlib>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct Text { const char* Chars; };
struct Entry { const Text* Name; unsigned long Info; };
extern "C" const Entry* __fastcall Row(const Entry* a, const Entry* b, const Entry* c, int less);
#pragma comment(linker, "/alternatename:@Row@16=??$__median@U?$pair@VCCharString@@VCScriptInfo@@@std@@V?$CKeyPairCompareLess@VCCharString@@VCScriptInfo@@@@@std@@YIABU?$pair@VCCharString@@VCScriptInfo@@@0@ABU10@00V?$CKeyPairCompareLess@VCCharString@@VCScriptInfo@@@@@Z")
static bool Less(const Entry& a, const Entry& b) { return a.Name != b.Name && b.Name && (!a.Name || std::strcmp(a.Name->Chars, b.Name->Chars) < 0); }
int main()
{
    static const Text text[5] = { { "a" }, { "ab" }, { "b" }, { "ab" }, { "" } }; const Text* names[6] = { 0, &text[0], &text[1], &text[2], &text[3], &text[4] }; int i, j, k;
    for (i = 0; i < 6; ++i) for (j = 0; j < 6; ++j) for (k = 0; k < 6; ++k) {
        Entry a = { names[i], 1 }, b = { names[j], 2 }, c = { names[k], 3 };
        const Entry* want = Less(a, b) ? (Less(b, c) ? &b : Less(a, c) ? &c : &a) : Less(a, c) ? &a : Less(b, c) ? &c : &b;
        CHECK(Row(&a, &b, &c, 0) == want);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00cb66e0_TEST PASS\n");
    return 0;
}
