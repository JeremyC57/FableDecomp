// Behaviour test for 0x004364C0 CDisplayEngine::GetScreenFadeOutAlpha() const: links the row's object; the row and its callees are bound by their linker names.
#pragma comment(linker, "/alternatename:?DELTA_NOTIONAL_ZERO@@3MB=_g_delta")
#pragma comment(linker, "/alternatename:@row@8=?GetScreenFadeOutAlpha@CDisplayEngine@@QBEEXZ")
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) if (!(x)) { printf("FAIL case %d line %d\n", g_case, __LINE__); return 1; }
static int g_case;
extern "C" const float g_delta = 0.0001f;   // DELTA_NOTIONAL_ZERO
extern "C" unsigned char __fastcall row(const void* t, void*);
static unsigned char g_engine[0x140];
struct Fade { unsigned char active, p1[3]; float in_time, out_time; unsigned char closing, opening, p2[2]; float open_timer, close_timer; unsigned char colour[4]; };   // +0xBC

int main()
{
    static const float times[] = { 0.0f, 0.00005f, 1.0f, 2.0f, 5.0f }, parts[] = { 0.0f, 0.25f, 0.5f, 0.75f, 1.0f };
    for (int state = 0; state < 8; ++state) for (int in = 0; in < 5; ++in) for (int out = 0; out < 5; ++out) for (int p = 0; p < 5; ++p) {
        ++g_case; memset(g_engine, 0x5a, sizeof g_engine); Fade* f = (Fade*)(g_engine + 0xbc);
        f->active = (unsigned char)(state & 1); f->closing = (unsigned char)(state >> 1 & 1); f->opening = (unsigned char)(state >> 2 & 1);
        f->in_time = times[in]; f->out_time = times[out]; f->open_timer = times[in] * parts[p]; f->close_timer = times[out] * parts[4 - p];
        static const int bytes[] = { 0, 63, 127, 191, 255 }; int want;      // parts * 255, cut off
        if (f->opening) want = in < 2 ? 255 : bytes[p]; else if (f->closing) want = out < 2 ? 255 : bytes[4 - p]; else want = f->active ? 255 : 0;
        unsigned char before[sizeof g_engine]; memcpy(before, g_engine, sizeof before);
        CHECK(row(g_engine, 0) == want); CHECK(memcmp(before, g_engine, sizeof before) == 0);
    }
    puts("004364c0_TEST PASS");
    return 0;
}
