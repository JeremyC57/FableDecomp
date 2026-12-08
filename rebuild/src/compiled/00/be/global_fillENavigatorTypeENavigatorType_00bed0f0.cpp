// std::fill<const CTexture**,const CTexture*>(const CTexture** first, const CTexture** last, const CTexture* const& val) -- STLport fill: store val into every slot of [first, last)
// Leaf: ??$fill@PAPBVCTexture@@PBV1@@std@@YIXPAPBVCTexture@@0ABQBV1@@Z
// Name (agentDEF61 2026-12-08, run fill; was the made-up ?fill_ENavigatorType@@..., an engine enum carried over a byte-identical body).
//   Retail has no ICF here: each fill copy is a separate address, so the instance is the one its only caller names. Callers
//   0x00BEDF54, 0x00BEDFAE both sit in 0x00BEDEC0 vector<const CTexture*>::_M_fill_insert (STLport calls fill(pos, ..., x_copy) with its own
//   element type). Element evidence: its resize 0x00BEE5D0 is called by CEnginePrimitiveManagerMeshBase::GetOverlaidTextures 0x00BEC950 on its `CArray<const CTexture*>&` argument (edx -> ecx at 0x00BEC96C, PDB spelling AAV?$CArray@PBVCTexture@@@@) and by the resize(n) wrapper 0x00BEEB30; FableWin.pdb lists vector<const CTexture*>'s members. No PDB set has the fill instance: its spelling is the template's.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BED0F0, 31 bytes, `ret 4` (__fastcall: first in ecx, last in edx, the value reference on the stack).
// Shape: STLport 4.x `fill(first, last, const T& val) { for (; first != last; ++first) *first = val; }` (the 0x0050E500 / fillnav1 form).
class CTexture;

namespace std {

template <class ForwardIter, class T>
void __fastcall fill(ForwardIter first, ForwardIter last, const T& val)
{
    for (; first != last; ++first)
        *first = val;
}

template void __fastcall fill<const CTexture**, const CTexture*>(const CTexture** first, const CTexture** last, const CTexture* const& val);

}
