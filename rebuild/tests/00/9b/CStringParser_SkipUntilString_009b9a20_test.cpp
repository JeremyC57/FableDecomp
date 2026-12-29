// Behaviour test for 0x009B9A20, CStringParser::SkipUntilString(const CCharString&). It links the row's object.
// The cursor goes to the next place of the string, over the quotes between. Without one it goes one behind the terminating zero, the quote
// state counted from the start, and the answer is false. At the end of the text nothing is looked for.
// The parser and the string as engine/CStringParser.h and fable_string.h lay them out.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Run@12=?SkipUntilString@CStringParser@@QAE_NABVCCharString@@@Z")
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
#define CHECK(x) if (!(x)) { std::printf("009b9a20_TEST FAIL line %d\n", __LINE__); return 1; }

int main()
{
    Parser p; const char* text = "END 'a' \"END; it's";
    Set(p, text, 1, false); CHECK(Run(&p, 0, Word("END")) && Is(p, 9, true) && g_texts == 1);
    Set(p, text, 1, true); CHECK(Run(&p, 0, Word("END")) && Is(p, 9, false));
    Set(p, text, 9, true); CHECK(Run(&p, 0, Word("END")) && Is(p, 9, true));            // it stands at the cursor
    Set(p, text, 0, true); CHECK(Run(&p, 0, Word("a'")) && Is(p, 5, false));
    Set(p, text, 10, true); CHECK(!Run(&p, 0, Word("END")) && Is(p, 19, false));        // none behind the cursor: 18 letters, 4 quotes
    Set(p, text, 10, false); CHECK(!Run(&p, 0, Word("end")) && Is(p, 19, false));
    Set(p, text, 18, true); CHECK(!Run(&p, 0, Word("END")) && Is(p, 18, true) && g_texts == 0);
    std::printf("009b9a20_TEST PASS\n");
    return 0;
}
