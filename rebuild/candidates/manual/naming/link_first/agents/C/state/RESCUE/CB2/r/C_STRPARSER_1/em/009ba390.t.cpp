// Behaviour test for 0x009BA390, CStringParser::ReadLineAsString(). It links the row's object.
// The string holds the text from the cursor with its line end, or to the end of the text; at the end of the text it is empty. The cursor goes on
// as SkipPastNewline has it.
// The parser and the string as engine/CStringParser.h and fable_string.h lay them out.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Run@12=?ReadLineAsString@CStringParser@@QAE?AVCCharString@@XZ")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@StringConstructor@16")
#pragma comment(linker, "/alternatename:?SetAsSubString@CCharString@@QAEXPBDJ@Z=_Unexpected")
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
// Every string that the function makes has a block of its own; it has to be given back once.
static Data g_blocks[16]; static char g_letters[16][64]; static const String* g_live[16]; static int g_made, g_gone;
static int Find(const String* s) { for (int i = 0; i < g_made; ++i) if (g_live[i] == s) return i; g_bad = 1; return 0; }
static void Put(int i, const char* text, long length) { if (length < 0 || length > 63) { g_bad = 1; length = 0; } std::memcpy(g_letters[i], text, length); g_letters[i][length] = 0; g_blocks[i].Letters = g_letters[i]; g_blocks[i].Length = length; }
static String* Make(String* s, const char* text, long length) { for (int i = 0; i < g_made; ++i) if (g_live[i] == s) g_bad = 1; if (g_made == 16) { g_bad = 1; return s; } g_live[g_made] = s; Put(g_made, text, length < 0 ? std::strlen(text) : length); s->PStringData = &g_blocks[g_made++]; return s; }
static bool Holds(const String& s, const char* text) { return !g_bad && s.PStringData->Length == std::strlen(text) && !std::memcmp(s.PStringData->Letters, text, s.PStringData->Length + 1); }
static void Clear() { g_made = g_gone = 0; for (int i = 0; i < 16; ++i) g_live[i] = 0; }
extern "C" String* __fastcall StringConstructor(String* s, int, const char* text, long length) { return Make(s, text, length); }
extern "C" String* __fastcall Run(Parser*, int, String* result);
#define CHECK(x) if (!(x)) { std::printf("009ba390_TEST FAIL line %d\n", __LINE__); return 1; }

int main()
{
    Parser p; String s; const char* text = "ab'c\r\n\nde\nf";
    Clear(); Set(p, text, 1, false); CHECK(Run(&p, 0, &s) == &s && Holds(s, "b'c\r\n\n") && Is(p, 7, true) && g_made == 1);
    Clear(); g_before = p; CHECK(Run(&p, 0, &s) == &s && Holds(s, "de\n") && Is(p, 10, true) && g_made == 1);
    Clear(); g_before = p; CHECK(Run(&p, 0, &s) == &s && Holds(s, "f") && Is(p, 11, true) && g_made == 1);
    Clear(); g_before = p; CHECK(Run(&p, 0, &s) == &s && Holds(s, "") && Is(p, 11, true) && g_made == 1);
    std::printf("009ba390_TEST PASS\n");
    return 0;
}
