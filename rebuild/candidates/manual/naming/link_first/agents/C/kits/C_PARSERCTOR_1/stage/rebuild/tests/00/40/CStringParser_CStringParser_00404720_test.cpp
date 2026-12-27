// Behaviour test for 0x00404720, CStringParser::CStringParser(text, callback, filename, line offset). It links the row's object.
// The base and the two strings are built first, the comment list gets its own empty node, the text is kept in TempCharString and only then handed to Init.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Construct@24=??0CStringParser@@QAE@ABVCCharString@@P6IX0@Z0J@Z")
#pragma comment(linker, "/alternatename:??0CBaseClass@@QAE@XZ=@BaseConstructor@4")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=@StringConstructor@4")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=@AssignString@12")
#pragma comment(linker, "/alternatename:?Init@CStringParser@@QAEXPBDP6IXABVCCharString@@@Z1J@Z=@Init@24")
#pragma comment(linker, "/alternatename:?NullChar@CCharString@@1DB=_g_nullChar")
#pragma comment(linker, "/alternatename:??1?$_List_base@VCStringParserCommentBoundaries@@V?$allocator@VCStringParserCommentBoundaries@@@std@@@std@@QAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??_GCStringParser@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=_Unexpected")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
void operator delete(void*) { Unexpected(); }
struct Data { const char* Chars; long Length; };
struct Node { Node* Next; Node* Previous; const char* Range[2]; };
struct Parser { void* Table; const char* String; unsigned long BaseLineOffset; Data* Filename; Data* TempCharString; Node* Comments; void* ErrorCallback; long Cursor[3]; };
extern "C" Parser* __fastcall Construct(Parser* parser, int, Data** text, void* callback, Data** filename, long offset);

static Parser* g_parser;
static Data** g_text;
static Data** g_filename;
static int g_step, g_bad, g_base;
extern "C" const char g_nullChar = 0;
static void Callback() { }
extern "C" void* __fastcall BaseConstructor(Parser* parser) { if (parser != g_parser || g_step++ != 0) g_bad = 1; parser->Table = &g_base; return parser; }
extern "C" void* __fastcall StringConstructor(Data** string)
{
    if (string != (g_step == 1 ? &g_parser->Filename : &g_parser->TempCharString) || g_step < 1 || g_step > 2) g_bad = 1;
    ++g_step; *string = 0; return string;
}
extern "C" void* __fastcall AssignString(Data** to, int, Data** from) { if (to != &g_parser->TempCharString || from != g_text || g_step++ != 3) g_bad = 1; *to = *from; return to; }
extern "C" void __fastcall Init(Parser* parser, int, const char* chars, void* callback, Data** filename, long offset)
{
    if (parser != g_parser || g_step++ != 4 || parser->TempCharString != *g_text) g_bad = 1;
    if (chars != (*g_text ? (*g_text)->Chars : &g_nullChar) || callback != (void*)&Callback || filename != g_filename || offset != 7) g_bad = 1;
    parser->String = chars;
}

static bool Run(Data* text)
{
    Parser p[3]; Data name = { "file", 4 }; Data* filename = &name;
    std::memset(p, 0xAB, sizeof p);
    g_parser = &p[1]; g_text = &text; g_filename = &filename; g_step = 0;
    if (Construct(&p[1], 0, &text, (void*)&Callback, &filename, 7) != &p[1] || g_step != 5 || g_bad) return false;
    if (p[1].Table == &g_base || p[1].Table == (void*)0xABABABAB || p[1].Filename != 0) return false;                      // its own class table, not the base's
    if (!p[1].Comments || p[1].Comments->Next != p[1].Comments || p[1].Comments->Previous != p[1].Comments) return false;     // an empty list
    std::free(p[1].Comments);
    for (int i = 0; i < (int)sizeof p[0]; ++i) if (((unsigned char*)&p[0])[i] != 0xAB || ((unsigned char*)&p[2])[i] != 0xAB) return false;
    return true;
}

int main()
{
    Data text = { "some text", 9 }, empty = { "", 0 };
    if (!Run(&text) || !Run(&empty) || !Run(0)) { std::printf("00404720_TEST FAIL\n"); return 1; }
    std::printf("STRINGPARSER_CTOR_OK\n00404720_TEST PASS\n");
    return 0;
}
