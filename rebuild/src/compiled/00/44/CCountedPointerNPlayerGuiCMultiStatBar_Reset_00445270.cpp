// CCountedPointer::Reset(T* data) -- (CCountedPointer<NPlayerGui::CMultiStatBar>) drop the current share (destroying the pointee on the last reference), then adopt data with a fresh count block
// Leaf: ?Reset@?$CCountedPointer@VCMultiStatBar@NPlayerGui@@@@QAEXPAVCMultiStatBar@NPlayerGui@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00445270, 103 bytes, thiscall, `ret 4`. Stores DeleteData 0x00444e10.
// Names (NF523, 2026-11-30; NF519 A1 pair form, R514-1; was the stand-in CCountedPointer_00444e10::Reset with a local count-block model, self
//   ?Reset@CCountedPointer_00444e10@@QAEXPAX@Z, storing the stand-in deleter ?Destroy_00444e10@@YIXPAX@Z): the landed CPlayerGui::CPlayerGui 0x0043B570
//   binds ?Reset@?$CCountedPointer@VCMultiStatBar@NPlayerGui@@@@QAEXPAVCMultiStatBar@NPlayerGui@@@Z at this address (table; Ego_r + FableWin). The deleter the
//   body stores, 0x00444e10, is ?DeleteData@?$CCountedPointer@VCMultiStatBar@NPlayerGui@@@@SIXPAX@Z (its row lands in the same batch).
// Form (NF428, landed 0x00445400 / 0x00445470): the explicit instantiation of engine/CCountedPointer.h's member;
//   FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY leaves the stored deleter an external reference to its owner row.
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#include "engine/CCountedPointer.h"
namespace NPlayerGui { class CMultiStatBar; }

template void CCountedPointer<NPlayerGui::CMultiStatBar>::Reset(NPlayerGui::CMultiStatBar*);
