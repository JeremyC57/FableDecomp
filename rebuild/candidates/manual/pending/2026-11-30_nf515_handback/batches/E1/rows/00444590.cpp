// CCountedPointer::Reset(T* data) -- (CCountedPointer<NPlayerGui::CDrawStatUpdates>) drop the current share (destroying the pointee on the last reference), then adopt data with a fresh count block
// Leaf: ?Reset@?$CCountedPointer@VCDrawStatUpdates@NPlayerGui@@@@QAEXPAVCDrawStatUpdates@NPlayerGui@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00444590, 103 bytes, thiscall, `ret 4`. Stores DeleteData 0x004437C0.
// Names (NF515, 2026-11-30; HP20 NAME_FIXES / NF514 F514-4; was the stand-in CCountedPointer_004437c0::Reset with a local count-block model, self
//   ?Reset@CCountedPointer_004437c0@@QAEXPAX@Z, storing the stand-in deleter ?Destroy_004437c0@@YIXPAX@Z): the landed CPlayerGui::CPlayerGui 0x0043B570
//   binds ?Reset@?$CCountedPointer@VCDrawStatUpdates@NPlayerGui@@@@QAEXPAVCDrawStatUpdates@NPlayerGui@@@Z at this address (table); Ego_r CPlayerGui::PDrawStatUpdates
//   is CCountedPointer<NPlayerGui::CDrawStatUpdates>. The deleter the body stores, 0x004437C0, is the landed
//   ?DeleteData@?$CCountedPointer@VCDrawStatUpdates@NPlayerGui@@@@SIXPAX@Z.
// Form (NF428, landed sibling 0x004441A0; NF371 R1 form b): the explicit instantiation of engine/CCountedPointer.h's member;
//   FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY leaves the stored deleter an external reference to its owner row.
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#include "engine/CCountedPointer.h"
namespace NPlayerGui { class CDrawStatUpdates; }

template void CCountedPointer<NPlayerGui::CDrawStatUpdates>::Reset(NPlayerGui::CDrawStatUpdates*);
