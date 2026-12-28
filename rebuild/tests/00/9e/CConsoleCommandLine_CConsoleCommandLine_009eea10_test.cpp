// Behaviour test for 0x009EEA10, CConsoleCommandLine::CConsoleCommandLine(text). It links the row's object.
// The line has the text, is no user entry, and its cursor stands at the end of the text; a string without text counts as length 0. The base comes first.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Construct@12=??0CConsoleCommandLine@@QAE@ABVCCharString@@@Z")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@CopyString@12")
#pragma comment(linker, "/alternatename:??0CBaseClass@@QAE@XZ=@BaseConstructor@4")
#pragma comment(linker, "/alternatename:??_GCConsoleCommandLine@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=_Unexpected")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
void operator delete(void*) { Unexpected(); }
struct Data { const char* Chars; long Length; };
struct Line { void* Table; Data* Text; bool User; long Cursor; };
extern "C" Line* __fastcall Construct(Line* line, int, Data** text);

static Data** g_text;
static Line* g_line;
static int g_step, g_bad;
static void* const BASE = (void*)0x11223344;
extern "C" void* __fastcall BaseConstructor(Line* line) { if (++g_step != 1 || line != g_line) g_bad = 1; line->Table = BASE; return line; }
extern "C" Data** __fastcall CopyString(Data** to, int, Data** from) { if (++g_step != 2 || to != &g_line->Text || from != g_text) g_bad = 1; *to = *from; return to; }

static bool Run(Data* text)
{
    Line lines[3], want; Data* argument = text;
    std::memset(lines, 0xCD, sizeof lines); want = lines[1]; g_line = &lines[1]; g_text = &argument; g_step = g_bad = 0;
    Line* result = Construct(&lines[1], 0, &argument);
    want.Table = lines[1].Table; want.Text = text; want.User = false; want.Cursor = text ? text->Length : 0;
    if (g_bad || g_step != 2 || result != &lines[1] || argument != text || !lines[1].Table || lines[1].Table == BASE || std::memcmp(&lines[1], &want, sizeof want)) return false;
    return !std::memcmp(&lines[0], &lines[2], sizeof want) && ((unsigned char*)lines)[0] == 0xCD;
}

int main()
{
    Data hello = { "hello", 5 }, empty = { "", 0 };
    bool ok = Run(&hello) && Run(&empty) && Run(0);
    std::printf(ok ? "009eea10_TEST PASS\n" : "009eea10_TEST FAIL\n");
    return ok ? 0 : 1;
}
