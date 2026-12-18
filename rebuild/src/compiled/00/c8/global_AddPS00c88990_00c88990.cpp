// Leaf: ??H@YA?AVF32vec4@@ABV0@0@Z
// PLAN5: Unique exact match of the entire SDK function section in retail. The 31-byte operator+ performs addps on two const references.
// AddPS_00c88990(const SVector4_00c88990&, const SVector4_00c88990&) -- the SSE sum of two four-float vectors (both by reference, the result by hidden pointer)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C88990, length 31 bytes. No callees.
// The manifest label "CQuadric::operator+=" is a BSim port (0.85) and is rejected: the real CQuadric is eleven
// doubles; this is the `addps` twin of the landed MulPS_00c889b0 (0x00C889B0, `mulps`) right after it.
// Shape: `__cdecl` with the hidden result pointer at [ebp+8]; the aligned __m128 member makes VC build a
// frame-pointer prologue with `and esp,-16`. The __m128 is wrapped in a struct so it returns through the hidden
// pointer (a bare __m128 returns in xmm0).
#include <xmmintrin.h>

class F32vec4 { public: __m128 m; };

inline F32vec4 __cdecl operator+(const F32vec4& a, const F32vec4& b)
{
    F32vec4 r;
    r.m = _mm_add_ps(a.m, b.m);
    return r;
}

// Fidelity: scaffolding, not retail: reference the fvec.h inline so VC7.1 emits the same pick-any copy as CMixKernelsSSE.
namespace { F32vec4 MixVectors(const F32vec4& a, const F32vec4& b) { return a + b; } }
