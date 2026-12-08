// std::fill<const CVertexShaderConstantLayout**,const CVertexShaderConstantLayout*>(const CVertexShaderConstantLayout** first, const CVertexShaderConstantLayout** last, const CVertexShaderConstantLayout* const& val) -- STLport fill: store val into every slot of [first, last)
// Leaf: ??$fill@PAPBVCVertexShaderConstantLayout@@PBV1@@std@@YIXPAPBVCVertexShaderConstantLayout@@0ABQBV1@@Z
// Name (agentDEF61 2026-12-08, run fill; was the made-up ?fill_ENavigatorType@@..., an engine enum carried over a byte-identical body).
//   Retail has no ICF here: each fill copy is a separate address, so the instance is the one its only caller names. Callers
//   0x0098D094, 0x0098D0EE both sit in 0x0098D000 vector<const CVertexShaderConstantLayout*>::_M_fill_insert (STLport calls fill(pos, ..., x_copy) with its own
//   element type). Element evidence: Ego_r.pdb CShaderRenderManager +0x0C `CArray<const CVertexShaderConstantLayout*> VertexShaderConstantLayouts` (a vector<const CVertexShaderConstantLayout*>; Ego_r / FableWin list the vector's own members); every retail caller of its resize 0x0098D870 passes that member (`lea ecx,[esi+0Ch]` at 0x0098AD40 / 0x0098B258 / 0x0098B2A0) or is the resize(n) wrapper 0x0098DA70, and binder 0x0098ACF0 already binds 0x0098D870 as vector<const CVertexShaderConstantLayout*>::resize. No PDB set has the fill instance: its spelling is the template's (as fillnav1's CSurface).
// Retail: Fable.exe (TLC, VC7.1) @ 0x0098C120, 31 bytes, `ret 4` (__fastcall: first in ecx, last in edx, the value reference on the stack).
// Shape: STLport 4.x `fill(first, last, const T& val) { for (; first != last; ++first) *first = val; }` (the 0x0050E500 / fillnav1 form).
class CVertexShaderConstantLayout;

namespace std {

template <class ForwardIter, class T>
void __fastcall fill(ForwardIter first, ForwardIter last, const T& val)
{
    for (; first != last; ++first)
        *first = val;
}

template void __fastcall fill<const CVertexShaderConstantLayout**, const CVertexShaderConstantLayout*>(const CVertexShaderConstantLayout** first, const CVertexShaderConstantLayout** last, const CVertexShaderConstantLayout* const& val);

}
