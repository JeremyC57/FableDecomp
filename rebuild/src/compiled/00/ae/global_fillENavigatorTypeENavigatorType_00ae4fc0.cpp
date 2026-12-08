// std::fill<C3DClothRenderVertex*,C3DClothRenderVertex>(C3DClothRenderVertex* first, C3DClothRenderVertex* last, const C3DClothRenderVertex& val) -- STLport fill: store val into every slot of [first, last)
// Leaf: ??$fill@PAVC3DClothRenderVertex@@V1@@std@@YIXPAVC3DClothRenderVertex@@0ABV1@@Z
// Name (agentDEF61 2026-12-08, run fill; was the made-up ?fill_ENavigatorType@@YIXPAW4ENavigatorType@@00@Z, an engine enum carried over a
//   byte-identical body). Retail has no ICF here: each fill copy is a separate address, so the instance is the one its only caller names.
//   Callers 0x00AE701D and 0x00AE7077 both sit in 0x00AE6F90 vector<C3DClothRenderVertex>::_M_fill_insert (STLport calls fill(pos, ..., x_copy) with its
//   own element type). Element evidence: Ego_r.pdb CParticleProgram +0xBC `CArray<C3DClothRenderVertex> RenderVertices` (C3DClothRenderVertex: class, 4 bytes, two unsigned short); CParticleProgram::ReadFromFile 0x00AE3C30 (`RenderVertices.resize(no_render_verts)`) already binds the resize 0x00AE7830 as vector<C3DClothRenderVertex>::resize(n, const T&), the only other caller 0x00AE7AFA is the unmanifested one-argument resize(n) 0x00AE7AF0 (passes its own stack word, the empty C3DClothRenderVertex() ctor), the landed overflow 0x00AE6B80's self is already vector<C3DClothRenderVertex>::_M_insert_overflow, and FableWin.pdb has ??$fill@PAVC3DClothRenderVertex@@V1@@std@@YIXPAVC3DClothRenderVertex@@0ABV1@@Z.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AE4FC0, 31 bytes, `ret 4` (__fastcall: first in ecx, last in edx, the value reference on the stack);
//   the 4-byte class assignment is one dword load / store.
// Shape: STLport 4.x `fill(first, last, const T& val) { for (; first != last; ++first) *first = val; }` (the 0x0050E500 / fillnav1 form).
#include "engine/C3DClothRenderVertex.h"

namespace std {

template <class ForwardIter, class T>
void __fastcall fill(ForwardIter first, ForwardIter last, const T& val)
{
    for (; first != last; ++first)
        *first = val;
}

template void __fastcall fill<C3DClothRenderVertex*, C3DClothRenderVertex>(C3DClothRenderVertex* first, C3DClothRenderVertex* last, const C3DClothRenderVertex& val);

}
