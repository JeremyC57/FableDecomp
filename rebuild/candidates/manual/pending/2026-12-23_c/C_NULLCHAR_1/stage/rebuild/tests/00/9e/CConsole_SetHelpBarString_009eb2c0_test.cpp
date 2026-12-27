// Behaviour test for 0x009EB2C0, CConsole::SetHelpBarString(). It compiles the row's own source, because OPEN_BRACKET stands in an unnamed namespace.
// The first word of the command line names a registered input. Alone, in front of "(" or in front of anything that is no symbol its help goes to the help bar; in every other case the bar is emptied.
#include "../src/compiled/00/9e/CConsole_SetHelpBarString_009eb2c0.cpp"
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@SetHelpBar@4=?SetHelpBarString@CConsole@@AAEXXZ")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=@EmptyString@4")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeString@16")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@CopyString@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringDestructor@4")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=@AssignString@12")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@PBD@Z=@AssignChars@12")
#pragma comment(linker, "/alternatename:?NullChar@CCharString@@1DB=_g_nullChar")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=@BaseDestructor@4")
#pragma comment(linker, "/alternatename:??1?$_List_base@VCStringParserCommentBoundaries@@V?$allocator@VCStringParserCommentBoundaries@@@std@@@std@@QAE@XZ=@ListDestructor@4")
#pragma comment(linker, "/alternatename:??0CStringParser@@QAE@ABVCCharString@@P6IX0@Z0J@Z=@MakeParser@24")
#pragma comment(linker, "/alternatename:?ReadNextItem@CStringParser@@QAE_NAAVCParsedItem@@@Z=@ReadNextItem@12")
#pragma comment(linker, "/alternatename:?GetString@CParsedItem@@QBEABVCCharString@@XZ=@ItemString@4")
#pragma comment(linker, "/alternatename:?GetSymbol@CParsedItem@@QBEABVCCharString@@XZ=@ItemString@4")
#pragma comment(linker, "/alternatename:?GetRegisteredConsoleInput@CConsole@@AAEPAVCConsoleInputBase@@ABVCCharString@@@Z=@FindInput@12")

namespace { CCharString OPEN_BRACKET("("); }

struct Data { const char* Chars; long Length; };
struct Item { long Type; long Value; Data* String; };
struct Parser { void* Table; const char* String; unsigned long BaseLineOffset; Data* Filename; Data* TempCharString; void* Comments; void* ErrorCallback; long Cursor[3]; };
struct Input { void** Table; };
struct Console { unsigned char Before[0x20]; Data* CommandLine; unsigned char Between[0x18]; Data* HelpBar; unsigned char After[0x5C]; };
extern "C" void __fastcall SetHelpBar(Console* console);

static Console g_console;
static Data g_pool[64], g_help = { "the help", 8 };
static int g_used, g_live, g_parsers, g_bad, g_reads, g_finds, g_helps;
struct Word { long Type; const char* Text; };
static const Word* g_words;
static bool g_known;
static void __fastcall NotCalled(Input*) { g_bad = 1; }
static Data** __fastcall GetHelp(Input*, int, Data** result) { ++g_live; ++g_helps; *result = &g_help; return result; }
static void* g_table[] = { (void*)&NotCalled, (void*)&NotCalled, (void*)&NotCalled, (void*)&NotCalled, (void*)&GetHelp, (void*)&NotCalled, (void*)&NotCalled };
static Input g_input = { g_table };
static Data* Make(const char* text) { Data* d = &g_pool[g_used++ & 63]; d->Chars = text; d->Length = (long)std::strlen(text); return *text ? d : 0; }

extern "C" const char g_nullChar = 0;
extern "C" void* __fastcall EmptyString(Data** string) { ++g_live; *string = 0; return string; }
extern "C" void* __fastcall MakeString(Data** string, int, const char* chars, long length) { if (length != -1) g_bad = 1; ++g_live; *string = Make(chars); return string; }
extern "C" void* __fastcall CopyString(Data** to, int, Data** from) { ++g_live; *to = *from; return to; }
extern "C" void __fastcall StringDestructor(Data**) { --g_live; }
extern "C" void* __fastcall AssignString(Data** to, int, Data** from) { if (to != &g_console.HelpBar) g_bad = 1; *to = *from; return to; }
extern "C" void* __fastcall AssignChars(Data** to, int, const char* chars) { if (to != &g_console.HelpBar) g_bad = 1; *to = Make(chars); return to; }
extern "C" void __fastcall BaseDestructor(void*) { --g_parsers; }
extern "C" void __fastcall ListDestructor(void*) { }
extern "C" void* __fastcall MakeParser(Parser* parser, int, Data** text, void* callback, Data** filename, long offset)
{
    if (*text != g_console.CommandLine || callback != 0 || *filename != 0 || offset != 0) g_bad = 1;
    ++g_parsers; g_live += 2; std::memset(parser, 0, sizeof *parser);                                                // Filename and TempCharString
    return parser;
}
extern "C" bool __fastcall ReadNextItem(Parser*, int, Item* item)
{
    const Word& w = g_words[g_reads++];
    if (!w.Text) return false;
    item->Type = w.Type; item->String = Make(w.Text);
    return true;
}
extern "C" Data** __fastcall ItemString(Item* item) { return &item->String; }
extern "C" void* __fastcall FindInput(Console* console, int, Data** name) { if (console != &g_console || !*name || std::strcmp((*name)->Chars, "AddGold")) g_bad = 1; ++g_finds; return g_known ? &g_input : 0; }

static bool Run(const Word* words, bool known, int reads, bool help)
{
    static Data line = { "a line", 6 }, old = { "old help", 8 };
    std::memset(&g_console, 0xAB, sizeof g_console); g_console.CommandLine = &line; g_console.HelpBar = &old;
    g_words = words; g_known = known; g_reads = g_finds = g_helps = g_live = g_parsers = 0;
    SetHelpBar(&g_console);
    if (g_bad || g_live != 0 || g_parsers != 0 || g_reads != reads || g_finds != reads - 1 || g_helps != (help ? 1 : 0) || g_console.HelpBar != (help ? &g_help : 0) || g_console.CommandLine != &line) return false;
    std::memset(&g_console.CommandLine, 0xAB, 4); std::memset(&g_console.HelpBar, 0xAB, 4);
    for (int i = 0; i < (int)sizeof g_console; ++i) if (((unsigned char*)&g_console)[i] != 0xAB) return false;
    return true;
}

int main()
{
    static const Word none[] = { { 0, 0 } }, number[] = { { 3, "12" } }, symbol[] = { { 1, "(" } }, alone[] = { { 2, "AddGold" }, { 0, 0 } }, bracket[] = { { 2, "AddGold" }, { 1, "(" } },
                      comma[] = { { 2, "AddGold" }, { 1, "," } }, word[] = { { 2, "AddGold" }, { 2, "me" } }, value[] = { { 2, "AddGold" }, { 3, "12" } };
    bool ok = Run(none, true, 1, false) && Run(number, true, 1, false) && Run(symbol, true, 1, false) && Run(alone, true, 2, true) && Run(bracket, true, 2, true) && Run(comma, true, 2, false)
           && Run(word, true, 2, true) && Run(value, true, 2, true) && Run(alone, false, 2, false) && Run(bracket, false, 2, false) && Run(comma, false, 2, false);
    std::printf(ok ? "009eb2c0_TEST PASS\n" : "009eb2c0_TEST FAIL\n");
    return ok ? 0 : 1;
}
