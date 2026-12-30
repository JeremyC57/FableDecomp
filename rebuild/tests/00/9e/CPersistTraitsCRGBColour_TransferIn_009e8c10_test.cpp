// Links the row's object: CPersistTraits<CRGBColour>::TransferIn(context, parser, colour). Two forms: `.R number` (one channel, also G, B and A) and `CRGBColour(number, number, number, number)`; reading stops at the first sign that does not fit, an
// unknown channel or command is reported. The parser is a list of items here: its members, CCharString's, the reading of a number and PersistError are bound here.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
typedef const char* const* String;                                                     // CCharString: one word, the address of the text's address, 0 for a string without characters
struct Item { int Symbol; const char* Text; long Number; };                              // Text 0: a string without characters when it is read as text
static const Item* g_items = 0; static int g_n = 0, g_at = 0, g_strings = 0, g_errors = 0; static char g_error[64]; static char g_context, g_parser;
static const Item& Take() { static const Item end = { 0, "", 0 }; CHECK(g_at < g_n); return g_at < g_n ? g_items[g_at++] : end; }
extern "C" int __fastcall Peek(void* self, int) { CHECK(self == &g_parser); return g_at < g_n && g_items[g_at].Symbol ? 1 : 2; }
extern "C" String* __fastcall ReadSymbol(void* self, int, String* result) { CHECK(self == &g_parser); ++g_strings; const Item& i = Take(); *result = i.Text ? &i.Text : 0; return result; }
extern "C" String* __fastcall ReadString(void* self, int, String* result) { CHECK(self == &g_parser); ++g_strings; const Item& i = Take(); *result = i.Text ? &i.Text : 0; return result; }
extern "C" void __fastcall ReadLong(void* context, void* parser, long* value) { CHECK(context == &g_context && parser == &g_parser); const Item& i = Take(); CHECK(i.Text != 0 && i.Text[0] == '#'); *value = i.Number; }
extern "C" String* __fastcall StringMake(String* self, int, const char* text, long size) { static const char* made; CHECK(size == -1); ++g_strings; made = text; *self = &made; return self; }
extern "C" void __fastcall StringGone(String* self, int) { static const char* const gone = "gone"; --g_strings; *self = &gone; }
extern "C" void __fastcall PersistError(void* self, int, const void* parser, const String* text) { CHECK(self == &g_context && parser == &g_parser); ++g_errors; std::strcpy(g_error, **text); }
extern "C" void __fastcall Row(const void* self, int, void* context, void* parser, unsigned char* colour);
#pragma comment(linker, "/alternatename:@Row@20=?TransferIn@?$CPersistTraits@VCRGBColour@@@@QAEXAAVCPersistContext@@AAVCStringParser@@AAVCRGBColour@@@Z")
#pragma comment(linker, "/alternatename:?PeekNextItemType@CStringParser@@QAE?AW4EParsedItemType@@XZ=@Peek@8")
#pragma comment(linker, "/alternatename:?ReadAsSymbol@CStringParser@@QAE?AVCCharString@@XZ=@ReadSymbol@12")
#pragma comment(linker, "/alternatename:?ReadAsString@CStringParser@@QAE?AVCCharString@@XZ=@ReadString@12")
#pragma comment(linker, "/alternatename:?TransferIn@CPersistTraitsSLONG@@SIXAAVCPersistContext@@AAVCStringParser@@AAJ@Z=@ReadLong@12")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@StringMake@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringGone@8")
#pragma comment(linker, "/alternatename:?PersistError@CPersistContext@@QBEXABVCStringParser@@ABVCCharString@@@Z=@PersistError@16")
static void Try(const Item* items, int n, int used, const char* colour, const char* error)    // colour: the four bytes B, G, R, A after the call, 'z' where nothing was read
{
    unsigned char mem[8]; int i; std::memset(mem, 'z', sizeof(mem)); g_items = items; g_n = n; g_at = g_strings = g_errors = 0; g_error[0] = 0; char traits; Row(&traits, 0, &g_context, &g_parser, mem + 2);
    CHECK(g_at == used && g_strings == 0); CHECK(std::memcmp(mem + 2, colour, 4) == 0); for (i = 0; i < 2; ++i) CHECK(mem[i] == 'z' && mem[6 + i] == 'z'); CHECK(g_errors == (error != 0) && (error == 0 || std::strcmp(error, g_error) == 0));
}
int main()
{
    static const char* const names[8] = { "R", "G", "B", "A", "r", "RG", "", 0 }; static const char* const one[8] = { "zzaz", "zazz", "azzz", "zzza", "zzzz", "zzzz", "zzzz", "zzzz" }; static const char* const bad[7] = { "", ";", "((", ",,", "(,", ".", 0 }; int i, k, b;
    for (i = 0; i < 8; ++i) { Item t[3] = { { 1, ".", 0 }, { 0, names[i], 0 }, { 0, "#", 0x7700 + 'a' } }; Try(t, 3, i < 4 ? 3 : 2, one[i], i < 4 ? 0 : "Unknown entry in CRGBColour"); }
    for (i = 0; i < 7; ++i) if (i != 5) { Item t[3] = { { 1, bad[i], 0 }, { 0, "R", 0 }, { 0, "#", 'a' } }; Try(t, 3, 1, "zzzz", 0); }
    { Item t[1] = { { 0, "CRGBColou", 0 } }; Try(t, 1, 1, "zzzz", "Unknown command for CRGBColour"); } { Item t[1] = { { 0, "CRGBColour2", 0 } }; Try(t, 1, 1, "zzzz", "Unknown command for CRGBColour"); } { Item t[1] = { { 0, 0, 0 } }; Try(t, 1, 1, "zzzz", "Unknown command for CRGBColour"); }
    static const char* const steps[6] = { "zzzz", "zzaz", "zbaz", "cbaz", "cbad", "cbad" }; static const char* const signs[5] = { "(", ",", ",", ",", ")" };
    for (k = 0; k < 6; ++k) for (b = 0; b < 7; ++b) {                                   // the k-th sign is a wrong one, 5: none
        Item t[10] = { { 0, "CRGBColour", 0 }, { 1, 0, 0 }, { 0, "#", 0x100 + 'a' }, { 1, 0, 0 }, { 0, "#", 'b' }, { 1, 0, 0 }, { 0, "#", 'c' }, { 1, 0, 0 }, { 0, "#", 'd' }, { 1, 0, 0 } };
        for (i = 0; i < 5; ++i) t[1 + 2 * i].Text = i == k ? bad[b] : signs[i]; Try(t, 10, k == 5 ? 10 : 2 + 2 * k, steps[k], 0);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("009e8c10_TEST PASS\n");
    return 0;
}
