// Links the row's object: CActionTalkBase::InitialiseDefaultCameraTags puts seven camera tags behind those that DefaultCameraTags holds, with and without room in it.
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cstdarg>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { if (++g_bad < 20) std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(const void* base, int offset) { return *(T*)((char*)base + offset); }
struct Tag { long Person, Position, Focus, FocusPosition, Zoom, View; };   // CSubtitledMessage::CCameraTag
struct Vec { char *first, *last, *end; };
extern "C" void __fastcall Row();
#pragma comment(linker, "/alternatename:@Row@0=?InitialiseDefaultCameraTags@CActionTalkBase@NTCScriptedControl@@CIXXZ")
extern "C" { Vec DefaultTags; }
#pragma comment(linker, "/alternatename:?DefaultCameraTags@CActionTalkBase@NTCScriptedControl@@0V?$vector@VCCameraTag@CSubtitledMessage@@V?$allocator@VCCameraTag@CSubtitledMessage@@@std@@@std@@A=_DefaultTags")
int main()
{
    static const Tag want[7] = {                                      // person, position, focus, focus position, zoom, view
        { 2, 3, 1, 0, 0, 1 }, { 2, 3, 1, 0, 0, 1 }, { 1, 0, 1, 0, 0, 1 }, { 1, 3, 2, 0, 0, 1 }, { 1, 5, 2, 0, 0, 1 }, { 1, 0, 1, 0, 0, 1 }, { 0, 11, 0, 6, 0, 1 } };
    static const int rooms[7] = { 0, 1, 2, 4, 5, 7, 20 }; int c, i, held; Tag* tags;
    for (c = 0; c < 7; ++c) for (held = 0; held < 2 && held <= rooms[c]; ++held) {
        tags = rooms[c] ? (Tag*)std::malloc(rooms[c] * sizeof(Tag)) : 0; if (held) std::memset(tags, 0x11, sizeof(Tag)); if (rooms[c] == 20) std::memset(tags + held, 0x22, (20 - held) * sizeof(Tag));
        DefaultTags.first = (char*)tags; DefaultTags.last = (char*)(tags + held); DefaultTags.end = (char*)(tags + rooms[c]);
        Row(); tags = (Tag*)DefaultTags.first;
        CHECK((Tag*)DefaultTags.last == tags + held + 7); CHECK(DefaultTags.end >= DefaultTags.last);
        for (i = 0; i < 7; ++i) CHECK(std::memcmp(tags + held + i, &want[i], sizeof(Tag)) == 0);
        if (held) for (i = 0; i < 6; ++i) CHECK(((long*)tags)[i] == 0x11111111);
        if (rooms[c] == 20) { CHECK((Tag*)DefaultTags.end == tags + 20); CHECK(tags[held + 7].Person == 0x22222222); }
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("007167e0_TEST PASS\n");
    return 0;
}
