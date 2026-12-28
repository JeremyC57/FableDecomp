// Behaviour test for 0x009EA4F0, CConsoleCommandLine::Reset(). It links the row's object.
// The text is assigned the empty literal once, the user-entry flag and the cursor are cleared, and nothing else changes.
#include <cstdio>
#include <cstdlib>
#include <cstring>

#pragma comment(linker, "/alternatename:@Reset@4=?Reset@CConsoleCommandLine@@AAEXXZ")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@PBD@Z=@AssignText@12")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=_Unexpected")

extern "C" void Unexpected() { std::printf("FAIL unexpected call\n"); std::exit(2); }
struct Data { const char* Chars; long Length; };
struct Line { void* Table; Data* Text; bool User; long Cursor; };
extern "C" void __fastcall Reset(Line* line);

static Data g_empty = { "", 0 };
static Data** g_to;
static int g_assigned;
extern "C" Data** __fastcall AssignText(Data** to, int, const char* text) { if (!text || *text || to != g_to) std::exit(3); ++g_assigned; *to = &g_empty; return to; }

int main()
{
    Data typed = { "god", 3 };
    static const long cursors[4] = { 0, 1, 7, -1 };
    for (int i = 0; i < 8; ++i) {
        Line line, want;
        std::memset(&line, 0xCD, sizeof line);
        line.Text = &typed; line.User = (i & 4) != 0; line.Cursor = cursors[i & 3];
        want = line;
        want.Text = &g_empty; want.User = false; want.Cursor = 0;
        g_assigned = 0; g_to = &line.Text;
        Reset(&line);
        if (g_assigned != 1 || std::memcmp(&line, &want, sizeof line)) { std::printf("009ea4f0_TEST FAIL case %d\n", i); return 1; }
    }
    std::printf("009ea4f0_TEST PASS\n");
    return 0;
}
