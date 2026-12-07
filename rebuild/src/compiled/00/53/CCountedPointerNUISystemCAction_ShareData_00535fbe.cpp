// CCountedPointer<NUISystem::CListArrow>::ShareData(NUISystem::CListArrow* data, CCPPointerInfo* info) -- share another pointer's count block
// Leaf: ?ShareData@?$CCountedPointer@VCListArrow@NUISystem@@@@QAEXPAVCListArrow@NUISystem@@PAVCCPPointerInfo@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00535FBE, 38 bytes, `ret 8`, size-optimised: `if (Info != info) { ReleaseData() (call 0x00535EBB);
//   Data = data; Info = info; if (info) ++info->RefCount; }`.
// Identity: T = CListArrow from the release it calls, ?ReleaseData@?$CCountedPointer@VCListArrow@NUISystem@@@@QAEXXZ 0x00535EBB (landed
//   row); its callers CList::Initialise 0x0053BA81 / 0x0053BB67 and 0x0053C914 assign PListUp / PListDown (CCountedPointer<CListArrow>),
//   and the binding table already binds this spelling here (witness 0x0053B91E). Names: FableWin.pdb (decorated) + Ego_r.pdb
//   (release\ui_list.obj 48, CCountedPointer<NUISystem::CListArrow>::ShareData, 38 bytes). Was ?ShareData@CCPtr@@QAEXPAXPAJ@Z (a
//   descriptive stand-in on a row-local struct, catalog CCountedPointer<NUISystem::CAction>::ShareData).
// Model: engine/CCountedPointer.h FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA, as the landed ShareData row 0x0042920A; in a size-optimised
//   TU VC7.1 keeps the 44-byte ReleaseData out of line.
#pragma optimize("s",on)
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#include "engine/CCountedPointer.h"
namespace NUISystem { class CListArrow; }
template void CCountedPointer<NUISystem::CListArrow>::ShareData(NUISystem::CListArrow* data, CCPPointerInfo* info);
