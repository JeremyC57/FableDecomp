// test_CEngineClothRendererSSE.cpp -- dual-path test of engine/CEngineClothRendererSSE.h (GF_SSE_ADD_TRIANGLE_NORMAL, the SSE
// triangle-normal block of CEngineClothRenderer::CalculateVertexNormals 0x00BB1F50) against an in-test lane loop written from the
// instruction list (independently of the header's twin) and, in the dual-path build, against fable_portable::AddTriangleNormalSSE.
// Inputs are dyadic (small multiples of 2^-4), so every subps / mulps / addps result is exact and the build's path, the reference
// and the twin must agree bit for bit. Lane 3 of the face normal is a.x*b.x - a.x*b.x: +0 for finite inputs, NaN when a.x*b.x is
// infinite (the last case: an infinite p2.x; a NaN result is checked as NaN in both, every other value bit for bit). A repeated corner index (two corners on one vertex) checks the asm's order: all
// three corner normals are loaded, then summed, then stored corner 0, 1, 2, so the last store wins.
// Build modes as the other tests (tools/decomp_pipeline/portable_twins_check.py).
#include <stdio.h>
#include <string.h>
#include "engine/CEngineClothRendererSSE.h"
#include "fable_test_mode.h"

struct FABLE_TEST_ALIGN16 Vec4 { float v[4]; };
enum { kVerts = 6 };

static void ByMacro(const Vec4* positionArray, Vec4* normalArray, unsigned long i0, unsigned long i1, unsigned long i2)
{
    const void* positions = positionArray;              // plain locals: an asm operand names the variable itself
    void* normals = normalArray;
    unsigned long index0 = i0, index1 = i1, index2 = i2;
    GF_SSE_ADD_TRIANGLE_NORMAL(positions, normals, index0, index1, index2);
}

// the reference: shufps 9 = (1,2,0,0), shufps 0x12 = (2,0,1,0); n = shuf9(a)*shuf12(b) - shuf12(a)*shuf9(b), a = p2-p0, b = p1-p0
static void Reference(const Vec4* p, Vec4* n, unsigned long i0, unsigned long i1, unsigned long i2)
{
    static const int s9[4] = { 1, 2, 0, 0 }, s12[4] = { 2, 0, 1, 0 };
    float a[4], b[4], f[4];
    for (int k = 0; k < 4; ++k) { a[k] = p[i2].v[k] - p[i0].v[k]; b[k] = p[i1].v[k] - p[i0].v[k]; }
    for (int k = 0; k < 3; ++k) { float x = a[s9[k]] * b[s12[k]]; float y = a[s12[k]] * b[s9[k]]; f[k] = x - y; }
    // lane 3 is p - p (p = a.x*b.x): VC7.1 /O2 folds a written `p - p` to 0, so the reference states the IEEE result from
    // p's bits: +0 when p is finite, NaN when p is infinite or NaN (exponent all ones)
    float p3 = a[0] * b[0]; unsigned int bits; memcpy(&bits, &p3, sizeof bits);
    if ((bits & 0x7f800000u) == 0x7f800000u) { unsigned int q = 0xffc00000u; memcpy(&f[3], &q, sizeof q); } else f[3] = 0.0f;
    float c0[4], c1[4], c2[4];
    for (int k = 0; k < 4; ++k) { c0[k] = n[i0].v[k] + f[k]; c1[k] = n[i1].v[k] + f[k]; c2[k] = n[i2].v[k] + f[k]; }
    memcpy(n[i0].v, c0, sizeof c0); memcpy(n[i1].v, c1, sizeof c1); memcpy(n[i2].v, c2, sizeof c2);
}

static int IsNaN(float x) { return x != x; }
static float Infinity() { unsigned int bits = 0x7f800000u; float f; memcpy(&f, &bits, sizeof f); return f; }   // no constant 1/0 (VC7.1 C2124)
// nanOk: the infinite case, where a NaN result is checked as NaN (its payload is the hardware's default NaN on both paths, but the
// test does not depend on it); every other value is compared bit for bit.
static int Same(const Vec4* got, const Vec4* want, int nanOk, const char* what, const char* name)
{
    int bad = 0;
    for (int i = 0; i < kVerts; ++i)
        for (int k = 0; k < 4; ++k) {
            float g = got[i].v[k], w = want[i].v[k];
            int ok = (nanOk && IsNaN(w)) ? IsNaN(g) : memcmp(&g, &w, sizeof g) == 0;
            if (!ok) { if (bad < 4) printf("  %s %s: normal[%d][%d] = %.9g, want %.9g\n", name, what, i, k, g, w); ++bad; }
        }
    return bad;
}

struct Case { const char* name; unsigned long i0, i1, i2; int inf; };

int main()
{
    int bad = 0;
    static const Case cases[] = {
        { "distinct corners", 0, 1, 2, 0 },
        { "reversed winding", 3, 5, 4, 0 },
        { "corner 0 = corner 2", 1, 4, 1, 0 },          // the third store (corner 2) wins
        { "corner 1 = corner 2", 2, 5, 5, 0 },
        { "infinite x (lane 3 NaN)", 0, 3, 5, 1 },
    };
    for (unsigned ci = 0; ci < sizeof cases / sizeof cases[0]; ++ci) {
        const Case& c = cases[ci];
        Vec4 pos[kVerts], init[kVerts];
        for (int i = 0; i < kVerts; ++i)
            for (int k = 0; k < 4; ++k) {
                pos[i].v[k] = (float)(((i * 7 + k * 3) % 11) - 5) * 0.0625f;      // dyadic, mixed signs
                init[i].v[k] = (float)(((i * 5 + k) % 9) - 4) * 0.125f;
            }
        if (c.inf) { pos[c.i2].v[0] = Infinity(); pos[c.i1].v[0] = 0.5f; pos[c.i0].v[0] = 0.25f; }
        Vec4 want[kVerts], got[kVerts];
        memcpy(want, init, sizeof init); memcpy(got, init, sizeof init);
        Reference(pos, want, c.i0, c.i1, c.i2);
        ByMacro(pos, got, c.i0, c.i1, c.i2);            // the build's path: the asm block, or the twin under FABLE_PORTABLE
        bad += Same(got, want, c.inf, "macro v reference", c.name);
#ifdef FABLE_TEST_DUAL
        Vec4 twin[kVerts];
        memcpy(twin, init, sizeof init);
        fable_portable::AddTriangleNormalSSE(pos, twin, c.i0, c.i1, c.i2);
        bad += Same(twin, got, c.inf, "twin v asm", c.name);
#endif
    }
    printf("test_CEngineClothRendererSSE %s: %s (%u cases)\n", kFableTestMode, bad ? "FAIL" : "PASS",
           (unsigned)(sizeof cases / sizeof cases[0]));
    return bad ? 1 : 0;
}
