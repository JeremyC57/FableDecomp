// CStreamingFontBankStateBlock::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor of a class whose own destructor is implicit
// Leaf: ??_GCStreamingFontBankStateBlock@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A5EE70, 31 bytes, thiscall `ret 4`, returns this.
// Identity: slot 0 of vftable 0x0129D594, RTTI .?AVCStreamingFontBankStateBlock@@, the only RTTI class table that points here; the spelling is in FableWin.pdb (Ego_d.pdb has the ??_E alias).
//   RTTI bases: .?AVCBankStateBlock@@.
// Shape: only CBankStateBlock has a destructor body (inline, empty), so the one vftable store left is the root's, 0x0129C82C; then the flag test and operator delete 0x00BFE9BC.
// Naming (2026-12-22, kit B_DELDTOR_2): the self was ??_GCBankStateBlock@@UAEPAXI@Z, the base class's own deleting destructor (0x009FCCA0).
// Model: the shared header classes, the unit of the landed 0x00A61F70 (CShaderBankStateBlock). The helper is never called.
#define FABLE_RETAIL_CBANKSTATEBLOCK_INLINE_DTOR
#define FABLE_RETAIL_CSTREAMINGFONTBANKSTATEBLOCK
#define FABLE_RETAIL_CSTREAMINGFONTBANKSTATEBLOCK_IMPLICIT_DTOR
#include "engine/CStreamingFontBankStateBlock.h"

namespace {
// Fidelity: scaffolding, not retail.
void* MakeOne()
{
    return new CStreamingFontBankStateBlock;
}
}
