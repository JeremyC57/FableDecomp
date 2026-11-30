// CCountedPointer::Reset(T* data) -- (CCountedPointer<NPlayerGui::CDrawGuildSeal>) drop the current share (destroying the pointee on the last reference), then adopt data with a fresh count block
// Leaf: ?Reset@?$CCountedPointer@VCDrawGuildSeal@NPlayerGui@@@@QAEXPAVCDrawGuildSeal@NPlayerGui@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00445520, 103 bytes, thiscall, `ret 4`. Stores DeleteData 0x004454E0.
// Names (NF518, 2026-11-30; R514-1; was the stand-in CCountedPointer_004454e0::Reset with a local count-block model, self
//   ?Reset@CCountedPointer_004454e0@@QAEXPAX@Z, storing the stand-in deleter ?Destroy_004454e0@@YIXPAX@Z): the landed CPlayerGui::CPlayerGui 0x0043B570
//   binds ?Reset@?$CCountedPointer@VCDrawGuildSeal@NPlayerGui@@@@QAEXPAVCDrawGuildSeal@NPlayerGui@@@Z at this address (table; Ego_r +
//   FableWin); Ego_r CPlayerGui::PDrawGuildSeal is CCountedPointer<NPlayerGui::CDrawGuildSeal>. The deleter the body stores,
//   0x004454E0, is ?DeleteData@?$CCountedPointer@VCDrawGuildSeal@NPlayerGui@@@@SIXPAX@Z (Ego_r + FableWin; its row lands in the same batch).
// Form (NF428, landed siblings 0x004441A0 / 0x004440C0 / 0x00444670 / 0x00444750 / 0x00445120; NF371 R1 form b): the explicit instantiation of
//   engine/CCountedPointer.h's member; FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY leaves the stored deleter an external reference to its owner row.
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#include "engine/CCountedPointer.h"
namespace NPlayerGui { class CDrawGuildSeal; }

template void CCountedPointer<NPlayerGui::CDrawGuildSeal>::Reset(NPlayerGui::CDrawGuildSeal*);
