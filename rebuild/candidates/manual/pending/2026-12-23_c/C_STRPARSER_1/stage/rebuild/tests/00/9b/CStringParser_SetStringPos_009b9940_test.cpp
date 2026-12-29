// Behaviour test for 0x009B9940, CStringParser::SetStringPos(unsigned long). It links the row's object.
// The cursor goes to the letter that is asked for, forward and back; the quote state is counted from the start of the text, whatever it was.
// The parser and the string as engine/CStringParser.h and fable_string.h lay them out.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Run@12=?SetStringPos@CStringParser@@QAEXK@Z")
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
extern "C" void __fastcall Run(Parser*, int, unsigned long n);
#define CHECK(x) if (!(x)) { std::printf("009b9940_TEST FAIL line %d\n", __LINE__); return 1; }

int main()
{
    static const char text[] = "a\"b'c\"d";
    static const bool inside[] = { false, false, true, true, false, false, true, true };
    Parser p;
    for (int from = 0; from < 8; from += 7) for (int n = 0; n < 8; ++n) for (int q = 0; q < 2; ++q) { Set(p, text, from, q != 0); Run(&p, 0, n); CHECK(Is(p, n, inside[n])); }
    std::printf("009b9940_TEST PASS\n");
    return 0;
}
