// Behaviour test for 0x009EA980, CConsole::PrevInHistory(). It links the row's object.
// The position goes to the next older user entry, which is copied into the front line; messages are passed over. Without one the position stays.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Prev@4=?PrevInHistory@CConsole@@AAEXXZ")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=@AssignString@12")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
struct Data { const char* Chars; long Length; };
struct Line { void* Table; Data* Text; bool User; long Cursor; };
struct Node { Node *Next, *Prev; Line Value; };
struct Console {
    void* Table; unsigned char Maps[0x18]; Line Front, Back; Data* Help; unsigned char Inputs[0xC];
    Node* History; Node *Start, *Finish; long LinesOnScreen; bool HistoryMode; Node* Position; bool Moving, Guess; void* GuessPosition; unsigned char Rest[0x30];
};
extern "C" void __fastcall Prev(Console* console);

static int g_assigned, g_emptied;
extern "C" Data** __fastcall AssignString(Data** to, int, Data** from) { ++g_assigned; *to = *from; return to; }
static Data g_texts[8] = { { "0", 1 }, { "1", 1 }, { "2", 1 }, { "3", 1 }, { "4", 1 }, { "5", 1 }, { "6", 1 }, { "7", 1 } }, g_front = { "front", 5 }, g_back = { "back", 4 };
static Node g_nodes[9];   // the last one used is the end of the list
static int Build(Console& c, const char* kinds)
{
    int n = (int)std::strlen(kinds);
    std::memset(g_nodes, 0xCD, sizeof g_nodes); std::memset(&c, 0xCD, sizeof c);
    for (int i = 0; i <= n; ++i) {
        g_nodes[i].Next = &g_nodes[i == n ? 0 : i + 1]; g_nodes[i].Prev = &g_nodes[i ? i - 1 : n];
        if (i < n) { g_nodes[i].Value.Text = &g_texts[i]; g_nodes[i].Value.User = kinds[i] == 'u'; g_nodes[i].Value.Cursor = 100 + i; }
    }
    c.Front.Text = &g_front; c.Front.User = false; c.Front.Cursor = 5; c.Back.Text = &g_back; c.Back.User = false; c.Back.Cursor = 4;
    c.History = &g_nodes[n]; c.HistoryMode = false; c.Guess = false;
    return n;
}
static void Show(Console& c, int i) { c.Front.Text = &g_texts[i]; c.Front.User = true; c.Front.Cursor = 100 + i; }

static bool Run(const char* kinds, int from, int to)   // to: the entry that must be shown, -1 = none
{
    Console c; int n = Build(c, kinds);
    c.Position = &g_nodes[from];
    Console want = c; Node nodes[9]; std::memcpy(nodes, g_nodes, sizeof nodes);
    if (to >= 0) { Show(want, to); want.Position = &g_nodes[to]; }
    g_assigned = 0;
    Prev(&c);
    return n == (int)std::strlen(kinds) && g_assigned == (to >= 0) && !std::memcmp(&c, &want, sizeof c) && !std::memcmp(nodes, g_nodes, sizeof nodes);
}

int main()
{
    bool ok = Run("", 0, -1) && Run("u", 0, -1) && Run("u", 1, -1) && Run("uu", 0, 1) && Run("umu", 0, 2) && Run("umu", 1, 2) && Run("umm", 0, -1) && Run("mmmuuu", 0, 3)
           && Run("mmmuuu", 3, 4) && Run("mmmuuu", 5, -1) && Run("mmmuuu", 6, -1);
    std::printf(ok ? "009ea980_TEST PASS\n" : "009ea980_TEST FAIL\n");
    return ok ? 0 : 1;
}
