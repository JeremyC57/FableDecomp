// CCountedPointer::Reset(T* data) -- (CCountedPointer<NPlayerGui::CDrawAbilityButtons>) drop the current share (destroying the pointee on the last reference), then adopt data with a fresh count block
// Leaf: ?Reset@?$CCountedPointer@VCDrawAbilityButtons@NPlayerGui@@@@QAEXPAVCDrawAbilityButtons@NPlayerGui@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00444980, 103 bytes, thiscall, `ret 4`. Stores DeleteData 0x004439C0.
// Names (NF518, 2026-11-30; R514-1; was the stand-in CCountedPointer_004439c0::Reset with a local count-block model, self
//   ?Reset@CCountedPointer_004439c0@@QAEXPAX@Z, storing the stand-in deleter ?Destroy_004439c0@@YIXPAX@Z): the landed CPlayerGui::CPlayerGui 0x0043B570
//   binds ?Reset@?$CCountedPointer@VCDrawAbilityButtons@NPlayerGui@@@@QAEXPAVCDrawAbilityButtons@NPlayerGui@@@Z at this address (table; Ego_r +
//   FableWin); Ego_r CPlayerGui::PDrawAbilityButtons is CCountedPointer<NPlayerGui::CDrawAbilityButtons>. The deleter the body stores,
//   0x004439C0, is ?DeleteData@?$CCountedPointer@VCDrawAbilityButtons@NPlayerGui@@@@SIXPAX@Z (Ego_r + FableWin; its row lands in the same batch).
// Form (NF428, landed siblings 0x004441A0 / 0x004440C0 / 0x00444670 / 0x00444750 / 0x00445120; NF371 R1 form b): the explicit instantiation of
//   engine/CCountedPointer.h's member; FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY leaves the stored deleter an external reference to its owner row.
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#include "engine/CCountedPointer.h"
namespace NPlayerGui { class CDrawAbilityButtons; }

template void CCountedPointer<NPlayerGui::CDrawAbilityButtons>::Reset(NPlayerGui::CDrawAbilityButtons*);
