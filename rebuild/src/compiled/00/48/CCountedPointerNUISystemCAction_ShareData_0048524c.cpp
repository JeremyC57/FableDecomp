// CCountedPointer<NUISystem::CMenuEntry>::ShareData(NUISystem::CMenuEntry* data, CCPPointerInfo* info) @ 0x0048524C (38 bytes)
// Leaf: ?ShareData@?$CCountedPointer@VCMenuEntry@NUISystem@@@@QAEXPAVCMenuEntry@NUISystem@@PAVCCPPointerInfo@@@Z
//
// The retail oracle slice over-captures: after ShareData's `ret 8` (offset 0x23..0x26) there is a separate, unrelated __fastcall
// forwarding thunk starting at 0x26. Only ShareData is reconstructed here; real_len = 0x26 = 38.
// Retail idiom (this in ecx = esi, edi = info): if (Info == info) return; ReleaseData() (out of line, no stack arguments);
//   Data = data; Info = info (both stores before the hoisted `test edi,edi`); if (info) ++info->RefCount.
// wfr3 C02 (u30): was the stand-in CCountedPointerNUISystemCAction_0048524c::ShareData over a local holder / count-block model.
//   Identity: the out-of-line release 0x004850F9 is FableWin.pdb ?ReleaseData@?$CCountedPointer@VCMenuEntry@NUISystem@@@@QAEXXZ (the
//   tracker's PDB spelling of that target, bound by the landed 0x005B76D1), and this row's own self is the tracker's PDB spelling
//   ?ShareData@?$CCountedPointer@VCMenuEntry@NUISystem@@@@QAEXPAVCMenuEntry@NUISystem@@PAVCCPPointerInfo@@@Z. Shape: the shared
//   engine/CCountedPointer.h ShareData body, explicitly instantiated, with ReleaseData declared only
//   (FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY) so the call stays out of line as retail's.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY
#include "engine/CCountedPointer.h"
#pragma optimize("s",on)
namespace NUISystem { class CMenuEntry; }
template void CCountedPointer<NUISystem::CMenuEntry>::ShareData(NUISystem::CMenuEntry* data, CCPPointerInfo* info);
