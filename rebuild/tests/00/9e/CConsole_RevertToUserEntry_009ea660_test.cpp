// Behaviour test for 0x009EA660, CConsole::RevertToUserEntry(). It links the row's object.
// Out of a guess or out of the history the saved line comes back into the front line, and only the mode that was looked at first ends (the guess before the
// history). Without a mode the front line becomes empty.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Revert@4=?RevertToUserEntry@CConsole@@AAEXXZ")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=@AssignString@12")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@PBD@Z=@AssignText@12")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
struct Data { const char* Chars; long Length; };
struct Line { void* Table; Data* Text; bool User; long Cursor; };
struct Node { Node *Next, *Prev; Line Value; };
struct Console {
    void* Table; unsigned char Maps[0x18]; Line Front, Back; Data* Help; unsigned char Inputs[0xC];
    Node* History; Node *Start, *Finish; long LinesOnScreen; bool HistoryMode; Node* Position; bool Moving, Guess; void* GuessPosition; unsigned char Rest[0x30];
};
extern "C" void __fastcall Revert(Console* console);

static int g_assigned, g_emptied;
extern "C" Data** __fastcall AssignString(Data** to, int, Data** from) { ++g_assigned; *to = *from; return to; }
extern "C" Data** __fastcall AssignText(Data** to, int, const char* text) { if (!text || *text) std::exit(3); ++g_emptied; *to = 0; return to; }

int main()
{
    Data front = { "front", 5 }, back = { "back", 4 };
    for (int modes = 0; modes < 4; ++modes) for (int user = 0; user < 2; ++user) {
        Console c, want;
        std::memset(&c, 0xCD, sizeof c);
        c.Front.Text = &front; c.Front.User = !user; c.Front.Cursor = 5; c.Back.Text = &back; c.Back.User = user != 0; c.Back.Cursor = 4;
        c.HistoryMode = (modes & 1) != 0; c.Guess = (modes & 2) != 0;
        want = c;
        if (modes) {
            want.Front.Text = &back; want.Front.User = user != 0; want.Front.Cursor = 4;
            if (modes & 2) want.Guess = false; else want.HistoryMode = false;
        } else { want.Front.Text = 0; want.Front.User = false; want.Front.Cursor = 0; }
        g_assigned = g_emptied = 0;
        Revert(&c);
        if (g_assigned != (modes ? 1 : 0) || g_emptied != (modes ? 0 : 1) || std::memcmp(&c, &want, sizeof c)) { std::printf("009ea660_TEST FAIL modes %d\n", modes); return 1; }
    }
    std::printf("009ea660_TEST PASS\n");
    return 0;
}
