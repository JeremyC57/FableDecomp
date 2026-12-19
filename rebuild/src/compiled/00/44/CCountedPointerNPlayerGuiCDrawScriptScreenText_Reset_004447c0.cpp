// CCountedPointer<NPlayerGui::CDrawScriptScreenText>::Reset(T* data) -- drop the current share (destroying the pointee on the last reference), then adopt data with a fresh count block
// Leaf: ?Reset@?$CCountedPointer@VCDrawScriptScreenText@NPlayerGui@@@@QAEXPAVCDrawScriptScreenText@NPlayerGui@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004447C0, 103 bytes, thiscall, `ret 4`. Stores DeleteData 0x004438B0 as the count block's DeleteFunc.
// Names (CX1, link-first group 1 binder; was a stand-in with a local count-block model): FableWin.pdb
//   ?Reset@?$CCountedPointer@VCDrawScriptScreenText@NPlayerGui@@@@QAEXPAVCDrawScriptScreenText@NPlayerGui@@@Z (one PDB), the spelling its caller CPlayerGui::CPlayerGui 0x0043B570
//   already binds (member +0x1E0, Ego_r.pdb CCountedPointer<NPlayerGui::CDrawScriptScreenText>); the body stores
//   CCountedPointer<NPlayerGui::CDrawScriptScreenText>::DeleteData 0x004438B0 (FableWin.pdb, same kit).
// Shape: engine/CCountedPointer.h Reset, the form of the landed 0x0067FC10: ReleaseData expanded (its trailing Data store is dead), Data = data,
//   then the count block for a non-null data re-reads Data through `this`; a failed new leaves Info 0. DeleteData is only declared
//   (_DECL_ONLY: T is incomplete here; its body is the row 0x004438B0).
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#include "engine/CCountedPointer.h"
namespace NPlayerGui { class CDrawScriptScreenText; }
template void CCountedPointer<NPlayerGui::CDrawScriptScreenText>::Reset(NPlayerGui::CDrawScriptScreenText*);
