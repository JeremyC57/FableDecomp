// Behaviour test for 0x009B9FC0, CStringParser::ReadNextString(CParsedItem&). It links the row's object.
// Letters, digits and _ at the cursor become a string item (type 2) through a string that is given back once.
// The parser and the string as engine/CStringParser.h and fable_string.h lay them out.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Run@12=?ReadNextString@CStringParser@@IAE_NAAVCParsedItem@@@Z")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@StringConstructor@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringDestructor@4")
#pragma comment(linker, "/alternatename:??BCCharString@@QBEPBDXZ=@StringText@4")
#pragma comment(linker, "/alternatename:?SetAsSubString@CCharString@@QAEXPBDJ@Z=@SetAsSubString@16")
#pragma comment(linker, "/alternatename:?NullChar@CCharString@@1DB=_Unexpected")
#pragma comment(linker, "/alternatename:?InitAsFloat@CParsedItem@@QAEXPBDK@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?InitAsInteger@CParsedItem@@QAEXPBDK@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??YCCharString@@QAEABV0@D@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=_Unexpected")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
struct Data { const char* Letters; unsigned long Length; };
struct String { Data* PStringData; };
struct Parser { void* Vptr; const char* Text; unsigned long BaseLineOffset; String Filename, TempCharString; void* Comments; void* ErrorCallback; bool InQuotes; char Pad[3]; unsigned long StringPos, Line; };
static Parser g_before; static int g_bad;
static void Set(Parser& p, const char* text, unsigned long pos, bool quotes) { std::memset(&p, 0xCD, sizeof p); p.Text = text; p.InQuotes = quotes; p.StringPos = pos; g_before = p; }
// the cursor stands at pos with this quote state and nothing else in the parser has changed
static bool Is(const Parser& p, unsigned long pos, bool quotes) { Parser q = g_before; q.StringPos = pos; q.InQuotes = quotes; return !g_bad && sizeof p == 0x28 && !std::memcmp(&p, &q, sizeof p); }
// Every string that the function makes has a block of its own; it has to be given back once.
static Data g_blocks[16]; static char g_letters[16][64]; static const String* g_live[16]; static int g_made, g_gone;
static int Find(const String* s) { for (int i = 0; i < g_made; ++i) if (g_live[i] == s) return i; g_bad = 1; return 0; }
static void Put(int i, const char* text, long length) { if (length < 0 || length > 63) { g_bad = 1; length = 0; } std::memcpy(g_letters[i], text, length); g_letters[i][length] = 0; g_blocks[i].Letters = g_letters[i]; g_blocks[i].Length = length; }
static String* Make(String* s, const char* text, long length) { for (int i = 0; i < g_made; ++i) if (g_live[i] == s) g_bad = 1; if (g_made == 16) { g_bad = 1; return s; } g_live[g_made] = s; Put(g_made, text, length < 0 ? std::strlen(text) : length); s->PStringData = &g_blocks[g_made++]; return s; }
static bool Holds(const String& s, const char* text) { return !g_bad && s.PStringData->Length == std::strlen(text) && !std::memcmp(s.PStringData->Letters, text, s.PStringData->Length + 1); }
static void Clear() { g_made = g_gone = 0; for (int i = 0; i < 16; ++i) g_live[i] = 0; }
extern "C" String* __fastcall StringConstructor(String* s, int, const char* text, long length) { return Make(s, text, length); }
extern "C" void __fastcall StringDestructor(String* s) { int i = Find(s); g_live[i] = 0; ++g_gone; }
extern "C" const char* __fastcall StringText(const String* s) { return g_blocks[Find(s)].Letters; }   // only of a string that lives
// A parsed item: its type at +0, its string at +8.
struct Item { int Type; int Other; String Text; };
static Item g_item; static int g_sets; static char g_set[64];
static void Fresh() { std::memset(&g_item, 0xCD, sizeof g_item); g_sets = 0; g_set[0] = 0; }
static bool Untouched() { for (int i = 0; i < int(sizeof g_item); ++i) if (reinterpret_cast<unsigned char*>(&g_item)[i] != 0xCD) return false; return g_sets == 0; }
static bool IsItem(int type, const char* text) { return g_item.Type == type && g_item.Other == int(0xCDCDCDCD) && g_item.Text.PStringData == reinterpret_cast<Data*>(0xCDCDCDCD) && g_sets == 1 && !std::strcmp(g_set, text); }
extern "C" void __fastcall SetAsSubString(String* s, int, const char* text, long length) { if (s != &g_item.Text || length < 0 || length > 63) { g_bad = 1; return; } ++g_sets; std::memcpy(g_set, text, length); g_set[length] = 0; }
extern "C" bool __fastcall Run(Parser*, int, Item*);
static bool Reads(const char* text, unsigned long pos, const char* word, bool quotes)
{
    Parser p; Set(p, text, pos, quotes); Clear(); Fresh();
    return Run(&p, 0, &g_item) && Is(p, pos + std::strlen(word), quotes) && IsItem(2, word) && g_made == 1 && g_gone == 1;
}
#define CHECK(x) if (!(x)) { std::printf("009b9fc0_TEST FAIL line %d\n", __LINE__); return 1; }

int main()
{
    CHECK(Reads("x ab_9-c", 2, "ab_9", false) && Reads("Ab z", 0, "Ab", true) && Reads("_", 0, "_", false));
    CHECK(Reads("90z", 0, "90z", true) && Reads("a.b", 0, "a", false) && Reads("q\"b", 0, "q", false));
    CHECK(Reads("+a", 0, "", false) && Reads("ab", 2, "", true));
    std::printf("009b9fc0_TEST PASS\n");
    return 0;
}
