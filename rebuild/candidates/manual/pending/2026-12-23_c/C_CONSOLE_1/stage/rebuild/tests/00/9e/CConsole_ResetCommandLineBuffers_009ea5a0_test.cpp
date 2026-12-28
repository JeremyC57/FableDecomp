// Behaviour test for 0x009EA5A0, CConsole::ResetCommandLineBuffers(). It links the row's object.
// Both command lines become empty (no text, no user entry, cursor 0), the guess and history modes end, and nothing else changes.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Reset@4=?ResetCommandLineBuffers@CConsole@@AAEXXZ")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@PBD@Z=@AssignText@12")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=_Unexpected")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
struct Data { const char* Chars; long Length; };
struct Line { void* Table; Data* Text; bool User; long Cursor; };
struct Node { Node *Next, *Prev; Line Value; };
struct Console {
    void* Table; unsigned char Maps[0x18]; Line Front, Back; Data* Help; unsigned char Inputs[0xC];
    Node* History; Node *Start, *Finish; long LinesOnScreen; bool HistoryMode; Node* Position; bool Moving, Guess; void* GuessPosition; unsigned char Rest[0x30];
};
extern "C" void __fastcall Reset(Console* console);

static int g_emptied;
extern "C" Data** __fastcall AssignText(Data** to, int, const char* text) { if (!text || *text) std::exit(3); ++g_emptied; *to = 0; return to; }

int main()
{
    Data text = { "x", 1 };
    for (int modes = 0; modes < 4; ++modes) {
        Console c, want;
        std::memset(&c, 0xCD, sizeof c);
        c.Front.Text = c.Back.Text = &text; c.HistoryMode = (modes & 1) != 0; c.Guess = (modes & 2) != 0;
        want = c;
        want.Front.Text = want.Back.Text = 0; want.Front.User = want.Back.User = false; want.Front.Cursor = want.Back.Cursor = 0; want.HistoryMode = want.Guess = false;
        g_emptied = 0;
        Reset(&c);
        if (g_emptied != 2 || std::memcmp(&c, &want, sizeof c)) { std::printf("009ea5a0_TEST FAIL modes %d\n", modes); return 1; }
    }
    std::printf("009ea5a0_TEST PASS\n");
    return 0;
}
