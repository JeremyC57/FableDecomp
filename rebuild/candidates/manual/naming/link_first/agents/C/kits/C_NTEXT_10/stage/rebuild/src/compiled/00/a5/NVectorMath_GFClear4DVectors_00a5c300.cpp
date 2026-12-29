// NVectorMath::GFClear4DVectors(C4DVector* dst, unsigned long count, const C4DVector& value) -- fill `count` aligned 4D vectors with one value: an SSE `movups`/`movaps` store loop when the CPU has SSE, else a copy of the value handed to std::fill_n 0x00A5C510
// Leaf: ?GFClear4DVectors@NVectorMath@@YAXPAVC4DVector@@KABV2@@Z
// Retail-asm: 0x00A5C30F..0x00A5C326 `mov eax,[ebp+10h] ; mov edx,[ebp+8] ; movups xmm0,[eax] ; mov ecx,[ebp+0Ch] ; test ecx,ecx ; je ; movaps [edx],xmm0 ; add edx,10h ; dec ecx ; jne` -- a hand SSE fill loop (10 instructions, a je and the loop jne: rasm1 family (f)) inside the plain ebp frame: fixed registers and an unaligned load of the value next to aligned stores, which the xmmintrin spelling does not produce (rasm1 probe: intrinsics build an `and esp,-16` frame). The SSE flag test, the scalar fallback (the value copied dword by dword into a frame local and passed by address) and the frame are C++.
// Helper (2026-11-05 asm migration): the retail inline-asm block is the shared engine/NVectorMathSSE.h (byte-matching path + FABLE_PORTABLE twin); the row has
//   no asm of its own. C++/intrinsic attempts: the batch ATTEMPTS.tsv, family SSE_NVECTORMATH.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A5C300, 89 bytes (+7 int3), __cdecl, plain `ret`. Globals: the SSE-available byte
//   0x013D2880. Callee: std::fill_n 0x00A5C510 (__fastcall: dst in ecx, count in edx, the value pointer pushed).
#include "engine/NVectorMathSSE.h"
#include "engine/C4DVector.h"
extern bool GEnableSIMD;                                          // 0x013D2880
namespace std {
template <class _OutputIter, class _Size, class _Tp>
_OutputIter __fastcall fill_n(_OutputIter __first, _Size __n, const _Tp& __val);   // 0x00A5C510
}
namespace NVectorMath {
#pragma optimize("y", off)
void GFClear4DVectors(C4DVector* dst, unsigned long count, const C4DVector& value)
{
    if (GEnableSIMD) {
        GF_SSE_CLEAR_4D_VECTORS(value, dst, count);   // a reference is its address in the frame: `mov eax,[ebp+10h]`
    } else
    {
        C4DVector copy = value;
        std::fill_n(dst, count, copy);
    }
}
}   // namespace NVectorMath