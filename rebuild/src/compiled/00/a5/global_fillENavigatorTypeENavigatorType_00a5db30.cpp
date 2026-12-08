// std::fill<CShaderBase**,CShaderBase*>(CShaderBase** first, CShaderBase** last, CShaderBase* const& val) -- STLport fill: store val into every slot of [first, last)
// Leaf: ??$fill@PAPAVCShaderBase@@PAV1@@std@@YIXPAPAVCShaderBase@@0ABQAV1@@Z
// Name (agentDEF61 2026-12-08, run fill; was the made-up ?fill_ENavigatorType@@..., an engine enum carried over a byte-identical body).
//   Retail has no ICF here: each fill copy is a separate address, so the instance is the one its only caller names. Callers
//   0x00A5E444, 0x00A5E49E both sit in 0x00A5E3B0 vector<CShaderBase*>::_M_fill_insert (STLport calls fill(pos, ..., x_copy) with its own
//   element type). Element evidence: Ego_r.pdb CShaderResource +0x08 `CArray<CShaderBase*> Shaders`; its resize 0x00A5E6A0 is called by CShaderResource::OpenShaderBank 0x00A5D7C0 on `this+8` (0x00A5D7D8..0x00A5D7E6), and that row binds it as CArray<CShaderBase*>::resize; FableWin.pdb has ??$fill@PAPAVCShaderBase@@PAV1@@std@@YIXPAPAVCShaderBase@@0ABQAV1@@Z.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A5DB30, 31 bytes, `ret 4` (__fastcall: first in ecx, last in edx, the value reference on the stack).
// Shape: STLport 4.x `fill(first, last, const T& val) { for (; first != last; ++first) *first = val; }` (the 0x0050E500 / fillnav1 form).
class CShaderBase;

namespace std {

template <class ForwardIter, class T>
void __fastcall fill(ForwardIter first, ForwardIter last, const T& val)
{
    for (; first != last; ++first)
        *first = val;
}

template void __fastcall fill<CShaderBase**, CShaderBase*>(CShaderBase** first, CShaderBase** last, CShaderBase* const& val);

}
