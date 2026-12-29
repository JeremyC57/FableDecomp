// Behaviour test for 0x009B9570, CStringParser::CalcInQuotes(bool, const char*, const char*) const. It links the row's object.
// Each " and each ' between the two pointers turns the state over; the letters before the first and from the second on do not count.
// The parser and the string as engine/CStringParser.h and fable_string.h lay them out.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Run@20=?CalcInQuotes@CStringParser@@IBE_N_NPBD1@Z")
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
extern "C" bool __fastcall Run(const Parser*, int, bool in_quotes, const char* begin, const char* end);
#define CHECK(x) if (!(x)) { std::printf("009b9570_TEST FAIL line %d\n", __LINE__); return 1; }

int main()
{
    static const char text[] = "'a\"b'c`\"\"'";      // quotes at 0, 2, 4, 7, 8, 9
    static const int count[] = { 0, 1, 1, 2, 2, 3, 3, 3, 4, 5, 6 };        // quotes before this letter
    Parser p; Set(p, text, 3, true);
    for (int i = 0; i <= 10; ++i) for (int j = i; j <= 10; ++j) for (int q = 0; q < 2; ++q) CHECK(Run(&p, 0, q != 0, text + i, text + j) == ((q + count[j] - count[i]) % 2 != 0) && Is(p, 3, true));
    static const char zero[] = "a\0\"b";                                  // only the pointers bound the text: a zero byte does not end it
    CHECK(Run(&p, 0, false, zero, zero + 4) && !Run(&p, 0, true, zero, zero + 4) && !Run(&p, 0, false, zero, zero + 2) && Is(p, 3, true));
    std::printf("ALL_PASS_CALCINQUOTES\n");
    return 0;
}
