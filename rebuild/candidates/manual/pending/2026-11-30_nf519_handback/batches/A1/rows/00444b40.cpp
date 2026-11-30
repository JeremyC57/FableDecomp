// CCountedPointer::Reset(T* data) -- (CCountedPointer<NPlayerGui::CDrawMeleeActionButtonEffects>) drop the current share (destroying the pointee on the last reference), then adopt data with a fresh count block
// Leaf: ?Reset@?$CCountedPointer@VCDrawMeleeActionButtonEffects@NPlayerGui@@@@QAEXPAVCDrawMeleeActionButtonEffects@NPlayerGui@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00444B40, 103 bytes, thiscall, `ret 4`. Stores DeleteData 0x00443AA0.
// Names: Ego_r.pdb + FableWin.pdb ?Reset@?$CCountedPointer@VCDrawMeleeActionButtonEffects@NPlayerGui@@@@QAEXPAVCDrawMeleeActionButtonEffects@NPlayerGui@@@Z
//   (renamed rename1, 2026-10-24); the landed CPlayerGui::CPlayerGui 0x0043B570 calls it at 0x0043C25A. The deleter the body stores,
//   0x00443AA0, is ?DeleteData@?$CCountedPointer@VCDrawMeleeActionButtonEffects@NPlayerGui@@@@SIXPAX@Z (Ego_r + FableWin).
// Form (NF519, 2026-11-30; R514-1, NF518 A1's form): was a row-local CCountedPointer / CCPPointerInfo model with the same self. Now NF428's
//   form (landed siblings 0x004441A0 / 0x00444750 / 0x00444980 / 0x00445120 / 0x00445520; NF371 R1 form b): the explicit instantiation of
//   engine/CCountedPointer.h's member; FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY leaves the stored deleter an external reference to its owner row.
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#include "engine/CCountedPointer.h"
namespace NPlayerGui { class CDrawMeleeActionButtonEffects; }

template void CCountedPointer<NPlayerGui::CDrawMeleeActionButtonEffects>::Reset(NPlayerGui::CDrawMeleeActionButtonEffects*);
