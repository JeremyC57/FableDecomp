// CCountedPointer::Reset(T* data) -- (CCountedPointer<NPlayerGui::CDrawSpiritTargetingCursor>) drop the current share (destroying the pointee on the last reference), then adopt data with a fresh count block
// Leaf: ?Reset@?$CCountedPointer@VCDrawSpiritTargetingCursor@NPlayerGui@@@@QAEXPAVCDrawSpiritTargetingCursor@NPlayerGui@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00444C20, 103 bytes, thiscall, `ret 4`. Stores DeleteData 0x00443B00.
// Names (NF515, 2026-11-30; HP20 NAME_FIXES / NF514 F514-4; was the stand-in CCountedPointer_00443b00::Reset with a local count-block model, self
//   ?Reset@CCountedPointer_00443b00@@QAEXPAX@Z, storing the stand-in deleter ?Destroy_00443b00@@YIXPAX@Z): the landed CPlayerGui::CPlayerGui 0x0043B570
//   binds ?Reset@?$CCountedPointer@VCDrawSpiritTargetingCursor@NPlayerGui@@@@QAEXPAVCDrawSpiritTargetingCursor@NPlayerGui@@@Z at this address (table); Ego_r CPlayerGui::PDrawSpiritTargetingCursor
//   is CCountedPointer<NPlayerGui::CDrawSpiritTargetingCursor>. The deleter the body stores, 0x00443B00, is the landed
//   ?DeleteData@?$CCountedPointer@VCDrawSpiritTargetingCursor@NPlayerGui@@@@SIXPAX@Z.
// Form (NF428, landed sibling 0x004441A0; NF371 R1 form b): the explicit instantiation of engine/CCountedPointer.h's member;
//   FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY leaves the stored deleter an external reference to its owner row.
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#include "engine/CCountedPointer.h"
namespace NPlayerGui { class CDrawSpiritTargetingCursor; }

template void CCountedPointer<NPlayerGui::CDrawSpiritTargetingCursor>::Reset(NPlayerGui::CDrawSpiritTargetingCursor*);
