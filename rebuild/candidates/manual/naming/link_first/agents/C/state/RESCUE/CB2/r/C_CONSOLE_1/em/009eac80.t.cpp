// Behaviour test for 0x009EAC80, CConsole::ScrollToHistoryBeginning(). It links the row's object.
// The visible window begins at the newest line and spans as many lines as fit on the screen, or the whole list when it is shorter. The number of lines on the
// screen is compared as an unsigned number, so a negative one shows the whole list.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Scroll@4=?ScrollToHistoryBeginning@CConsole@@AAEXXZ")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
struct Data { const char* Chars; long Length; };
struct Line { void* Table; Data* Text; bool User; long Cursor; };
struct Node { Node *Next, *Prev; Line Value; };
struct Console {
    void* Table; unsigned char Maps[0x18]; Line Front, Back; Data* Help; unsigned char Inputs[0xC];
    Node* History; Node *Start, *Finish; long LinesOnScreen; bool HistoryMode; Node* Position; bool Moving, Guess; void* GuessPosition; unsigned char Rest[0x30];
};
extern "C" void __fastcall Scroll(Console* console);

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

static bool Run(const char* kinds, long lines, int finish)
{
    Console c; Build(c, kinds);
    c.LinesOnScreen = lines;
    Console want = c; Node nodes[9]; std::memcpy(nodes, g_nodes, sizeof nodes);
    want.Start = &g_nodes[0]; want.Finish = &g_nodes[finish];
    Scroll(&c);
    return !std::memcmp(&c, &want, sizeof c) && !std::memcmp(nodes, g_nodes, sizeof nodes);
}

int main()
{
    bool ok = Run("", 0, 0) && Run("", 9, 0) && Run("u", 0, 0) && Run("u", 1, 1) && Run("umumumu", 3, 3) && Run("umumumu", 6, 6) && Run("umumumu", 7, 7) && Run("umumumu", 8, 7)
           && Run("umumumu", 0, 0) && Run("umumumu", -2, 7);
    std::printf(ok ? "009eac80_TEST PASS\n" : "009eac80_TEST FAIL\n");
    return ok ? 0 : 1;
}
