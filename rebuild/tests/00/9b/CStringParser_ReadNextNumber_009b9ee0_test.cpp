// Behaviour test for 0x009B9EE0, CStringParser::ReadNextNumber(CParsedItem&). It links the row's object.
// Digits, one point and a minus as the first sign are read. Without a point they go to CParsedItem::InitAsInteger, with one to InitAsFloat,
// as text and length of a string that is given back once.
// The parser and the string as engine/CStringParser.h and fable_string.h lay them out.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Run@12=?ReadNextNumber@CStringParser@@IAE_NAAVCParsedItem@@@Z")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@StringConstructor@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringDestructor@4")
#pragma comment(linker, "/alternatename:??BCCharString@@QBEPBDXZ=@StringText@4")
#pragma comment(linker, "/alternatename:?InitAsInteger@CParsedItem@@QAEXPBDK@Z=@InitAsInteger@16")
#pragma comment(linker, "/alternatename:?InitAsFloat@CParsedItem@@QAEXPBDK@Z=@InitAsFloat@16")
#pragma comment(linker, "/alternatename:?SetAsSubString@CCharString@@QAEXPBDJ@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?NullChar@CCharString@@1DB=_Unexpected")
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
static char g_number[64]; static int g_kind, g_item;                  // what the item was given: 1 an integer, 2 a float
static void Number(int kind, const int* item, const char* text, unsigned long length) { if (item != &g_item || g_kind || text != g_letters[0] || !g_live[0] || std::strlen(text) != length) g_bad = 1; g_kind = kind; std::strcpy(g_number, text); }
extern "C" void __fastcall InitAsInteger(const int* item, int, const char* text, unsigned long length) { Number(1, item, text, length); }
extern "C" void __fastcall InitAsFloat(const int* item, int, const char* text, unsigned long length) { Number(2, item, text, length); }
extern "C" bool __fastcall Run(Parser*, int, int* item);
static bool Reads(const char* text, unsigned long pos, int kind, const char* number, bool quotes)
{
    Parser p; Set(p, text, pos, quotes); Clear(); g_kind = 0; g_number[0] = 0;
    return Run(&p, 0, &g_item) && Is(p, pos + std::strlen(number), quotes) && g_kind == kind && !std::strcmp(g_number, number) && g_made == 1 && g_gone == 1;
}
#define CHECK(x) if (!(x)) { std::printf("009b9ee0_TEST FAIL line %d\n", __LINE__); return 1; }

int main()
{
    CHECK(Reads("x 120 7", 2, 1, "120", false) && Reads("120", 0, 1, "120", true));
    CHECK(Reads("12.5.3", 0, 2, "12.5", true) && Reads("a.5", 1, 2, ".5", false) && Reads("7.", 0, 2, "7.", false));
    CHECK(Reads("-12-3", 0, 1, "-12", false) && Reads("1-0.5", 1, 2, "-0.5", false) && Reads("--1", 0, 1, "-", false));
    CHECK(Reads("abc", 1, 1, "", true) && Reads("9", 1, 1, "", false) && Reads("08e4", 0, 1, "08", false));
    std::printf("009b9ee0_TEST PASS\n");
    return 0;
}
