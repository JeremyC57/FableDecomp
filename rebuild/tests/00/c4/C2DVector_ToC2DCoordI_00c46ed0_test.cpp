// Behaviour test of 0x00C46ED0, C2DVector::ToC2DVectorI, run on the row's own object.
// Expected from the code of Fable.exe: both parts cut off towards zero, whatever the rounding mode, into the hidden result, whose address is returned. The vector stays.
#include <cstdio>
#include <cstring>
#include <float.h>
#include <malloc.h>
extern "C" long* __fastcall Function(const float* self, int, long* result);
#pragma comment(linker, "/alternatename:@Function@12=?ToC2DVectorI@C2DVector@@QBE?AUC2DVectorI@@XZ")
int main()
{
    int g_fails = 0; static const float in[6][2] = { { 3.75f, -2.25f }, { -0.99f, 0.99f }, { 0.0f, -7.0f }, { 2000000128.0f, -2000000128.0f }, { -2.5f, 2.5f }, { 16777215.0f, 1.5f } };
    static const long out[6][2] = { { 3, -2 }, { 0, 0 }, { 0, -7 }, { 2000000128, -2000000128 }, { -2, 2 }, { 16777215, 1 } }; static const unsigned int modes[4] = { _RC_NEAR, _RC_DOWN, _RC_UP, _RC_CHOP };
    for (int run = 0; run < 24; ++run) {
        float v[4] = { 9.0f, in[run % 6][0], in[run % 6][1], 9.0f }; long r[4] = { 77, 77, 77, 77 }; _controlfp(modes[run / 6], _MCW_RC);
        char* level = (char*)_alloca(16); long* result = Function(&v[1], 0, &r[1]); if (level - (char*)_alloca(16) != 16) ++g_fails; unsigned int mode = _controlfp(0, 0) & _MCW_RC; _controlfp(_RC_NEAR, _MCW_RC);
        if (result != &r[1] || r[0] != 77 || r[1] != out[run % 6][0] || r[2] != out[run % 6][1] || r[3] != 77 || v[1] != in[run % 6][0] || v[2] != in[run % 6][1] || mode != modes[run / 6]) { ++g_fails; printf("run %d: %ld %ld\n", run, r[1], r[2]); }
    }
    printf(g_fails ? "00c46ed0_TEST FAIL\n" : "00c46ed0_TEST PASS\n"); return g_fails ? 1 : 0;
}
