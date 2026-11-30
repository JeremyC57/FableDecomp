// CCountedPointer::Reset(T* data) -- (CCountedPointer<NPlayerGui::CDrawMiniMap>) drop the current share (destroying the pointee on the last reference), then adopt data with a fresh count block
// Leaf: ?Reset@?$CCountedPointer@VCDrawMiniMap@NPlayerGui@@@@QAEXPAVCDrawMiniMap@NPlayerGui@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00445400, 103 bytes, thiscall, `ret 4`. Stores DeleteData 0x00445350.
// Names (NF519, 2026-11-30; R514-1; was the stand-in CCountedPointer_00445350::Reset with a local count-block model, self
//   ?Reset@CCountedPointer_00445350@@QAEXPAX@Z, storing the stand-in deleter ?Destroy_00445350@@YIXPAX@Z): the landed CPlayerGui::CPlayerGui 0x0043B570
//   binds ?Reset@?$CCountedPointer@VCDrawMiniMap@NPlayerGui@@@@QAEXPAVCDrawMiniMap@NPlayerGui@@@Z at this address (table, call 0x0043BE79; Ego_r +
//   FableWin); Ego_r CPlayerGui::PDrawMiniMap is CCountedPointer<NPlayerGui::CDrawMiniMap>. The deleter the body stores,
//   0x00445350, is ?DeleteData@?$CCountedPointer@VCDrawMiniMap@NPlayerGui@@@@SIXPAX@Z (Ego_r + FableWin; its row lands in the same batch).
// Form (NF428, landed siblings 0x004441A0 / 0x00444750 / 0x00444980 / 0x00445120 / 0x00445520; NF371 R1 form b): the explicit instantiation of
//   engine/CCountedPointer.h's member; FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY leaves the stored deleter an external reference to its owner row.
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#include "engine/CCountedPointer.h"
namespace NPlayerGui { class CDrawMiniMap; }

template void CCountedPointer<NPlayerGui::CDrawMiniMap>::Reset(NPlayerGui::CDrawMiniMap*);
