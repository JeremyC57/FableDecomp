// Behaviour test for 0x009BA5B0, CStringParser::ReadAsUHUGE(). It links the row's object.
// White space is stepped over and decimal digits are read as an unsigned 64-bit number; the first other letter stops it. No digit gives 0.
// The parser and the string as engine/CStringParser.h and fable_string.h lay them out.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Run@4=?ReadAsUHUGE@CStringParser@@QAE_KXZ")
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
extern "C" unsigned __int64 __fastcall Run(Parser*);
static bool Reads(const char* text, unsigned long pos, unsigned __int64 value, unsigned long to, bool quotes) { Parser p; Set(p, text, pos, quotes); return Run(&p) == value && Is(p, to, quotes); }
#define CHECK(x) if (!(x)) { std::printf("009ba5b0_TEST FAIL line %d\n", __LINE__); return 1; }

int main()
{
    CHECK(Reads(" \n 407;", 0, 407, 6, false) && Reads("1234", 1, 234, 4, true) && Reads("0", 0, 0, 1, false));
    CHECK(Reads("4294967296 ", 0, 0x100000000, 10, true) && Reads("18446744073709551615x", 0, 0xFFFFFFFFFFFFFFFF, 20, false) && Reads("9223372036854775808", 0, 0x8000000000000000, 19, false));
    CHECK(Reads("  -5", 0, 0, 2, false) && Reads("x", 0, 0, 0, true) && Reads(" ", 0, 0, 1, false) && Reads("", 0, 0, 0, true));
    std::printf("009ba5b0_TEST PASS\n");
    return 0;
}
