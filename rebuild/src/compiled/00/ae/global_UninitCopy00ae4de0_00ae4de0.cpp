// std::__uninitialized_copy<C3DClothRenderVertex*,C3DClothRenderVertex*>(C3DClothRenderVertex* first, C3DClothRenderVertex* last, C3DClothRenderVertex* result, const __false_type&) -- STLport placement copy of
//   [first, last) to result for an element without a __type_traits specialisation; returns the advanced destination
// Leaf: ??$__uninitialized_copy@PAVC3DClothRenderVertex@@PAV1@@std@@YIPAVC3DClothRenderVertex@@PAV1@00ABU__false_type@0@@Z
// Name (agentDEF61 2026-12-08, run fill; was the made-up ?UninitCopy_00ae4de0@@YIPAUSElement@@PBU1@0PAU1@UCRetailAllocator@@@Z, a 4-byte
//   POD model): the landed binder 0x00AE6F90 vector<C3DClothRenderVertex>::_M_fill_insert calls it twice (0x00AE6FE8, 0x00AE7056) through
//   STLport's `__uninitialized_copy(.., __false_type)` and binds it by that spelling. Element evidence: Ego_r.pdb CParticleProgram +0xBC `CArray<C3DClothRenderVertex> RenderVertices` (C3DClothRenderVertex: class, 4 bytes, two unsigned short); CParticleProgram::ReadFromFile 0x00AE3C30 (`RenderVertices.resize(no_render_verts)`) already binds the resize 0x00AE7830 as vector<C3DClothRenderVertex>::resize(n, const T&), the only other caller 0x00AE7AFA is the unmanifested one-argument resize(n) 0x00AE7AF0 (passes its own stack word, the empty C3DClothRenderVertex() ctor), the landed overflow 0x00AE6B80's self is already vector<C3DClothRenderVertex>::_M_insert_overflow, and FableWin.pdb has ??$fill@PAVC3DClothRenderVertex@@V1@@std@@YIXPAVC3DClothRenderVertex@@0ABV1@@Z.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AE4DE0, 38 bytes, __fastcall (first ecx, last edx; result and the empty __false_type reference on
//   the stack, `ret 8`).
// Shape: `cmp ecx,edx ; mov eax,[result] ; je ; push esi ; L: test eax,eax ; je N ; <copy 4 bytes> ; N: add ecx,4 ; add eax,4 ; cmp ; jne L`:
//   each copy is a placement new (<new>'s throw() form, hence the null test on the placement address). Speed TU (the loop head is padded).
#include <new>
#include "engine/C3DClothRenderVertex.h"

namespace std {

struct __false_type { __false_type() { } };

template <class _T1, class _T2> inline void _Construct(_T1* __p, const _T2& __val) { new (__p) _T1(__val); }

template <class _InputIter, class _ForwardIter>
_ForwardIter __fastcall __uninitialized_copy(_InputIter __first, _InputIter __last, _ForwardIter __result, const __false_type&)
{
    _ForwardIter __cur = __result;
    for (; __first != __last; ++__first, ++__cur)
        _Construct(&*__cur, *__first);
    return __cur;
}

template C3DClothRenderVertex* __fastcall __uninitialized_copy<C3DClothRenderVertex*, C3DClothRenderVertex*>(C3DClothRenderVertex*, C3DClothRenderVertex*, C3DClothRenderVertex*, const __false_type&);

}
