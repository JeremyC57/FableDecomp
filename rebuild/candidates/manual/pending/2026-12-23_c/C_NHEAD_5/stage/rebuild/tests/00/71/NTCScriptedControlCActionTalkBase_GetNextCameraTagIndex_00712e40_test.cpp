// Links the row's object: CActionTalkBase::GetNextCameraTagIndex with a rand of the test, for every state, current index and pair of random numbers. Expected: the table of the camera lines.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { if (++g_bad < 20) std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(const void* base, int offset) { return *(T*)((char*)base + offset); }
struct Tag { long Person, Position, Focus, FocusPosition, Zoom, View; };   // CSubtitledMessage::CCameraTag
struct Vec { char *first, *last, *end; };
extern "C" long __fastcall Row(const void* self, int, long current);
#pragma comment(linker, "/alternatename:@Row@12=?GetNextCameraTagIndex@CActionTalkBase@NTCScriptedControl@@IAEJJ@Z")
extern "C" { Vec DefaultTags; long CameraLine; unsigned char UseTags; }
#pragma comment(linker, "/alternatename:?DefaultCameraTags@CActionTalkBase@NTCScriptedControl@@0V?$vector@VCCameraTag@CSubtitledMessage@@V?$allocator@VCCameraTag@CSubtitledMessage@@@std@@@std@@A=_DefaultTags")
#pragma comment(linker, "/alternatename:?CameraLine@CActionTalkBase@NTCScriptedControl@@0W4ECameraLine@12@A=_CameraLine")
#pragma comment(linker, "/alternatename:?GlobalUseCameraTags@CActionTalkBase@NTCScriptedControl@@0_NA=_UseTags")
static int g_random[2], g_calls; int __cdecl rand() { return g_calls < 2 ? g_random[g_calls++] : ++g_bad; }
static Tag g_tags[9]; static unsigned char g_self[0x98];
static void Try(bool far_away, long line, long current, int first, int second, long want, long want_line, int calls, long position)
{
    int i; for (i = 0; i < 9; ++i) g_tags[i].Position = 100 + i; g_self[0x6D] = far_away; CameraLine = line; g_random[0] = first; g_random[1] = second; g_calls = 0;
    CHECK(Row(g_self, 0, current) == want); CHECK(CameraLine == want_line); CHECK(g_calls == calls);
    for (i = 0; i < 9; ++i) CHECK(g_tags[i].Position == (i == 6 && position ? position : 100 + i));
}
int main()
{
    long line, current, first, second; int far_away;
    static const long side[8] = { 1, 2, 0, 2, 1, 0, 0, 0 };           // without a line the tag chooses it: 0 and 4 the left, 1 and 3 the right one
    for (first = 0; first < 0x98; ++first) g_self[first] = 0;
    DefaultTags.first = (char*)g_tags; DefaultTags.last = (char*)(g_tags + 9); DefaultTags.end = DefaultTags.last;
    UseTags = 0; Try(true, 0, 5, 1, 1, 5, 0, 0, 0); g_self[0x8D] = 1; Try(true, 0, 5, 1, 1, 5, 0, 0, 0);
    UseTags = 1; Try(true, 0, 5, 1, 1, 0, 0, 0, 0); g_self[0x8D] = 0;  // the demon door always has tag 0
    for (far_away = 0; far_away < 2; ++far_away) for (line = 0; line < 4; ++line) for (current = -1; current < 9; ++current) for (first = 0; first < 6; ++first) {
        bool far_tag = far_away != 0;
        if (current == -1) { long want = first % 3 == 2 ? (far_away ? 2 : 0) : first % 3; Try(far_tag, line, current, first, 0, want, line ? line : side[want], 1, 0); continue; }
        if (first % 3 == 0) { Try(far_tag, line, current, first, 0, current, line, 1, 0); continue; }
        if (line == 3) { Try(far_tag, line, current, first, 0, -1, 3, 1, 0); continue; }
        for (second = 0; second < 9; ++second) {
            long want, position = 0;
            if (line == 0) { want = second % 8; Try(far_tag, 0, current, first, second, want, side[want], 2, 0); continue; }
            if (second % 4 == 0) want = line == 1 ? 4 : 1;
            else if (second % 4 == 1) want = line == 1 ? 0 : 3;
            else if (second % 4 == 2) want = far_away && !(line == 1 ? current == 4 || current == 0 : current == 1 || current == 3) ? 2 : current;
            else { want = 6; position = line == 1 ? 11 : 12; }
            Try(far_tag, line, current, first, second, want, line, 2, position);
        }
    }
    DefaultTags.last -= sizeof(Tag);                                  // eight tags: the last one is not drawn
    Try(true, 0, 5, 1, 7, 0, 1, 2, 0); Try(true, 0, 5, 1, 6, 6, 0, 2, 0);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00712e40_TEST PASS\n");
    return 0;
}
