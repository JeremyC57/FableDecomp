// Behaviour test for 0x009BA1D0, CStringParser::ReadNextItemAsQuotedString(CCharString&). It links the row's object.
// White space is stepped over; the text from behind the first sign to the next quote that no backslash stands before is copied, two backslashes
// as one and a single one left out, and the cursor goes behind the quote. Without a closing quote the answer is false and the string stays.
// The parser and the string as engine/CStringParser.h and fable_string.h lay them out.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Run@12=?ReadNextItemAsQuotedString@CStringParser@@QAE_NAAVCCharString@@@Z")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=@StringDefault@4")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringDestructor@4")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=@StringAssign@12")
#pragma comment(linker, "/alternatename:??YCCharString@@QAEABV0@D@Z=@StringAppend@12")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?SetAsSubString@CCharString@@QAEXPBDJ@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?NullChar@CCharString@@1DB=_Unexpected")
#pragma comment(linker, "/alternatename:?InitAsFloat@CParsedItem@@QAEXPBDK@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?InitAsInteger@CParsedItem@@QAEXPBDK@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??BCCharString@@QBEPBDXZ=_Unexpected")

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
extern "C" void __fastcall StringDestructor(String* s) { int i = Find(s); g_live[i] = 0; ++g_gone; }
extern "C" String* __fastcall StringDefault(String* s) { return Make(s, "", 0); }
extern "C" String* __fastcall StringAppend(String* s, int, char c) { int i = Find(s); char* e = g_letters[i] + g_blocks[i].Length++; e[0] = c; e[1] = 0; return s; }
static char g_out[64]; static int g_assigns; static String g_str;
extern "C" String* __fastcall StringAssign(String* s, int, const String* other) { if (s != &g_str) g_bad = 1; ++g_assigns; std::strcpy(g_out, g_letters[Find(other)]); return s; }
extern "C" bool __fastcall Run(Parser*, int, String*);
static bool Reads(const char* text, unsigned long pos, bool quotes, const char* word, unsigned long to, bool after)
{
    Parser p; Set(p, text, pos, quotes); Clear(); g_assigns = 0; g_out[0] = 0;
    return Run(&p, 0, &g_str) && Is(p, to, after) && !std::strcmp(g_out, word) && g_assigns == 1 && g_made == 1 && g_gone == 1;
}
static bool None(const char* text, unsigned long pos, bool quotes, unsigned long to) { Parser p; Set(p, text, pos, quotes); Clear(); g_assigns = 0; return !Run(&p, 0, &g_str) && Is(p, to, quotes) && !g_assigns && g_made == g_gone; }
#define CHECK(x) if (!(x)) { std::printf("009ba1d0_TEST FAIL line %d\n", __LINE__); return 1; }

int main()
{
    CHECK(Reads("  \"ab\\\"c\\\\d\" rest", 0, false, "ab\"c\\d", 12, true));      // three quotes are passed
    CHECK(Reads("'x' 'y'", 0, false, "x", 3, false) && Reads("'x' 'y'", 3, true, "y", 7, true));
    CHECK(Reads("\"\"", 0, false, "", 2, false) && Reads("\"it's\"", 0, false, "it", 4, false));     // either quote ends it
    CHECK(Reads("'a\\bc'", 0, false, "abc", 6, false) && Reads("'\\\\\\\\'", 0, false, "\\\\", 6, false));
    CHECK(None("'open", 0, false, 0) && None(" \t'open", 0, true, 2) && None("'a\\'", 0, false, 0) && None("'", 0, false, 0));
    std::printf("009ba1d0_TEST PASS\n");
    return 0;
}
