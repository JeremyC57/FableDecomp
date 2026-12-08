// std::uninitialized_fill_n(C3DClothRenderVertex* first, unsigned int n, const C3DClothRenderVertex& x) -- STLport placement fill of n raw 4-byte slots with x, returns the end
// Leaf: ??$uninitialized_fill_n@PAVC3DClothRenderVertex@@IV1@@std@@YIPAVC3DClothRenderVertex@@PAV1@IABV1@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AE4FE0, 34 bytes, /Gr `__fastcall` (first ecx, n edx, &x on the stack), `ret 4`.
// Identity (agentDEF61 2026-12-08, run fill): element `C3DClothRenderVertex` (by value), was the placeholder enum `CUnprovenEnum4_00ae4fe0`. Ego_r.pdb CParticleProgram +0xBC `CArray<C3DClothRenderVertex> RenderVertices` (C3DClothRenderVertex: class, 4 bytes, two unsigned short); CParticleProgram::ReadFromFile 0x00AE3C30 (`RenderVertices.resize(no_render_verts)`) already binds the resize 0x00AE7830 as vector<C3DClothRenderVertex>::resize(n, const T&), the only other caller 0x00AE7AFA is the unmanifested one-argument resize(n) 0x00AE7AF0 (passes its own stack word, the empty C3DClothRenderVertex() ctor), the landed overflow 0x00AE6B80's self is already vector<C3DClothRenderVertex>::_M_insert_overflow, and FableWin.pdb has ??$fill@PAVC3DClothRenderVertex@@V1@@std@@YIXPAVC3DClothRenderVertex@@0ABV1@@Z.
// Shape (family K076, representative 0x0040EA70): STLport 4.6 `uninitialized_fill_n` dispatching to
//   `__uninitialized_fill_n(first, n, x, __false_type())` (no __type_traits specialisation for the element), inlined:
//   unsigned n (`test edx,edx ; jbe`), the placement new's null test, one dword copy per slot (the landed K022/H-family fill).
inline void* operator new(unsigned int, void* where) { return where; }
#include "engine/C3DClothRenderVertex.h"            // Ego_r.pdb class C3DClothRenderVertex (4 bytes), the shared header

namespace std {
struct __false_type { __false_type() { } };
template <class _T1, class _T2> inline void _Construct(_T1* __p, const _T2& __val) { new (__p) _T1(__val); }
template <class _ForwardIter, class _Size, class _Tp>
inline _ForwardIter __uninitialized_fill_n(_ForwardIter __first, _Size __n, const _Tp& __x, const __false_type&)
{
    _ForwardIter __cur = __first;
    for (; __n > 0; --__n, ++__cur)
        _Construct(&*__cur, __x);
    return __cur;
}
template <class _ForwardIter, class _Size, class _Tp>
_ForwardIter __fastcall uninitialized_fill_n(_ForwardIter __first, _Size __n, const _Tp& __x)
{
    return __uninitialized_fill_n(__first, __n, __x, __false_type());
}
template C3DClothRenderVertex* __fastcall uninitialized_fill_n<C3DClothRenderVertex*, unsigned int, C3DClothRenderVertex>(C3DClothRenderVertex*, unsigned int, const C3DClothRenderVertex&);
} // namespace std