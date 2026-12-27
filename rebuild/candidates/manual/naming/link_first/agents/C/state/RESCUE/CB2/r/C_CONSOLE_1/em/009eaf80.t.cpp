// Behaviour test for 0x009EAF80, CConsole::AddCommandLineToHistory(line). It links the row's object.
// A copy of the line becomes the newest one of the list. A list that holds 256 lines or more loses its oldest line first: the line's deleting destructor is called
// with 0 and its node is given back once. Then the window is scrolled to the beginning, once.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Add@12=?AddCommandLineToHistory@CConsole@@AAEXABVCConsoleCommandLine@@@Z")
#pragma comment(linker, "/alternatename:??0CBaseClass@@QAE@XZ=@BaseConstructor@4")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@CopyString@12")
#pragma comment(linker, "/alternatename:?ScrollToHistoryBeginning@CConsole@@AAEXXZ=@Scroll@4")
#pragma comment(linker, "/alternatename:??_GCConsoleCommandLine@@UAEPAXI@Z=_Unexpected")
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=_Unexpected")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=_Unexpected")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
void operator delete(void*) { Unexpected(); }
struct Data { const char* Chars; long Length; };
struct Line { void* Table; Data* Text; bool User; long Cursor; };
struct Node { Node *Next, *Prev; Line Value; };
struct Console {
    void* Table; unsigned char Maps[0x18]; Line Front, Back; Data* Help; unsigned char Inputs[0xC];
    Node* History; Node *Start, *Finish; long LinesOnScreen; bool HistoryMode; Node* Position; bool Moving, Guess; void* GuessPosition; unsigned char Rest[0x30];
};
extern "C" void __fastcall Add(Console* console, int, const Line* line);

static void* g_freed[4];
static int g_frees, g_bases, g_copies, g_scrolls, g_deleted, g_bad;
static bool g_watch;
static Console g_console;
static Node* g_oldest; static Node* g_newest;
extern "C" void __cdecl free(void* p) { if (p && g_watch) { if (g_deleted != 1) g_bad = 1; if (g_frees < 4) g_freed[g_frees] = p; ++g_frees; } }   // notes the block and gives nothing back
extern "C" void* __fastcall BaseConstructor(void* base) { ++g_bases; return base; }
extern "C" Data** __fastcall CopyString(Data** to, int, Data** from) { ++g_copies; *to = *from; return to; }
extern "C" void __fastcall Scroll(Console* console) { if (console != &g_console || g_copies != 1) g_bad = 1; ++g_scrolls; g_newest = console->History->Next; }
static void* __fastcall DeleteLine(Line* line, int, unsigned flags) { if (line != &g_oldest->Value || flags != 0 || g_frees || g_copies) g_bad = 1; ++g_deleted; return line; }
static void* g_lineTable[] = { (void*)&DeleteLine };

static bool Run(int n)
{
    Node* nodes = new Node[n + 1]; Data text = { "line", 4 };
    Line line; std::memset(&line, 0xCD, sizeof line); line.Text = &text; line.User = (n & 1) != 0; line.Cursor = 7;
    for (int i = 0; i <= n; ++i) {
        nodes[i].Next = &nodes[i == n ? 0 : i + 1]; nodes[i].Prev = &nodes[i ? i - 1 : n];
        nodes[i].Value.Table = i == n ? 0 : g_lineTable; nodes[i].Value.Text = 0; nodes[i].Value.User = false; nodes[i].Value.Cursor = i;
    }
    std::memset(&g_console, 0xCD, sizeof g_console); g_console.History = &nodes[n];
    Console want = g_console; Line same = line;
    g_oldest = n ? &nodes[n - 1] : 0; g_newest = 0; g_frees = g_bases = g_copies = g_scrolls = g_deleted = g_bad = 0;
    g_watch = true; Add(&g_console, 0, &line); g_watch = false;
    int gone = n >= 256 ? 1 : 0;
    if (g_bad || g_deleted != gone || g_frees != gone || (gone && g_freed[0] != g_oldest) || g_bases != 1 || g_copies != 1 || g_scrolls != 1) return false;
    if (std::memcmp(&g_console, &want, sizeof want) || std::memcmp(&line, &same, sizeof line)) return false;
    Node* end = &nodes[n]; Node* first = end->Next;
    if (first != g_newest || (first >= nodes && first <= end) || first->Prev != end) return false;
    if (first->Value.Table == g_lineTable || !first->Value.Table || first->Value.Text != &text || first->Value.User != line.User || first->Value.Cursor != 7) return false;
    Node* before = first; int count = 0;
    for (Node* p = first->Next; p != end; before = p, p = p->Next, ++count)
        if (p != &nodes[count] || p->Prev != before || p->Value.Table != g_lineTable || p->Value.Cursor != count) return false;
    return end->Prev == before && count == n - gone;
}

int main()
{
    static const int sizes[] = { 0, 1, 2, 7, 254, 255, 256, 257, 300 };
    for (int i = 0; i < 9; ++i) if (!Run(sizes[i])) { std::printf("009eaf80_TEST FAIL size %d\n", sizes[i]); return 1; }
    std::printf("009eaf80_TEST PASS\n");
    return 0;
}
