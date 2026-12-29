// Behaviour test for 0x00CA1E50 vorbis_dBquant(x) of floor1.c, reached through a caller that quantises a list, linked with the row object.
#include <cstdio>
extern "C" int __cdecl vorbis_floor1_dBquant_caller(const float* flr, int n, int* out);

int main()
{
    static const float db[7] = { 0.0f, 1.0f, -100.0f, -139.9f, -140.0f, -200.0f, -0.25f }; static const int want[7] = { 1023, 1023, 292, 0, 0, 0, 1021 }; int out[7], i;
    bool ok = vorbis_floor1_dBquant_caller(db, 7, out) == 7;
    for (i = 0; i < 7; ++i) ok &= out[i] == want[i];
    std::printf(ok ? "00ca1e50_TEST PASS\n" : "00ca1e50_TEST FAIL\n");
    return ok ? 0 : 1;
}
