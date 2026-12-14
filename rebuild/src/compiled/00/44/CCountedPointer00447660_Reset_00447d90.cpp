// CCountedPointer<const CInputTypeBase>::Reset(const CInputTypeBase* data) -- drop the current share (destroying the pointee on the last
//   reference), then adopt data with a fresh count block
// Leaf: ?Reset@?$CCountedPointer@$$CBVCInputTypeBase@@@@QAEXPBVCInputTypeBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00447D90, 103 bytes, thiscall, `ret 4`. Stores DeleteData 0x00447660.
// Names: FableWin.pdb ?Reset@?$CCountedPointer@$$CBVCInputTypeBase@@@@QAEXPBVCInputTypeBase@@@Z (NF371); called at 0x00447216 with a fresh
//   CInputTypeXboxPad{Button,LeftStick,RightStick}Event.
// Coordinator fix (pass 33 rows kit g44, route R-LNK2005-HEADER, 2026-12-14): Codex pass 33 row 0x00446EF0 CGamePlayerInterface::SetControlScheme
//   instantiates engine/CCountedPointer.h's in-class Reset body and emits it as a pick-any COMDAT; this row was a strong explicit
//   specialization (FABLE_RETAIL_CCOUNTEDPOINTER_RESET_CAMERA_DECL kept the header body out), so the real VC7.1 link of the two gave LNK2005.
//   The row is now an explicit instantiation of the header body, which VC7.1 emits as the same pick-any COMDAT (no helper needed). Its
//   configuration is 0x00446EF0's for this class (FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA, ..._DELETEDATA_DECL_ONLY): without RELEASEDATA
//   the object's ReleaseData copy (0x00447760) is NEQ (measured). Measured: Reset selection 2, 103 B, `e34dd84e24c8`, the same bytes as
//   HEAD's strong copy and the row's (c32x/work/comdat.py). Was: the strong specialization with the body written out (18 lines).
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#include "engine/CCountedPointer.h"
class CInputTypeBase;
template void CCountedPointer<const CInputTypeBase>::Reset(const CInputTypeBase* data);
