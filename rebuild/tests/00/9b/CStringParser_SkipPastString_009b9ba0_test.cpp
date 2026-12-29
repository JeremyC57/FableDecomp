// Behaviour test for 0x009B9BA0, CStringParser::SkipPastString(const CCharString&). It links the row's object.
// The cursor goes behind the next place of the string, over the quotes before and in it. Without one it goes one behind the terminating zero
// and the answer is false.
// The parser and the string as engine/CStringParser.h and fable_string.h lay them out.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Run@12=?SkipPastString@CStringParser@@QAE_NABVCCharString@@@Z")
#pragma comment(linker, "/alternatename:??BCCharString@@QBEPBDXZ=@StringText@4")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?SetAsSubString@CCharString@@QAEXPBDJ@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?NullChar@CCharString@@1DB=_Unexpected")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=_Unexpected")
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
static Data g_word; static String g_str; static int g_texts;
static const String* Word(const char* s) { g_word.Letters = s; g_word.Length = std::strlen(s); g_str.PStringData = &g_word; g_texts = 0; return &g_str; }
extern "C" const char* __fastcall StringText(const String* s) { ++g_texts; if (s != &g_str) g_bad = 1; return s->PStringData->Letters; }   // stands for CCharString::operator const char*
extern "C" bool __fastcall Run(Parser*, int, const String*);
#define CHECK(x) if (!(x)) { std::printf("009b9ba0_TEST FAIL line %d\n", __LINE__); return 1; }

int main()
{
    Parser p; const char* text = "ab 'c' d\"e f";
    Set(p, text, 0, false); CHECK(Run(&p, 0, Word("b '")) && Is(p, 4, true));
    Set(p, text, 0, false); CHECK(Run(&p, 0, Word("d\"")) && Is(p, 9, true));
    Set(p, text, 0, true); CHECK(Run(&p, 0, Word("ab")) && Is(p, 2, true));
    Set(p, "xEND", 0, false); CHECK(Run(&p, 0, Word("END")) && Is(p, 4, false));        // no whole string is asked for
    Set(p, text, 1, false); CHECK(!Run(&p, 0, Word("ab")) && Is(p, 13, true));
    Set(p, text, 12, true); CHECK(!Run(&p, 0, Word("f")) && Is(p, 12, true));
    std::printf("SERIALISE_GAMESTATE_OK\n");
    return 0;
}
