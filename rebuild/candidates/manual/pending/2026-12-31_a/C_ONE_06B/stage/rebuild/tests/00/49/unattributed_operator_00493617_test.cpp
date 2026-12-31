// Behaviour test for 0x00493617 CSubtitleRenderer::CEmbeddedHighlight::CEmbeddedHighlight(const CEmbeddedHighlight&): links the row's object; the row and its callees are bound by their linker names.
#pragma comment(linker, "/alternatename:??0CWideString@@QAE@ABV0@@Z=@wide_copy@12")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@wide_dtor@8")
#pragma comment(linker, "/alternatename:@row@12=??0CEmbeddedHighlight@CSubtitleRenderer@@QAE@ABV01@@Z")
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) if (!(x)) { printf("FAIL case %d line %d\n", g_case, __LINE__); return 1; }
static int g_case;
static int g_copies, g_dtors; static const void *g_to, *g_from;
extern "C" void* __fastcall wide_copy(unsigned long* t, void*, const unsigned long* other) { ++g_copies; g_to = t; g_from = other; *t = ~*other; return t; }   // marked, so that a copied pointer is seen
extern "C" void __fastcall wide_dtor(void*, void*) { ++g_dtors; }
extern "C" void* __fastcall row(void* t, void*, const void* other);
struct Highlight { unsigned long text; long index; unsigned long x, y; unsigned char split, pad[3]; };

int main()
{
    static const long indices[] = { 0, 1, -1, 0x12345678 }; static const unsigned long bits[] = { 0, 0x3f800000, 0x80000000, 0x7fa00001, 0xc2f6e979 };   // 0x7fa00001 is a signalling NaN
    for (int i = 0; i < 4; ++i) for (int x = 0; x < 5; ++x) for (int y = 0; y < 5; ++y) for (int s = 0; s < 2; ++s) {
        ++g_case; Highlight from, to[2]; memset(&from, 0x11, sizeof from); memset(to, 0xee, sizeof to); from.text = 0x00c0ffee; from.index = indices[i]; from.x = bits[x]; from.y = bits[y]; from.split = (unsigned char)s;
        Highlight kept = from; g_copies = g_dtors = 0;
        CHECK(row(&to[0], 0, &from) == &to[0]);
        CHECK(g_copies == 1 && g_dtors == 0 && g_to == &to[0].text && g_from == &from.text && to[0].text == ~from.text);
        CHECK(to[0].index == indices[i] && to[0].x == bits[x] && to[0].y == bits[y] && to[0].split == s && to[0].pad[0] == 0xee);
        for (unsigned k = 0; k < sizeof(Highlight); ++k) CHECK(((unsigned char*)&to[1])[k] == 0xee);
        CHECK(memcmp(&kept, &from, sizeof from) == 0);
    }
    puts("00493617_TEST PASS");
    return 0;
}
