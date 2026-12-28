// Behaviour test for 0x009EB260, CConsole::SendMessageToUser(message). It links the row's object.
// The message goes into the history once, as a line that is no user entry with the cursor at its end; a string without text counts as length 0. The line is
// destroyed afterwards, its string before its base.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@SendToUser@12=?SendMessageToUser@CConsole@@QAEXABVCCharString@@@Z")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=@BaseDestructor@4")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringDestructor@4")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@CopyString@12")
#pragma comment(linker, "/alternatename:??0CBaseClass@@QAE@XZ=@BaseConstructor@4")
#pragma comment(linker, "/alternatename:?AddCommandLineToHistory@CConsole@@AAEXABVCConsoleCommandLine@@@Z=@Add@12")
#pragma comment(linker, "/alternatename:??_GCConsoleCommandLine@@UAEPAXI@Z=_Unexpected")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
void operator delete(void*) { Unexpected(); }
struct Data { const char* Chars; long Length; };
struct Line { void* Table; Data* Text; bool User; long Cursor; };
struct Console { unsigned char Bytes[0x9C]; };
extern "C" void __fastcall SendToUser(Console* console, int, Data** message);

static Console g_console;
static Data** g_message;
static Line* g_line;
static int g_step, g_bad;   // the calls in their order: 1 base, 2 string, 3 added, 4 string destroyed, 5 base destroyed
static void* const BASE = (void*)0x11223344;
extern "C" void* __fastcall BaseConstructor(Line* line) { if (++g_step != 1) g_bad = 1; g_line = line; line->Table = BASE; return line; }
extern "C" Data** __fastcall CopyString(Data** to, int, Data** from) { if (++g_step != 2 || to != &g_line->Text || from != g_message) g_bad = 1; *to = *from; return to; }
extern "C" void __fastcall Add(Console* console, int, Line* line)
{
    if (++g_step != 3 || console != &g_console || line != g_line || !line->Table || line->Table == BASE) g_bad = 1;
    if (line->Text != *g_message || line->User || line->Cursor != (*g_message ? (*g_message)->Length : 0)) g_bad = 1;
}
extern "C" void __fastcall StringDestructor(Data** string) { if (++g_step != 4 || string != &g_line->Text || *string != *g_message) g_bad = 1; }
extern "C" void __fastcall BaseDestructor(Line* line) { if (++g_step != 5 || line != g_line) g_bad = 1; }

static bool Run(Data* text)
{
    Data* message = text; Console same;
    std::memset(&g_console, 0xCD, sizeof g_console); same = g_console; g_message = &message; g_step = g_bad = 0; g_line = 0;
    SendToUser(&g_console, 0, &message);
    return !g_bad && g_step == 5 && message == text && !std::memcmp(&g_console, &same, sizeof same);
}

int main()
{
    Data hello = { "hello", 5 }, empty = { "", 0 };
    bool ok = Run(&hello) && Run(&empty) && Run(0);
    std::printf(ok ? "009eb260_TEST PASS\n" : "009eb260_TEST FAIL\n");
    return ok ? 0 : 1;
}
