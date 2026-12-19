// CCountedPointer<NPlayerGui::CDrawWorldTime>::Reset(T* data) -- drop the current share (destroying the pointee on the last reference), then adopt data with a fresh count block
// Leaf: ?Reset@?$CCountedPointer@VCDrawWorldTime@NPlayerGui@@@@QAEXPAVCDrawWorldTime@NPlayerGui@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00444910, 103 bytes, thiscall, `ret 4`. Stores DeleteData 0x00443980 as the count block's DeleteFunc.
// Names (CX1, link-first group 1 binder; was a stand-in with a local count-block model): FableWin.pdb + Ego_r.pdb 0x00451350
//   ?Reset@?$CCountedPointer@VCDrawWorldTime@NPlayerGui@@@@QAEXPAVCDrawWorldTime@NPlayerGui@@@Z, the spelling its caller CPlayerGui::CPlayerGui 0x0043B570
//   already binds (member +0x1F8, Ego_r.pdb CCountedPointer<NPlayerGui::CDrawWorldTime>); the body stores
//   CCountedPointer<NPlayerGui::CDrawWorldTime>::DeleteData 0x00443980 (FableWin.pdb, same kit).
// Shape: engine/CCountedPointer.h Reset, the form of the landed 0x0067FC10: ReleaseData expanded (its trailing Data store is dead), Data = data,
//   then the count block for a non-null data re-reads Data through `this`; a failed new leaves Info 0. DeleteData is only declared
//   (_DECL_ONLY: T is incomplete here; its body is the row 0x00443980).
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#include "engine/CCountedPointer.h"
namespace NPlayerGui { class CDrawWorldTime; }
template void CCountedPointer<NPlayerGui::CDrawWorldTime>::Reset(NPlayerGui::CDrawWorldTime*);
