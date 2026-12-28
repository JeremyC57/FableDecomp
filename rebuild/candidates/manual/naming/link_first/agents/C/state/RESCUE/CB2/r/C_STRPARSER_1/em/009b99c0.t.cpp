// Behaviour test for 0x009B99C0, CStringParser::ReadNextSymbol(CParsedItem&). It links the row's object.
// The one letter at the cursor becomes a symbol item (type 1) and the cursor goes one on; a quote turns the quote state over.
// At the end of the text the answer is false and neither the item nor the cursor changes.
// The parser and the string as engine/CStringParser.h and fable_string.h lay them out.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Run@12=?ReadNextSymbol@CStringParser@@IAE_NAAVCParsedItem@@@Z")
#pragma comment(linker, "/alternatename:?SetAsSubString@CCharString@@QAEXPBDJ@Z=@SetAsSubString@16")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?NullChar@CCharString@@1DB=_Unexpected")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:?InitAsFloat@CParsedItem@@QAEXPBDK@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?InitAsInteger@CParsedItem@@QAEXPBDK@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??BCCharString@@QBEPBDXZ=_Unexpected")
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
// A parsed item: its type at +0, its string at +8.
struct Item { int Type; int Other; String Text; };
static Item g_item; static int g_sets; static char g_set[64];
static void Fresh() { std::memset(&g_item, 0xCD, sizeof g_item); g_sets = 0; g_set[0] = 0; }
static bool Untouched() { for (int i = 0; i < int(sizeof g_item); ++i) if (reinterpret_cast<unsigned char*>(&g_item)[i] != 0xCD) return false; return g_sets == 0; }
static bool IsItem(int type, const char* text) { return g_item.Type == type && g_item.Other == int(0xCDCDCDCD) && g_item.Text.PStringData == reinterpret_cast<Data*>(0xCDCDCDCD) && g_sets == 1 && !std::strcmp(g_set, text); }
extern "C" void __fastcall SetAsSubString(String* s, int, const char* text, long length) { if (s != &g_item.Text || length < 0 || length > 63) { g_bad = 1; return; } ++g_sets; std::memcpy(g_set, text, length); g_set[length] = 0; }
extern "C" bool __fastcall Run(Parser*, int, Item*);
#define CHECK(x) if (!(x)) { std::printf("009b99c0_TEST FAIL line %d\n", __LINE__); return 1; }

int main()
{
    Parser p; const char* text = "a+\"b";
    Fresh(); Set(p, text, 1, false); CHECK(Run(&p, 0, &g_item) && Is(p, 2, false) && IsItem(1, "+"));
    Fresh(); g_before = p; CHECK(Run(&p, 0, &g_item) && Is(p, 3, true) && IsItem(1, "\""));
    Fresh(); Set(p, text, 2, true); CHECK(Run(&p, 0, &g_item) && Is(p, 3, false) && IsItem(1, "\""));
    Fresh(); g_before = p; CHECK(Run(&p, 0, &g_item) && Is(p, 4, false) && IsItem(1, "b"));
    Fresh(); g_before = p; CHECK(!Run(&p, 0, &g_item) && Is(p, 4, false) && Untouched());
    std::printf("009b99c0_TEST PASS\n");
    return 0;
}
