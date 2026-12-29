// Behaviour test for 0x009B9C60, CStringParser::SkipWhitespace(). It links the row's object.
// Blanks, tabs and line ends are stepped over and counted; the first other letter or the end of the text stops it.
// The parser and the string as engine/CStringParser.h and fable_string.h lay them out.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Run@4=?SkipWhitespace@CStringParser@@QAEJXZ")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=_Unexpected")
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
extern "C" long __fastcall Run(Parser*);
#define CHECK(x) if (!(x)) { std::printf("009b9c60_TEST FAIL line %d\n", __LINE__); return 1; }

int main()
{
    Parser p; const char* text = "a \t\r\n\v\f\n 'b ";
    Set(p, text, 1, false); CHECK(Run(&p) == 8 && Is(p, 9, false));
    Set(p, text, 3, true); CHECK(Run(&p) == 6 && Is(p, 9, true));
    Set(p, text, 9, false); CHECK(Run(&p) == 0 && Is(p, 9, false));
    Set(p, text, 0, true); CHECK(Run(&p) == 0 && Is(p, 0, true));
    Set(p, text, 11, false); CHECK(Run(&p) == 1 && Is(p, 12, false));      // up to the end
    Set(p, text, 12, true); CHECK(Run(&p) == 0 && Is(p, 12, true));        // at the end
    std::printf("009b9c60_TEST PASS\n");
    return 0;
}
