// CTCInventoryBase::GetItemDescription(CWideString*, long, bool) -- base version: the item def's description text into `out` (the bool is unused here)
// Leaf: ?GetItemDescription@CTCInventoryBase_Retail@@QAEXPAVCWideString@@J_N@Z
// NF419 (2026-11-25): no `#pragma optimize("y", off)`: this row's object is byte-identical without it (size mode keeps the
//   leaf's frame; T3 nf416 audit).
// WN1B (wfn1, 2026-12-01; one-binder closure, co-binder of 0x005B5CF8 found by the old-spelling census): the description callee
//   0x005D9630 is the static `__fastcall` CTCInventoryItem::GetDetails(long) (Ego_r.pdb / FableWin.pdb
//   ?GetDetails@CTCInventoryItem@@SI?AVCWideString@@J@Z, the target's self), declared by engine/CTCInventoryItem.h's
//   FABLE_RETAIL_CTCINVENTORYITEM_DETAILS opt-in (as the landed 0x005C3444 binds it). Was the free stand-in
//   ?GetItemDefDescription@@YI?AVCWideString@@J@Z.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYITEM
#define FABLE_RETAIL_CTCINVENTORYITEM_DETAILS
class CWideString;
#include "engine/CTCInventoryItem.h"
#pragma optimize("s", on)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005BC6B3, length 35 bytes.
// Callees: CTCInventoryItem::GetDetails @ 0x005D9630 (`__fastcall`, CWideString returned through the hidden
//          pointer in ecx, the def index in edx), CWideString::operator=(const CWideString&) @ 0x0099B7D0,
//          CWideString::~CWideString @ 0x0099B510.
// Pragmas: frame-pointer size TU (`optimize("s", on)`).
// Shape: `this` is never read; the temporary description is homed in the dead `defIndex` slot ([ebp+0Ch]),
//        assigned into `out`, then destroyed. Same (out, long, bool) signature as the landed overrides
//        0x005BEAD5 / 0x005BF2ED.

class CWideString { public:
    void* m_pData;
    const CWideString& operator=(const CWideString& other);   // 0x0099B7D0
    ~CWideString();                                     // 0x0099B510
};


struct CTCInventoryBase_Retail {
    void GetItemDescription(CWideString* out, long defIndex, bool detailed);
};

void CTCInventoryBase_Retail::GetItemDescription(CWideString* out, long defIndex, bool detailed)
{
    *out = CTCInventoryItem::GetDetails(defIndex);
}