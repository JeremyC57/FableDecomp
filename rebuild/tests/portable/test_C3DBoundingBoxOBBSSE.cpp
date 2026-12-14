// test_C3DBoundingBoxOBBSSE.cpp -- dual-path test of engine/C3DBoundingBoxOBBSSE.h (GF_SSE_BOX_INITIALISE_FROM_OBB, the SSE block
// of C3DBoundingBox::InitialiseFromOBB 0x00ADE080). Three input families, each lane of each vector checked bit for bit:
//   special  -- 4096 vectors over +0, -0, 0.5, -1.5, 1 + ulp, 2^23, the smallest denormal, +inf, -inf and one quiet-NaN payload
//               (equal values, signed-zero ties and NaN make minps / maxps keep their second operand; inf - inf gives the default NaN);
//   random   -- 16384 vectors of random finite bit patterns (any exponent, denormals included);
//   rounding -- 16384 vectors with exponents near 1 so that every sum and difference rounds.
// The asm path is checked against the eight-corner reference (minps / maxps semantics in C++) and, in the dual build, against the
// fable_portable twin. One NaN payload only: when both operands of a sum are NaN, SSE keeps the first and the twin leaves it to the
// compiler (the header's Semantics line).
#include <stdio.h>
#include <string.h>
#include "engine/C3DBoundingBoxOBBSSE.h"
#include "fable_test_mode.h"
struct FourFloats { float X, Y, Z, W; };
static float FourFloats::* const kLane[4] = { &FourFloats::X, &FourFloats::Y, &FourFloats::Z, &FourFloats::W };

static float Value(unsigned int raw) { float f; memcpy(&f, &raw, sizeof f); return f; }
static unsigned int Next(unsigned int& seed) { seed = 1664525u * seed + 1013904223u; return seed; }
static unsigned int RandomFinite(unsigned int& seed)
{
    unsigned int u = Next(seed) ^ (Next(seed) >> 16);
    return ((u & 0x7f800000u) == 0x7f800000u) ? (u & 0xbfffffffu) : u;    // NaN / inf exponent -> a finite one
}
static unsigned int RandomNearOne(unsigned int& seed)
{
    unsigned int u = Next(seed);
    return (u & 0x807fffffu) | ((124u + (Next(seed) >> 29)) << 23);         // +/- [2^-3, 2^5), full mantissa
}
static void Reference(float c, const FourFloats* d, float FourFloats::*lane, float& lo, float& hi)
{
    float corners[8];
    for (int i = 0; i < 4; ++i) { corners[2 * i] = c + d[i].*lane; corners[2 * i + 1] = c - d[i].*lane; }
    lo = corners[0] < corners[1] ? corners[0] : corners[1];
    hi = corners[0] > corners[1] ? corners[0] : corners[1];
    for (int i = 2; i < 8; ++i) {
        lo = lo < corners[i] ? lo : corners[i];
        hi = hi > corners[i] ? hi : corners[i];
    }
}
static int Check(const FourFloats& center, const FourFloats* diag)
{
    float FourFloats::* const* lane = kLane;
    GF_SSE_OBB_ALIGN16 FourFloats c = center, d[4], min_coord, max_coord;
    for (int i = 0; i < 4; ++i) d[i] = diag[i];
    FourFloats refLow, refHigh;
    for (int j = 0; j < 4; ++j) Reference(c.*lane[j], d, lane[j], refLow.*lane[j], refHigh.*lane[j]);
    FourFloats* directions = d;
    GF_SSE_BOX_INITIALISE_FROM_OBB(c, directions, min_coord, max_coord);
    int bad = memcmp(&min_coord, &refLow, sizeof min_coord) != 0 || memcmp(&max_coord, &refHigh, sizeof max_coord) != 0;
#ifdef FABLE_TEST_DUAL
    FourFloats twinLow, twinHigh;
    fable_portable::BoxExtentsFromOBBSSE(c, (const FourFloats*)d, twinLow, twinHigh);
    bad += memcmp(&min_coord, &twinLow, sizeof min_coord) != 0 || memcmp(&max_coord, &twinHigh, sizeof max_coord) != 0;
#endif
    return bad;
}
int main()
{
    static const unsigned int special[10] = { 0x00000000u, 0x80000000u, 0x3f000000u, 0xbfc00000u, 0x3f800001u, 0x4b000000u,
                                              0x00000001u, 0x7f800000u, 0xff800000u, 0x7fc02567u };
    unsigned int seed = 17;
    int errors = 0, n = 0;
    for (int family = 0; family < 3; ++family) {
        int count = family == 0 ? 4096 : 16384;
        for (int k = 0; k < count; ++k, ++n) {
            FourFloats center, diag[4];
            for (int j = 0; j < 4; ++j) {
                unsigned int raw = family == 0 ? special[(k + j) % 10] : family == 1 ? RandomFinite(seed) : RandomNearOne(seed);
                center.*kLane[j] = Value(raw);
                for (int i = 0; i < 4; ++i) {
                    raw = family == 0 ? special[(Next(seed) >> 16) % 10] : family == 1 ? RandomFinite(seed) : RandomNearOne(seed);
                    diag[i].*kLane[j] = Value(raw);
                }
            }
            int e = Check(center, diag);
            if (e && errors < 8)
                printf("  family %d vector %d differs\n", family, k);
            errors += e;
        }
    }
    printf("test_C3DBoundingBoxOBBSSE %s: %s (%d vectors, %d errors)\n", kFableTestMode, errors ? "FAIL" : "PASS", n, errors);
    return errors != 0;
}
