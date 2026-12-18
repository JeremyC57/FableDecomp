// Leaf: ??D@YA?AVF32vec4@@ABV0@0@Z
// PLAN5: Unique exact match of the entire SDK function section in retail. The 31-byte operator* performs mulps on two const references.
// MulPS_00c889b0(__m128 a, __m128 b) -- the SSE product of two four-float vectors (both passed by hidden reference, the result by hidden pointer)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C889B0, length 31 bytes.
// The chunk label (CMovie::GetSize) is propagated; named by effect. Shape: a frame-pointer prologue with `and esp,-16` for the aligned type, `movaps` / `mulps`, `ret`.
#include <xmmintrin.h>

class F32vec4 { public: __m128 m; };

inline F32vec4 __cdecl operator*(const F32vec4& a, const F32vec4& b)
{
    F32vec4 r;
    r.m = _mm_mul_ps(a.m, b.m);
    return r;
}

// Fidelity: scaffolding, not retail: reference the fvec.h inline so VC7.1 emits the same pick-any copy as CMixKernelsSSE.
namespace { F32vec4 MixVectors(const F32vec4& a, const F32vec4& b) { return a * b; } }
