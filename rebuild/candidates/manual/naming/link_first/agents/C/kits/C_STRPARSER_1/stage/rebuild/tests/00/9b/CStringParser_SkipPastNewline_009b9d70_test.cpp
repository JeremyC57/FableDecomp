// Behaviour test for 0x009B9D70, CStringParser::SkipPastNewline(). It links the row's object.
// The cursor goes over the rest of the line and over all line-end letters behind it; without a line end it goes to the end of the text.
// The parser and the string as engine/CStringParser.h and fable_string.h lay them out.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Run@4=?SkipPastNewline@CStringParser@@QAEJXZ")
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
#define CHECK(x) if (!(x)) { std::printf("009b9d70_TEST FAIL line %d\n", __LINE__); return 1; }

int main()
{
    Parser p; const char* text = "ab'c\r\n\n\r d\ne\"";
    Set(p, text, 0, false); CHECK(Run(&p) == 8 && Is(p, 8, true));
    Set(p, text, 3, false); CHECK(Run(&p) == 5 && Is(p, 8, false));
    Set(p, text, 5, true); CHECK(Run(&p) == 3 && Is(p, 8, true));          // the cursor stands on a line end
    Set(p, text, 8, true); CHECK(Run(&p) == 3 && Is(p, 11, true));
    Set(p, text, 11, true); CHECK(Run(&p) == 2 && Is(p, 13, false));       // no line end any more
    Set(p, text, 13, true); CHECK(Run(&p) == 0 && Is(p, 13, true));
    Set(p, "a\r", 0, false); CHECK(Run(&p) == 2 && Is(p, 2, false));
    Set(p, "a\rb", 0, false); CHECK(Run(&p) == 2 && Is(p, 2, false));      // a carriage return alone ends the line
    std::printf("009b9d70_TEST PASS\n");
    return 0;
}
