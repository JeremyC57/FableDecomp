// CCountedPointer::Reset(T* data) -- (CCountedPointer<NPlayerGui::CDraw2DText>) drop the current share (destroying the pointee on the last reference), then adopt data with a fresh count block
// Leaf: ?Reset@?$CCountedPointer@VCDraw2DText@NPlayerGui@@@@QAEXPAVCDraw2DText@NPlayerGui@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00445120, 103 bytes, thiscall, `ret 4`. Stores DeleteData 0x00444D70.
// Names (NF517, 2026-11-30; HP22 DEBT / R514-1; was the stand-in CCountedPointer_00444d70::Reset with a local count-block model, self
//   ?Reset@CCountedPointer_00444d70@@QAEXPAX@Z, storing the stand-in deleter ?Destroy_00444d70@@YIXPAX@Z): the landed CPlayerGui::CPlayerGui 0x0043B570
//   binds ?Reset@?$CCountedPointer@VCDraw2DText@NPlayerGui@@@@QAEXPAVCDraw2DText@NPlayerGui@@@Z at this address (table; Ego_r + FableWin); Ego_r
//   CPlayerGui::PDraw2DText is CCountedPointer<NPlayerGui::CDraw2DText>. The deleter the body stores, 0x00444D70, is the landed
//   ?DeleteData@?$CCountedPointer@VCDraw2DText@NPlayerGui@@@@SIXPAX@Z (HP22; Ego_r + FableWin).
// Form (NF428, landed siblings 0x004441A0 / 0x004440C0 / 0x00444670; NF371 R1 form b): the explicit instantiation of engine/CCountedPointer.h's
//   member; FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY leaves the stored deleter an external reference to its owner row.
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#include "engine/CCountedPointer.h"
namespace NPlayerGui { class CDraw2DText; }

template void CCountedPointer<NPlayerGui::CDraw2DText>::Reset(NPlayerGui::CDraw2DText*);
