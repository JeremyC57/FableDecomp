// CCountedPointer::Reset(T* data) -- (CCountedPointer<NPlayerGui::CDrawStamina>) drop the current share (destroying the pointee on the last reference), then adopt data with a fresh count block
// Leaf: ?Reset@?$CCountedPointer@VCDrawStamina@NPlayerGui@@@@QAEXPAVCDrawStamina@NPlayerGui@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004440C0, 103 bytes, thiscall, `ret 4`. Stores DeleteData 0x00443520.
// Names (NF515, 2026-11-30; HP20 NAME_FIXES / NF514 F514-4; was the stand-in CCountedPointer_00443520::Reset with a local count-block model, self
//   ?Reset@CCountedPointer_00443520@@QAEXPAX@Z, storing the stand-in deleter ?Destroy_00443520@@YIXPAX@Z): the landed CPlayerGui::CPlayerGui 0x0043B570
//   binds ?Reset@?$CCountedPointer@VCDrawStamina@NPlayerGui@@@@QAEXPAVCDrawStamina@NPlayerGui@@@Z at this address (table); Ego_r CPlayerGui::PDrawStamina
//   is CCountedPointer<NPlayerGui::CDrawStamina>. The deleter the body stores, 0x00443520, is the landed
//   ?DeleteData@?$CCountedPointer@VCDrawStamina@NPlayerGui@@@@SIXPAX@Z.
// Form (NF428, landed sibling 0x004441A0; NF371 R1 form b): the explicit instantiation of engine/CCountedPointer.h's member;
//   FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY leaves the stored deleter an external reference to its owner row.
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#include "engine/CCountedPointer.h"
namespace NPlayerGui { class CDrawStamina; }

template void CCountedPointer<NPlayerGui::CDrawStamina>::Reset(NPlayerGui::CDrawStamina*);
